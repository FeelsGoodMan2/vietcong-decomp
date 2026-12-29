"""Automatic permuter: mutates near-miss stubs until they compile to the original bytes.

Uses only the CPU, no hand-placed markers (for those see permute.py). Every worker process takes one
stub, parses its body into statements and hill-climbs over random source changes: statement order,
operand order, inverted conditions, locals added / removed / hoisted / merged, signedness, loop forms,
blocks, switches, address forms, early returns, shared exits, struct copies, narrow locals, stepped
pointers, calls repeated in both branches, ^ for !=, flag tests against 0, fields cleared one by one. Equal bytes with equal globals and constants prove a variant right, so changes need not
preserve meaning by themselves. The file around the function is a precompiled header.

Usage: .venv/Scripts/python tools/autopermute.py <module> [--min 90] [--max 100] [--seconds 120]
           [--jobs N] [--wide] [--only 0xADDR ...]      search; results go to build/autoperm/<module>/<addr>.txt
       .venv/Scripts/python tools/autopermute.py <module> --apply
           write the found matches into src/ (STUB becomes FUNCTION); then build, compare, checkrefs
Run it alone: 12 jobs on 20 threads try about 400 variants per second, next to other work far fewer.
Searches resume from the best variant of earlier runs as long as the source function is unchanged.
"""
import argparse
import csv
import difflib
import glob
import hashlib
import json
import multiprocessing as mp
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
import compare as C  # noqa: E402
from checkrefs import GLOBAL, RefObj  # noqa: E402
from pe import PE  # noqa: E402
from permute import isolate  # noqa: E402

BIN = os.environ.get("VC6_BIN", r"G:\tools\vc6sp5-bin")
BATCH = 12  # variants per compiler run
NARROW, WIDE = (12, 6, 24), (30, 12, 72)  # kept variants: distance above the best, per score, in all
VC = os.environ.get("VC6_DIR", r"G:\tools\vc6\VC98")

# ---------------------------------------------------------------- statements
# Nodes: ["s", text] ["c", comment] ["lab", text] ["if", cond, body, else|None] ["for", header, body]
#        ["while", cond, body] ["do", body, cond] ["switch", cond, body] ["blk", body]
#        ["try", keyword, body, handler, body] ["raw", text of an __asm block]
SKIP = re.compile(r"\s+")
WORD = re.compile(r"[A-Za-z_]\w*")


class Parser:
    def __init__(self, text):
        self.t, self.i = text, 0

    def ws(self):
        m = SKIP.match(self.t, self.i)
        if m:
            self.i = m.end()

    def balanced(self, stops):
        """Text up to (not including) a stop character outside brackets and quotes."""
        t, depth, a = self.t, 0, self.i
        while True:
            c = t[self.i]
            if depth == 0 and c in stops:
                return re.sub(r"\s*\n\s*", " ", t[a:self.i]).strip()
            if c in "\"'":
                self.i += 1
                while t[self.i] != c:
                    self.i += 2 if t[self.i] == "\\" else 1
            elif c in "([{":
                depth += 1
            elif c in ")]}":
                depth -= 1
                if depth < 0:
                    raise ValueError("unbalanced")
            elif c == "/" and t[self.i + 1] in "/*":
                raise ValueError("comment inside statement")
            self.i += 1

    def paren(self):
        self.ws()
        if self.t[self.i] != "(":
            raise ValueError("( expected")
        self.i += 1
        s = self.balanced(")")
        self.i += 1
        return s

    def body(self):
        s = self.stmt()
        return s[1] if s[0] == "blk" else [s]

    def block(self):
        out = []
        while True:
            self.ws()
            if self.t[self.i] == "}":
                self.i += 1
                return out
            out.append(self.stmt())

    def stmt(self):
        self.ws()
        t = self.t
        if t.startswith("//", self.i):
            e = t.index("\n", self.i)
            s, self.i = t[self.i:e], e
            return ["c", s]
        if t[self.i] == "#" or t.startswith("/*", self.i):
            raise ValueError("unsupported text")
        if t[self.i] == "{":
            self.i += 1
            return ["blk", self.block()]
        m = WORD.match(t, self.i)
        w = m.group(0) if m else ""
        if w in ("if", "for", "while", "switch"):
            self.i = m.end()
            c = self.paren()
            b = self.body()
            if w != "if":
                return [w, c, b]
            save = self.i
            self.ws()
            m = WORD.match(t, self.i)
            if m and m.group(0) == "else":
                self.i = m.end()
                return ["if", c, b, self.body()]
            self.i = save
            return ["if", c, b, None]
        if w == "do":
            self.i = m.end()
            b = self.body()
            self.ws()
            self.i = WORD.match(t, self.i).end()
            c = self.paren()
            self.balanced(";")
            self.i += 1
            return ["do", b, c]
        if w in ("try", "__try"):
            self.i = m.end()
            b = self.body()
            self.ws()
            a = self.i
            self.i = t.index("{", a)
            return ["try", w, b, t[a:self.i].strip(), self.body()]
        if w in ("__asm", "_asm", "asm"):
            a, self.i = self.i, m.end()
            line = t.index("\n", a)
            brace = t.find("{", a, line)
            if brace < 0:
                self.i = line
            else:
                self.i = t.index("}", brace) + 1
            return ["raw", t[a:self.i].rstrip()]
        if w in ("case", "default"):
            s = self.balanced(":")
            self.i += 1
            return ["lab", s + ":"]
        if m and re.match(r"\s*:(?!:)", t[m.end():]):
            self.i = t.index(":", m.end()) + 1
            return ["lab", w + ":"]
        start = self.i
        if w.isupper():  # macros that are a statement of their own, or that open the bracket of a call
            m = re.compile(r"[A-Z_0-9]+\([^()\n]*\)[ \t]*(?=\n)").match(t, start)
            if m:
                self.i = m.end()
                return ["raw", m[0].rstrip()]
            m = re.compile(r"[A-Z_0-9]+ [^;{}]*\);").match(t, start)
            if m:
                self.i = m.end()
                return ["raw", re.sub(r"\s*\n\s*", " ", m[0])]
        s = self.balanced(";")
        self.i += 1
        return ["s", s]


def strip_inner(text):
    """Remove comments that stand behind code or inside a statement; whole-line // comments between
    statements stay."""
    out, prev = [], ";"
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    for line in text.split("\n"):
        code = re.sub(r"""^((?:[^"'/]|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|/(?!/))*)//.*""", r"\1", line).rstrip()
        if line.strip().startswith("//"):
            if prev[-1:] in ";{}:":
                out.append(line)
            continue
        out.append(code)
        prev = code.strip() or prev
    return "\n".join(out)


def emit(nodes, ind=1):
    pad, out = "    " * ind, []
    for n in nodes:
        k = n[0]
        if k == "s":
            out.append(pad + n[1] + ";\n")
        elif k in ("c", "raw"):
            out.append(pad + n[1] + "\n")
        elif k == "try":
            out.append(pad + n[1] + " {\n" + emit(n[2], ind + 1) + pad + "} " + n[3] + " {\n" + emit(n[4], ind + 1) + pad + "}\n")
        elif k == "lab":
            out.append("    " * (ind - 1) + n[1] + "\n")
        elif k == "blk":
            out.append(pad + "{\n" + emit(n[1], ind + 1) + pad + "}\n")
        elif k == "do":
            out.append(pad + "do {\n" + emit(n[1], ind + 1) + pad + "} while (" + n[2] + ");\n")
        else:
            out.append(pad + k + " (" + n[1] + ")" + sub(n[2], ind, k == "if" and n[3] is not None))
            if k == "if" and n[3] is not None:
                e = n[3]
                if len(e) == 1 and e[0][0] == "if":
                    out.append(pad + "else " + emit(e, ind).lstrip())
                else:
                    out.append(pad + "else" + sub(e, ind, False))
    return "".join(out)


def sub(body, ind, has_else):
    # a single macro call keeps its braces: the macro may be a block of its own
    if len(body) == 1 and body[0][0] == "s" and not DECL.match(body[0][1]) and not re.match(r"[A-Z][A-Z_0-9]+\(", body[0][1]):
        return "\n" + emit(body, ind + 1)
    return " {\n" + emit(body, ind + 1) + "    " * ind + "}\n"


# ---------------------------------------------------------------- mutations
DECL = re.compile(r"^((?:(?:const|unsigned|signed|struct|class|static)\s+)*[A-Za-z_]\w*(?:\s+(?:int|char|short|long))*)"
                  r"(\s*\*+\s*|\s+)([A-Za-z_]\w*)\s*(=(?!=)\s*(.*))?$", re.S)
NOT_TYPES = {"return", "goto", "delete", "else", "new", "case", "throw", "break", "continue"}
TOK = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\d[\w.]*|\.\d+f?|[A-Za-z_]\w*|->|\+\+|--|<<=|>>=|<<|>>|&&|\|\||'
                 r'[-+*/%&|^=!<>]=|::|\S')
PREC = {"*": 10, "/": 10, "%": 10, "+": 9, "-": 9, "<<": 8, ">>": 8, "<": 7, ">": 7, "<=": 7, ">=": 7,
        "==": 6, "!=": 6, "&": 5, "^": 4, "|": 3, "&&": 2, "||": 1}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!=", "+": "+", "*": "*", "&": "&",
        "|": "|", "&&": "&&", "||": "||", "^": "^"}
NEG = {"<": ">=", ">": "<=", "<=": ">", ">=": "<", "==": "!=", "!=": "=="}


def decl(text):
    m = DECL.match(text)
    if not m or m.group(1).split()[0] in NOT_TYPES:
        return None
    return m.group(1) + (" " + m.group(2).strip() if "*" in m.group(2) else ""), m.group(3), m.group(5)


def declare(ty, name, init=None):
    return ty + ("" if ty.endswith("*") else " ") + name + (" = " + init if init is not None else "")


def tokens(s):
    return [(m.start(), m.end(), m.group(0)) for m in TOK.finditer(s)]


def is_binary(tk, i):
    return 0 < i < len(tk) - 1 and (re.match(r"[\w\"'.]", tk[i - 1][2]) or tk[i - 1][2] in (")", "]")) \
        and tk[i - 1][2] not in ("return", "case")


def operand(tk, i, step, prec):
    """Index range of the operand next to operator i."""
    j, depth = i + step, 0
    opening, closing = ("([{", ")]}") if step > 0 else (")]}", "([{")
    while 0 <= j < len(tk):
        t = tk[j][2]
        if t in opening:
            depth += 1
        elif t in closing:
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (t in (",", ";", "?", ":", "=", "return") or (len(t) > 1 and t[-1] == "=" and t not in PREC)
                             or (t in PREC and is_binary(tk, j) and (PREC[t] <= prec if step > 0 else PREC[t] < prec))):
            break
        j += step
    return (i + 1, j - 1) if step > 0 else (j + 1, i - 1)


def negate(c):
    tk = tokens(c)
    ops = [i for i in range(len(tk)) if tk[i][2] in PREC and is_binary(tk, i)]
    if len(ops) == 1 and tk[ops[0]][2] in NEG:
        a, b, t = tk[ops[0]]
        return c[:a] + NEG[t] + c[b:]
    if not ops and c.startswith("!"):
        return c[1:].strip()
    return "!" + c if not ops else "!(" + c + ")"


def ends(body):
    b = [n for n in body if n[0] != "c"]
    return bool(b) and b[-1][0] == "s" and re.match(r"(return|goto|break|continue)\b", b[-1][1])


WIDTHS = ["short", "char", "unsigned short", "unsigned char", "int", "unsigned int"]
BASIC = {"int", "char", "short", "long", "float", "double", "bool", "void", "BOOL", "DWORD"}
LVAL = r"(\*?[A-Za-z_](?:[\w.]|->|\[[^\[\]]*\])*)"
FLAG = re.compile(r"[\w.>\-\[\]]+ & [\w.>\-]+")
VALUE = re.compile(r"(?<![\w.>])[A-Za-z_]\w*(?:->\w+|\.\w+|\[[^\[\]]*\]|(?<!\bif)\((?:[^()]|\([^()]*\))*\))+")


class Mutator:
    def __init__(self, rnd, pre, head):
        self.r, self.pre, self.head = rnd, pre, head
        m = re.search(r"\((.*)\)", head, re.S)
        self.params = [d for d in (decl(p.strip()) for p in (m.group(1).split(",") if m else [])) if d]
        self.ret = re.match(r"\s*([\w\s]+?\**)\s*[\w:~]+\s*\(", head)
        self.ret = self.ret.group(1).strip() if self.ret else "int"
        self.cache = {}

    def bodies(self, nodes, out=None):
        out = [] if out is None else out
        out.append(nodes)
        for n in nodes:
            for x in n[1:]:
                if isinstance(x, list):
                    self.bodies(x, out)
        return out

    def exprs(self, nodes):
        """(body, position, node, slot) of every text slot that holds an expression."""
        out = []
        for b in self.bodies(nodes):
            for p, n in enumerate(b):
                if n[0] == "s" or n[0] in ("if", "while", "for", "switch"):
                    out.append((b, p, n, 1))
                elif n[0] == "do":
                    out.append((b, p, n, 2))
        return out

    def types(self, expr, root):
        """Likely types of an expression, most likely first."""
        name = re.findall(r"[A-Za-z_]\w*", re.sub(r"[\[(].*", "", expr) if expr.endswith((")", "]")) else expr)
        out = []
        if name:
            n = name[-1]
            if n not in self.cache:
                pat = r"^\s*(?:extern\s+|inline\s+|__declspec\(dllimport\)\s+)*((?:unsigned\s+|const\s+|struct\s+|class\s+)*\w+(?:\s+(?:int|char|short|long))?" \
                      r"(?:\s*\*+)?)\s*\b%s\s*(?:\[[^;]*\])?\s*[;(]" % re.escape(n)
                self.cache[n] = list(dict.fromkeys(x.strip() for x in re.findall(pat, self.pre, re.M)
                                                   if x.split()[0] not in NOT_TYPES))
            out += self.cache[n]
            for b in self.bodies(root):
                out += [d[0] for d in (decl(x[1]) for x in b if x[0] == "s") if d and d[1] == n]
            out += [d[0] for d in self.params if d[1] == n]
        return out or ["int", "float", "unsigned int"]

    def fresh(self, root):
        text = emit(root) + self.head
        return next(n for n in ["v", "w", "q", "k2"] + ["v%d" % i for i in range(1, 99)]
                    if not re.search(r"\b%s\b" % n, text))

    # every m_* returns True when it changed the tree
    def m_move(self, root):
        b = self.r.choice([b for b in self.bodies(root) if len(b) > 1] or [root])
        if len(b) < 2:
            return False
        i = self.r.randrange(len(b))
        j = i + self.r.choice([-1, 1]) if self.r.random() < 0.7 else self.r.randrange(len(b))
        if i == j or not 0 <= j < len(b):
            return False
        b.insert(j, b.pop(i))
        return True

    def m_swapops(self, root):
        _, _, n, k = self.r.choice(self.exprs(root))
        s = n[k]
        tk = tokens(s)
        ops = [i for i in range(len(tk)) if tk[i][2] in FLIP and is_binary(tk, i)]
        if not ops or decl(s) and decl(s)[2] is None:
            return False
        i = self.r.choice(ops)
        p = PREC[tk[i][2]]
        a, b = operand(tk, i, -1, p), operand(tk, i, 1, p)
        if a[0] > a[1] or b[0] > b[1]:
            return False
        x, y = s[tk[a[0]][0]:tk[a[1]][1]], s[tk[b[0]][0]:tk[b[1]][1]]
        n[k] = s[:tk[a[0]][0]] + y + " " + FLIP[tk[i][2]] + " " + x + s[tk[b[1]][1]:]
        return True

    def m_invert(self, root):
        ifs = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "if"]
        if not ifs:
            return False
        b, i = self.r.choice(ifs)
        n, rest = b[i], b[i + 1:]
        if n[3] is not None:
            if self.r.random() < 0.3 and ends(n[2]):  # else after return: flatten
                b[i:] = [["if", n[1], n[2], None]] + n[3] + rest
            else:
                b[i] = ["if", negate(n[1]), n[3], n[2]]
            return True
        if self.r.random() < 0.3 and "&&" in n[1] and "||" not in n[1]:
            a, c = n[1].split("&&", 1)
            if a.count("(") == a.count(")"):
                b[i] = ["if", a.strip(), [["if", c.strip(), n[2], None]], None]
                return True
        if len(n[2]) == 1 and n[2][0][0] == "if" and n[2][0][3] is None and self.r.random() < 0.5:
            b[i] = ["if", n[1] + " && " + n[2][0][1], n[2][0][2], None]
            return True
        if ends(n[2]) and rest:  # early exit <-> nested body
            if self.r.random() < 0.3:
                b[i:] = [["if", n[1], n[2], rest]]
            else:
                b[i:] = [["if", negate(n[1]), rest, None]] + n[2]
            return True
        return False

    def m_decl(self, root):
        """Split, hoist, join or inline a local variable."""
        ds = [(b, i, decl(n[1])) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "s" and decl(n[1])]
        if not ds:
            return False
        b, i, (ty, name, init) = self.r.choice(ds)
        c = self.r.random()
        if init is None:
            for j in range(i + 1, len(b)):  # join with the first assignment
                m = b[j][0] == "s" and re.match(r"%s = (.*)" % name, b[j][1], re.S)
                if m:
                    b[j] = ["s", declare(ty, name, m.group(1))]
                    del b[i]
                    return True
                if re.search(r"\b%s\b" % name, emit([b[j]])):
                    break
            b.insert(self.r.randrange(len(b)), b.pop(i))
            return True
        if init.startswith("{"):
            return False
        if c < 0.55:
            if "(" in ty:
                return False
            b[i] = ["s", name + " = " + init]
            if self.r.random() < 0.6:
                root.insert(self.r.randrange(1 + sum(1 for n in root if n[0] == "s" and decl(n[1]) and decl(n[1])[2] is None)),
                            ["s", declare(ty, name)])
            else:
                b.insert(self.r.randrange(i + 1), ["s", declare(ty, name)])
            return True
        text = emit(b[i + 1:])
        if len(re.findall(r"\b%s\b" % name, text)) > 3 or re.search(r"\b%s\b\s*([-+*/|&]?=[^=]|\+\+|--)|&%s\b" % (name, name), text):
            return False
        e = init if re.fullmatch(r"[\w.\->\[\]]+|[\w:]+\([^()]*\)", init) else "(" + init + ")"
        self.replace(b[i + 1:], name, e)
        del b[i]
        return True

    def replace(self, nodes, name, e):
        for _, _, n, k in self.exprs(nodes):
            n[k] = re.sub(r"(?<![\w.>])%s\b" % re.escape(name), lambda m: e, n[k])

    def m_temp(self, root):
        """Put a subexpression into a new local (one use or all later uses)."""
        b, p, n, k = self.r.choice(self.exprs(root))
        if n[0] in ("for", "while", "do"):
            return False
        s = n[k]
        off = 0
        d = decl(s) if n[0] == "s" else None
        if d:
            if d[2] is None:
                return False
            off = len(s) - len(d[2])
        cands = [m for m in re.finditer(r"(?<![\w.>])(?:\*|&)?[A-Za-z_]\w*(?:(?:->|\.|::)\w+|\[[^\[\]]*\]|\((?:[^()]|\([^()]*\))*\))+", s)
                 if m.start() >= off]
        if n[0] == "s" and not d:
            eq = re.match(r"[^=!<>()]*[^=!<>+\-*/|&]=(?!=)", s)
            cands = [m for m in cands if not eq or m.start() >= eq.end()]
        cands = [m.group(0) for m in cands if m.group(0) != s and not m.group(0).startswith(("if", "return", "sizeof"))]
        tk = tokens(s)
        for i in range(len(tk)):
            if tk[i][2] in ("+", "-", "*", "&", "|", "/") and is_binary(tk, i) and tk[i][0] >= off:
                a, c = operand(tk, i, -1, PREC[tk[i][2]]), operand(tk, i, 1, PREC[tk[i][2]])
                if a[0] <= a[1] and c[0] <= c[1]:
                    cands.append(s[tk[a[0]][0]:tk[c[1]][1]])
        if not cands:
            return False
        e = self.r.choice(cands)
        v, ty = self.fresh(root), self.r.choice(self.types(e, root)[:3])
        if ty == "void":
            return False
        n[k] = s[:off] + s[off:].replace(e, v) if self.r.random() < 0.6 else s[:off] + s[off:].replace(e, v, 1)
        if self.r.random() < 0.5:
            for _, _, m, j in self.exprs(b[p + 1:]):
                m[j] = m[j].replace(e, v)
        b.insert(p, ["s", declare(ty, v, e)])
        return True

    def m_param(self, root):
        """Copy a parameter (or `this` member pointer) into a local first."""
        if not self.params:
            return False
        ty, name, _ = self.r.choice(self.params)
        v = self.fresh(root)
        b = self.r.choice(self.bodies(root)) if self.r.random() < 0.3 else root
        i = self.r.randrange(len(b) + 1) if self.r.random() < 0.5 else 0
        self.replace(b[i:], name, v)
        b.insert(i, ["s", declare(ty, v, name)])
        return True

    def m_type(self, root):
        """Change the signedness of a local or of one operand."""
        ds = [n for b in self.bodies(root) for n in b if n[0] in ("s", "for") and re.match(r"(unsigned )?(int|long|char|short)\b", n[1])]
        if not ds:
            return False
        n = self.r.choice(ds)
        n[1] = n[1][9:] if n[1].startswith("unsigned ") else "unsigned " + n[1]
        return True

    def m_assign(self, root):
        """a += b <-> a = a + b, chained assignments, ++ forms, order in comma expressions, x <-> x != 0."""
        b, p, n, k = self.r.choice(self.exprs(root))
        s = n[k]
        if n[0] == "for":
            h = s.split(";")
            if len(h) != 3:
                return False
            if "," in h[2] and "(" not in h[2] and self.r.random() < 0.6:
                x = [q.strip() for q in h[2].split(",")]
                self.r.shuffle(x)
                h[2] = " " + ", ".join(x)
                n[k] = ";".join(h)
            elif h[0].strip() and self.r.random() < 0.5:
                b.insert(p, ["s", h[0].strip()])
                n[k] = ";" + h[1] + ";" + h[2]
            elif h[2].strip() and "continue" not in emit(n[2]):
                x = [q.strip() for q in h[2].split(",")] if "(" not in h[2] else [h[2].strip()]
                n[2].append(["s", x.pop(self.r.randrange(len(x)))])
                n[k] = h[0] + ";" + h[1] + ";" + (" " + ", ".join(x) if x else "")
            elif h[1].strip():
                b[p] = ["do", n[2] + ([["s", h[2].strip()]] if h[2].strip() else []), h[1].strip()]
                if h[0].strip():
                    b.insert(p, ["s", h[0].strip()])
            return True
        if n[0] == "while" and self.r.random() < 0.5:
            b[p] = ["if", s, [["do", n[2], s]], None]
            return True
        if n[0] in ("if", "while"):
            if re.fullmatch(r"!?[\w.\->\[\]]+", s):
                n[k] = s[1:] + " == 0" if s[0] == "!" else s + " != 0"
            elif re.search(r" (!=|==) 0$", s) and "&&" not in s and "||" not in s:
                n[k] = s[:-5] if s[-4:-2] == "!=" else "!(" + s[:-5] + ")"
            else:
                return False
            return True
        if n[0] != "s" or decl(s):
            return False
        m = re.match(r"([\w.\->\[\]]+) ([-+*|&])= (.*)$", s, re.S)
        if m:
            n[k] = f"{m[1]} = {m[1]} {m[2]} {m[3]}" if re.fullmatch(r"[\w.\->\[\]()]+", m[3]) else f"{m[1]} = {m[1]} {m[2]} ({m[3]})"
            return True
        m = re.match(r"([\w.\->\[\]]+) = \1 ([-+*|&]) ([\w.\->\[\]]+)$", s)
        if m:
            n[k] = f"{m[1]} {m[2]}= {m[3]}"
            return True
        m = re.match(r"([\w.\->\[\]]+) = ([\w.\->\[\]]+) = (.*)$", s, re.S)
        if m:
            x = [["s", f"{m[2]} = {m[3]}"], ["s", f"{m[1]} = {m[3] if self.r.random() < 0.5 else m[2]}"]]
            b[p:p + 1] = x if self.r.random() < 0.5 else x[::-1]
            return True
        m = re.match(r"([\w.\->\[\]]+) = ([\w.\->\[\]]+)$", s)
        if m and p + 1 < len(b) and b[p + 1][0] == "s":
            q = re.match(r"([\w.\->\[\]]+) = ([\w.\->\[\]]+)$", b[p + 1][1])
            if q and q[2] == m[2]:
                b[p:p + 2] = [["s", f"{m[1]} = {q[1]} = {m[2]}"]]
                return True
        return False

    def m_return(self, root):
        """return e  ->  r = e; return r, and a shared or duplicated final return."""
        rs = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "s" and n[1].startswith("return ")]
        if not rs:
            return False
        b, i = self.r.choice(rs)
        e = b[i][1][7:]
        if self.r.random() < 0.5 and not re.fullmatch(r"-?\w+", e):
            v = self.fresh(root)
            b[i:i + 1] = [["s", declare(self.ret, v, e)], ["s", "return " + v]]
            return True
        if b is root and i == len(b) - 1 and i and b[i - 1][0] == "if":
            n = b[i - 1]
            for x in (n[2], n[3]):  # duplicate the final return into the branches
                if x is not None and not ends(x):
                    x.append(["s", b[i][1]])
                    return True
        return False

    def m_exprorder(self, root):
        """Regroup a sum or product: a + b + c -> a + (b + c)."""
        _, _, n, k = self.r.choice(self.exprs(root))
        tk = tokens(n[k])
        ops = [i for i in range(len(tk)) if tk[i][2] in ("+", "*") and is_binary(tk, i)]
        if len(ops) < 2:
            return False
        i = self.r.choice(ops)
        a, _ = operand(tk, i, 1, 0 if tk[i][2] == "+" else 9)
        _, z = operand(tk, i, 1, 8 if tk[i][2] == "+" else 9)
        if a >= z:
            return False
        s = n[k]
        n[k] = s[:tk[a][0]] + "(" + s[tk[a][0]:tk[z][1]] + ")" + s[tk[z][1]:]
        return True

    def m_index(self, root):
        """a[i] <-> *(a + i), *(i + a), and &a[i] <-> a + i: base and index of the address."""
        _, _, n, k = self.r.choice(self.exprs(root))
        s = n[k]
        d = decl(s) if n[0] == "s" else None
        off = len(s) - len(d[2]) if d and d[2] else 0
        if d and d[2] is None:
            return False
        c = [m for m in re.finditer(r"(&?)((?:[A-Za-z_]\w*(?:->|\.))*[A-Za-z_]\w*)\[([^\[\]]+)\](?!\[)", s)
             if m.start() >= off and s[m.start() - 1:m.start()] not in (">", ".")]
        if not c:
            c = list(re.finditer(r"\*\(([\w.>-]+) \+ ([\w.>-]+)\)", s))
            if not c:
                return False
            m = self.r.choice(c)
            n[k] = s[:m.start()] + "*(%s + %s)" % (m[2], m[1]) + s[m.end():]
            return True
        m = self.r.choice(c)
        i = m[3] if re.fullmatch(r"[\w.>-]+", m[3]) else "(" + m[3] + ")"
        a, b = (m[2], i) if self.r.random() < 0.5 else (i, m[2])
        n[k] = s[:m.start()] + ("(%s + %s)" if m[1] else "(*(%s + %s))") % (a, b) + s[m.end():]
        return True

    def m_paren(self, root):
        """x = a * b; <-> x = (a * b); : brackets round a float expression change the scheduling."""
        c = [(n, m) for _, _, n, k in self.exprs(root) if n[0] == "s"
             for m in [re.match(r"([^=!<>()]*[^=!<>+\-*/|&]=(?!=) )(.*)$", n[1], re.S)] if m and " " in m[2]]
        if not c:
            return False
        n, m = self.r.choice(c)
        e = m[2]
        if e[0] == "(" and e[-1] == ")" and "(" not in e[1:-1]:
            n[1] = m[1] + e[1:-1]
        else:
            n[1] = m[1] + "(" + e + ")"
        return True

    def m_unused(self, root):
        """An unused local: no code, but another order of registers, stack slots and float operands."""
        names = [(d[0], d[1]) for d in self.params]
        b = self.r.choice(self.bodies(root))
        i = self.r.randrange(len(b) + 1)
        names += [d[:2] for d in (decl(n[1]) for n in b[:i] if n[0] == "s") if d]
        names = [x for x in names if "(" not in x[0]]
        if not names or i and ends(b[:i]):
            return False
        ty, name = self.r.choice(names)
        v = self.fresh(root)
        b.insert(i, ["s", declare(ty, v, name)])
        if self.r.random() < 0.4:
            b.insert(i + 1, ["s", declare(ty, v + "b", v)])
        return True

    def m_block(self, root):
        """Put statements into a block of their own, or dissolve one."""
        blks = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "blk"]
        if blks and self.r.random() < 0.5:
            b, i = self.r.choice(blks)
            b[i:i + 1] = b[i][1]
            return True
        b = self.r.choice([b for b in self.bodies(root) if len(b) > 1] or [root])
        i = self.r.randrange(len(b))
        j = min(len(b), i + self.r.randrange(1, 6))
        if any(n[0] == "lab" for n in b[i:j]):
            return False
        b[i:j] = [["blk", b[i:j]]]
        return True

    def m_loop(self, root):
        """for / while -> while (1) with the test and the step written out."""
        ls = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] in ("for", "while") and n[1] != "1"]
        if not ls:
            return False
        b, i = self.r.choice(ls)
        n = b[i]
        if n[0] == "while":
            b[i] = ["while", "1", [["if", negate(n[1]), [["s", "break"]], None]] + n[2]]
            return True
        h = [x.strip() for x in n[1].split(";")]
        if len(h) != 3 or "continue" in emit(n[2]):
            return False
        step = [["s", h[2]]] if h[2] else []
        new = ["while", "1", [["if", negate(h[1]), [["s", "break"]], None]] + n[2] + step] if h[1] and self.r.random() < 0.6 \
            else ["while", h[1] or "1", n[2] + step]
        b[i:i + 1] = ([["s", h[0]]] if h[0] else []) + [new]
        return True

    def m_switch(self, root):
        """if (x == N) <-> switch (x) { case N: }"""
        ifs = [(b, i) for b in self.bodies(root) for i, n in enumerate(b)
               if n[0] == "if" and re.fullmatch(r"[\w.\->\[\]]+ == (?:0x[0-9a-fA-F]+|\d+)", n[1])
               and "break" not in emit(n[2] + (n[3] or []))]
        if not ifs:
            return False
        b, i = self.r.choice(ifs)
        x, v = b[i][1].split(" == ")
        body = [["lab", "case %s:" % v]] + [["blk", b[i][2]], ["s", "break"]]
        if b[i][3]:
            body += [["lab", "default:"], ["blk", b[i][3]], ["s", "break"]]
        b[i] = ["switch", x, body]
        return True

    def m_reuse(self, root):
        """Use one variable for two purposes."""
        ds = [(b, i, decl(n[1])) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "s" and decl(n[1])]
        if len(ds) < 2:
            return False
        b, i, (ty, name, init) = self.r.choice(ds)
        same = [d[1] for _, _, d in ds if d[0] == ty and d[1] != name] + [p[1] for p in self.params if p[0] == ty]
        if not same or init and init.startswith("{"):
            return False
        other = self.r.choice(same)
        if init is None:
            del b[i]
        else:
            b[i] = ["s", other + " = " + init]
        self.replace(root, name, other)
        return True

    def m_choose(self, root):
        """if (c) x = a; else x = b;  <->  x = c ? a : b;"""
        asg = r"([\w.\->\[\]]+) = (.*)$"
        c = []
        for b in self.bodies(root):
            for i, n in enumerate(b):
                if n[0] == "if" and n[3] and len(n[2]) == len(n[3]) == 1 and n[2][0][0] == n[3][0][0] == "s":
                    p, q = re.match(asg, n[2][0][1], re.S), re.match(asg, n[3][0][1], re.S)
                    if p and q and p[1] == q[1]:
                        c.append((b, i, ["s", "%s = %s ? %s : %s" % (p[1], n[1] if tokens(n[1])[1:] == [] else "(" + n[1] + ")", p[2], q[2])]))
                elif n[0] == "s" and not decl(n[1]):
                    m = re.match(r"([\w.\->\[\]]+) = ([^?:\"]+) \? ([^?:\"]+) : ([^?:\"]+)$", n[1])
                    if m:
                        c.append((b, i, ["if", m[2], [["s", m[1] + " = " + m[3]]], [["s", m[1] + " = " + m[4]]]]))
        if not c:
            return False
        b, i, n = self.r.choice(c)
        b[i] = n
        return True

    def m_struct(self, root):
        """A struct copy: whole <-> member by member, or through a pointer to the target or the source."""
        c = []
        for b in self.bodies(root):
            for i, n in enumerate(b):
                m = n[0] == "s" and not decl(n[1]) and re.match(LVAL + " = " + LVAL + "$", n[1])
                if m:
                    c.append((b, i, m[1], m[2]))
        if not c:
            return False
        b, i, x, y = self.r.choice(c)
        mx, my = (re.match(r"(.+?)(->|\.)(\w+)$", e) for e in (x, y))
        if mx and my and mx[3] == my[3]:  # a run of x.a = y.a; x.b = y.b;
            same = re.compile("%s = %s$" % (re.escape(mx[1] + mx[2]) + r"(\w+)", re.escape(my[1] + my[2]) + r"\1"))
            a = i
            while a and b[a - 1][0] == "s" and same.match(b[a - 1][1]):
                a -= 1
            z = i + 1
            while z < len(b) and b[z][0] == "s" and same.match(b[z][1]):
                z += 1
            if z - a > 1:
                b[a:z] = [["s", " = ".join(("*" if e[2] == "->" else "") + e[1] for e in (mx, my))]]
                return True
        ty = [t for e in (x, y) for t in self.types(e.lstrip("*"), root) if t.split()[-1] not in BASIC]
        ty = [t.rstrip("* ") for t in ty if x[0] == "*" or y[0] == "*" or "*" not in t]
        if not ty:
            return False
        ty = self.r.choice(ty)
        if self.r.random() < 0.5:
            v = self.fresh(root)
            if self.r.random() < 0.6:
                e, new = x, "*%s = %s" % (v, y)
            else:
                e, new = y, "%s = *%s" % (x, v)
            if e[0] == "*":
                return False
            b[i:i + 1] = [["s", "%s *%s = &%s" % (ty, v, e)], ["s", new]]
            return True
        names = self.members(ty.split()[-1])
        if not names:
            return False
        x, y = (e[1:] + "->" if e[0] == "*" else e + "." for e in (x, y))
        b[i:i + 1] = [["s", x + n + " = " + y + n] for n in names]
        return True

    def members(self, ty):
        """Data members of a small plain struct, or None."""
        m = re.search(r"\b(?:struct|class)\s+%s\s*\{(.*?)\n?\}\s*;" % re.escape(ty), self.pre, re.S)
        if not m:
            return None
        out = []
        for line in re.sub(r"//[^\n]*|\b(?:public|private|protected):", "", m[1]).split(";"):
            d = re.match(r"\s*(?:unsigned\s+)?\w+\s*[\s*]\s*(\w+(?:\s*,\s*\**\w+)*)\s*$", line)
            if d:
                out += [n.strip(" *") for n in d[1].split(",")]
            elif line.strip() and "(" not in line:
                return None  # arrays, nested types
        return out if 1 < len(out) <= 8 else None

    def m_narrow(self, root):
        """A local of another width, or a compared value kept in a short or char first."""
        ds = [n for b in self.bodies(root) for n in b if n[0] == "s" and decl(n[1]) and decl(n[1])[0] in WIDTHS]
        if ds and self.r.random() < 0.5:
            n = self.r.choice(ds)
            ty, name, init = decl(n[1])
            n[1] = declare(self.r.choice([w for w in WIDTHS if w != ty]), name, init)
            return True
        c = []
        for b, p, n, k in self.exprs(root):
            if n[0] in ("if", "switch") or n[0] == "s" and n[1].startswith("return "):
                c += [(b, p, n, k, m[0]) for m in VALUE.finditer(n[k])]
        if not c:
            return False
        b, p, n, k, e = self.r.choice(c)
        v = self.fresh(root)
        n[k] = n[k].replace(e, v)
        b.insert(p, ["s", declare(self.r.choice(WIDTHS[:4]), v, e)])
        return True

    def m_exit(self, root):
        """One exit instead of several returns, or a shared ending behind a label."""
        rs = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "s" and re.match(r"return\b", n[1])]
        gs = [(b, i) for b in self.bodies(root) for i, n in enumerate(b) if n[0] == "s" and n[1].startswith("goto ")]
        text = emit(root)
        label = next(x for x in ("out", "done", "fail", "end1", "end2", "end3", "end4", "end5", "end6")
                     if not re.search(r"\b%s\b" % x, text) or x == "end6")
        if gs and self.r.random() < 0.4:  # write a short shared ending out again
            b, i = self.r.choice(gs)
            for t in self.bodies(root):
                for j, n in enumerate(t):
                    if n[0] == "lab" and n[1] == b[i][1][5:].strip() + ":":
                        z = next((z for z in range(j + 1, min(j + 7, len(t))) if ends(t[j + 1:z + 1])), None)
                        if z is None:
                            return False
                        b[i:i + 1] = json.loads(json.dumps(t[j + 1:z + 1]))
                        if len(gs) == 1 or not re.search(r"goto %s;" % re.escape(n[1][:-1]), emit(root)):
                            t.remove(n)
                        return True
            return False
        if len(rs) < 2:
            return False
        how = self.r.choice(["tail", "tail", "goto", "else", "switch"])
        if how == "tail":
            (b, i), (t, j) = self.r.sample(rs, 2)
            if b is t:
                return False
            k = 0
            while k <= min(i, j) and b[i - k] == t[j - k] and b[i - k][0] == "s" and not decl(b[i - k][1]):
                k += 1
            if not k:
                return False
            k = k if self.r.random() < 0.7 else self.r.randrange(1, k + 1)
            t.insert(j - k + 1, ["lab", label + ":"])
            b[i - k + 1:i + 1] = [["s", "goto " + label]]
            return True
        void = self.ret.split()[-1] == "void"
        v = self.fresh(root)
        if how == "goto":
            if root[-1][0] != "s" or not root[-1][1].startswith("return"):
                return False
            for b, i in sorted(rs, key=lambda x: -x[1]):
                last = b is root and i == len(root) - 1
                b[i:i + 1] = ([] if void else [["s", v + " = " + b[i][1][7:]]]) + ([] if last else [["s", "goto " + label]])
            root += [["lab", label + ":"], ["s", "return" if void else "return " + v]]
            if not void:
                root.insert(0, ["s", declare(self.ret, v)])
            return True
        if void:
            return False
        if how == "else":  # if (c) return a; ... return b;  ->  if (c) v = a; else { ... v = b; } return v;
            c = [i for i, n in enumerate(root[:-1]) if n[0] == "if" and n[3] is None and n[2] and n[2][-1][0] == "s"
                 and n[2][-1][1].startswith("return ")]
            if not c or root[-1][0] != "s" or not root[-1][1].startswith("return "):
                return False
            i = self.r.choice(c)
            n, rest = root[i], root[i + 1:]
            n[2][-1] = ["s", v + " = " + n[2][-1][1][7:]]
            rest[-1] = ["s", v + " = " + rest[-1][1][7:]]
            n[3] = rest
            root[i + 1:] = [["s", "return " + v]]
            root.insert(i if self.r.random() < 0.5 else 0, ["s", declare(self.ret, v)])
            return True
        c = [i for i, n in enumerate(root) if n[0] == "switch"]  # case N: return a;  ->  v = a; break;
        if not c:
            return False
        i = self.r.choice(c)
        after = root[i + 1] if i + 1 < len(root) else None
        if not after or after[0] != "s" or not after[1].startswith("return "):
            return False

        def walk(nodes):
            for j in range(len(nodes) - 1, -1, -1):
                x = nodes[j]
                if x[0] == "s" and x[1].startswith("return "):
                    nodes[j:j + 1] = [["s", v + " = " + x[1][7:]], ["s", "break"]]
                elif x[0] in ("if", "blk"):
                    for y in x[1:]:
                        if isinstance(y, list):
                            walk(y)
        walk(root[i][2])
        root[i + 1] = ["s", "return " + v]
        root.insert(i, ["s", declare(self.ret, v, after[1][7:])])
        return True

    def m_callarm(self, root):
        """f(c ? a : b)  <->  if (c) f(a); else f(b);"""
        c = []
        for b in self.bodies(root):
            for i, n in enumerate(b):
                if n[0] == "s" and "?" in n[1] and not decl(n[1]):
                    s, tk = n[1], tokens(n[1])
                    for q in (j for j in range(len(tk)) if tk[j][2] == "?"):
                        lo, colon = q - 1, None
                        hi, depth = q + 1, 0
                        while lo >= 0 and (depth or tk[lo][2] not in ("(", ",", "=", "return", "[")):
                            depth += (tk[lo][2] in (")", "]")) - (tk[lo][2] in ("(", "["))
                            lo -= 1
                        depth = 0
                        while hi < len(tk) and (depth or tk[hi][2] not in (")", ",", "]")):
                            t = tk[hi][2]
                            depth += (t in ("(", "[")) - (t in (")", "]"))
                            if t == ":" and not depth and colon is None:
                                colon = hi
                            hi += 1
                        if lo < 0 or colon is None or colon == q + 1 or hi == colon + 1 or lo + 1 == q:
                            continue
                        cond = s[tk[lo + 1][0]:tk[q - 1][1]]
                        x, y = s[tk[q + 1][0]:tk[colon - 1][1]], s[tk[colon + 1][0]:tk[hi - 1][1]]
                        z = tk[hi - 1][1]
                        a = tk[lo + 1][0]
                        c.append((b, i, ["if", cond, [["s", s[:a] + x + s[z:]]], [["s", s[:a] + y + s[z:]]]]))
                elif n[0] == "if" and n[3] and len(n[2]) == len(n[3]) == 1 and n[2][0][0] == n[3][0][0] == "s":
                    x, y = n[2][0][1], n[3][0][1]
                    tx, ty = [t[2] for t in tokens(x)], [t[2] for t in tokens(y)]
                    if len(tx) == len(ty) and "(" in tx and not decl(x):
                        d = [j for j in range(len(tx)) if tx[j] != ty[j]]
                        if len(d) == 1 and d[0] > tx.index("("):
                            a, z, w = tokens(x)[d[0]]
                            arm = "(%s) ? %s : %s" % (n[1], w, ty[d[0]])
                            alone = tx[d[0] - 1] in ("(", ",") and tx[d[0] + 1] in (")", ",")
                            c.append((b, i, ["s", x[:a] + (arm if alone else "(" + arm + ")") + x[z:]]))
        if not c:
            return False
        b, i, n = self.r.choice(c)
        b[i] = n
        return True

    def m_xor(self, root):
        """a != b <-> a ^ b, a == b <-> !(a ^ b)"""
        c = []
        for _, _, n, k in self.exprs(root):
            if n[0] != "for":
                tk = tokens(n[k])
                c += [(n, k, tk, i) for i in range(len(tk)) if tk[i][2] in ("!=", "==", "^") and is_binary(tk, i)]
        if not c:
            return False
        n, k, tk, i = self.r.choice(c)
        s, op = n[k], tk[i][2]
        a, b = operand(tk, i, -1, PREC[op]), operand(tk, i, 1, PREC[op])
        if a[0] > a[1] or b[0] > b[1]:
            return False
        lo, hi = tk[a[0]][0], tk[b[1]][1]
        x, y = s[lo:tk[a[1]][1]], s[tk[b[0]][0]:hi]
        if op == "^":
            x, y = (e if re.fullmatch(r"[\w.\->\[\]]+|\([^()]*\)", e) else "(" + e + ")" for e in (x, y))
            new = "%s != %s" % (x, y)
        else:
            if y in ("0", "NULL"):
                return False
            new = ("(%s ^ %s)" if op == "!=" else "!(%s ^ %s)") % (x, y)
        n[k] = s[:lo] + new + s[hi:]
        return True

    def m_step(self, root):
        """a[i] in a loop -> a pointer that is stepped, to the element or to the only field used."""
        c = []
        for b in self.bodies(root):
            for p, n in enumerate(b):
                if n[0] == "for":
                    h = [x.strip() for x in n[1].split(";")]
                    m = len(h) == 3 and re.search(r"(?:^|, )(?:(\w+)\+\+|\+\+(\w+))(?:,|$)", h[2])
                    body = n[2]
                elif n[0] in ("while", "do"):
                    h, body = None, n[2] if n[0] == "while" else n[1]
                    m = next((m for m in (re.fullmatch(r"(\w+)\+\+|\+\+(\w+)", x[1]) for x in body if x[0] == "s") if m), None)
                else:
                    continue
                if m:
                    i = m[1] or m[2]
                    names = {x[1] for _, _, y, k in self.exprs(body)
                             for x in re.finditer(r"(?<![\w.>])((?:[A-Za-z_]\w*(?:->|\.))*[A-Za-z_]\w*)\[%s\]" % i, y[k])}
                    c += [(b, p, n, h, body, i, a) for a in sorted(names)]
        if not c:
            return False
        b, p, n, h, body, i, a = self.r.choice(c)
        v = self.fresh(root)
        ty = self.r.choice(self.types(a, root))
        if ty == "void" or a.split(".")[0].split("->")[0] == i:
            return False
        elem, pat = ty, r"(?<![\w.>])%s\[%s\]" % (re.escape(a), i)
        if ty.endswith("*") and self.r.random() < 0.5:  # declared as a pointer, not as an array of pointers
            elem = ty[:-1].strip()
        init = h and re.search(r"(?:^|\W)%s = ([^,]+)" % i, h[0])
        first = a if init and init[1] == "0" else "%s + %s" % (a, init[1] if init else i)
        use = [(y, k) for _, _, y, k in self.exprs(body)]
        fields = {x for y, k in use for x in re.findall(pat + r"(\.\w+)?", y[k])}
        step = v + "++"
        if len(fields) == 1 and "" not in fields and self.r.random() < 0.6:
            f = fields.pop()
            fty = self.r.choice(self.types(f[1:], root))
            start = "&%s[%s]%s" % (a, init[1] if init else i, f)
            for y, k in use:
                y[k] = re.sub(pat + re.escape(f), lambda m: "(*%s)" % v, y[k])
            step = "%s = (%s *)((char *)%s + sizeof(%s))" % (v, fty, v, elem)
            elem = fty
        else:
            start = first
            for y, k in use:
                y[k] = re.sub(pat + r"\.", lambda m: v + "->", y[k])
                y[k] = re.sub(pat, lambda m: "(*%s)" % v, y[k])
        d = ["s", declare(elem + (" *" if not elem.endswith("*") else "*"), v, start)]
        if not h:
            j = next(j for j, x in enumerate(body) if x[0] == "s" and re.fullmatch(r"(%s)\+\+|\+\+(%s)" % (i, i), x[1]))
            body.insert(j + self.r.randrange(2), ["s", step])
            b.insert(p, d)
            return True
        t = re.fullmatch(r"%s < (.+)" % i, h[1])
        alone = not re.search(r"\b%s\b" % i, emit(body)) and h[2] in (i + "++", "++" + i) and first == a and t
        q = self.r.random()
        if alone and q < 0.25 and step == v + "++":  # the end address as bound
            n[1] = "; %s < %s + %s; %s" % (v, a, t[1], step)
        elif alone and q < 0.6:  # count down
            w = next(x for x in ("cnt", "cnt2", "cnt3", "cnt4", "cnt5") if not re.search(r"\b%s\b" % x, emit(root)))
            if q < 0.45 and "continue" not in emit(body):
                b[p] = ["do", body + [["s", step]], "--" + w]
            else:
                n[1] = "; %s; %s, --%s" % (w, step, w)
            b.insert(p, ["s", "int %s = %s" % (w, t[1])])
        else:
            x = [h[2], step]
            self.r.shuffle(x)
            n[1] = "%s; %s; %s" % (h[0], h[1], ", ".join(x))
        b.insert(p, d)
        return True

    def m_flag(self, root):
        """if (x & m) <-> if (0 != (x & m)), mostly in all tests of the function at once."""
        c = []
        for _, _, n, k in self.exprs(root):
            if n[0] in ("if", "while", "do"):
                if FLAG.fullmatch(n[k]):
                    c.append((n, k, 0, len(n[k]), n[k], False))
                    continue
                for m in re.finditer(r"(?:0 != )?(?<![\w)])\((%s)\)(?: != 0)?" % FLAG.pattern, n[k]):
                    whole = m[0].startswith("0 !=") or m[0].endswith("!= 0")
                    if whole or not re.match(r"\s*([=!<>]=|[<>+\-*/])", n[k][m.end():]) and not re.search(r"([=!<>]=|[<>+\-*/!])\s*$", n[k][:m.start()]):
                        c.append((n, k, m.start(), m.end(), m[1], whole))
        if not c:
            return False
        kind = self.r.choice(c)[5]
        c = [x for x in c if x[5] == kind]
        if self.r.random() < 0.3:
            c = [self.r.choice(c)]
        form = self.r.choice(["0 != (%s)", "(%s) != 0"])
        for n, k, a, z, e, _ in sorted(c, key=lambda x: -x[2]):
            alone = a == 0 and z == len(n[k])
            n[k] = n[k][:a] + ((e if alone else "(" + e + ")") if kind else form % e) + n[k][z:]
        return True

    def m_clear(self, root):
        """memset(&s, 0, sizeof(s)) <-> every field set to 0."""
        c = []
        for b in self.bodies(root):
            for i, n in enumerate(b):
                if n[0] != "s":
                    continue
                m = re.fullmatch(r"memset\((&?)(.+), 0, sizeof\((\*?)(.+)\)\)", n[1])
                if m and m[2].strip() == m[4].strip():
                    e, arrow = m[2].strip(), m[3] == "*"
                    for ty in self.types(e, root):
                        names = self.members(ty.rstrip("* ").split()[-1])
                        if not names:
                            continue
                        size = None if m[1] or arrow else re.search(r"\b%s\[(\w+)\]\s*;" % re.escape(re.split(r"\.|->", e)[-1]), self.pre)
                        if size and int(size[1], 0) <= 4:
                            new = [["s", "%s[%d].%s = 0" % (e, j, x)] for j in range(int(size[1], 0)) for x in names]
                        elif m[1] or arrow:
                            new = [["s", e + ("->" if arrow else ".") + x + " = 0"] for x in names]
                        else:
                            continue
                        c.append((b, i, i + 1, new))
                m = re.fullmatch(LVAL + r"(\.|->)(\w+) = 0(?:\.0f)?", n[1])
                if m:
                    same = re.compile(re.escape(m[1] + m[2]) + r"\w+ = 0(?:\.0f)?")
                    z = i + 1
                    while z < len(b) and b[z][0] == "s" and same.fullmatch(b[z][1]):
                        z += 1
                    if z - i > 2:
                        c.append((b, i, z, [["s", ("memset(&%s, 0, sizeof(%s))" if m[2] == "." else "memset(%s, 0, sizeof(*%s))") % (m[1], m[1])]]))
        if not c:
            return False
        b, i, z, new = self.r.choice(c)
        b[i:z] = new
        return True

    WEIGHTS = {"m_move": 8, "m_swapops": 5, "m_invert": 3, "m_decl": 6, "m_temp": 7, "m_param": 2, "m_type": 2,
               "m_assign": 4, "m_return": 1, "m_exprorder": 1, "m_index": 2, "m_unused": 2, "m_block": 2, "m_loop": 1,
               "m_switch": 1, "m_reuse": 2, "m_choose": 1,
               "m_paren": 1, "m_struct": 2, "m_narrow": 2, "m_exit": 3, "m_callarm": 2, "m_xor": 1, "m_step": 2, "m_flag": 1, "m_clear": 1}
    bold = False  # set when the search is stuck: more changes at once

    def mutate(self, root):
        root = json.loads(json.dumps(root))
        done = 0
        want = self.r.choice([1, 2, 3, 4, 5] if self.bold else [1, 1, 1, 2, 2, 3])
        for _ in range(30):
            f = self.r.choices(list(self.WEIGHTS), self.WEIGHTS.values())[0]
            try:
                done += bool(getattr(self, f)(root))
            except (IndexError, ValueError, StopIteration):
                return None
            if done >= want:
                return root
        return root if done else None


# ---------------------------------------------------------------- search
class Target:
    def __init__(self, mod, path, addr, size, tmp):
        self.mod, self.addr, self.tmp = mod, addr, tmp
        self.patience, self.slowest, self.runs, self.stalls = 60.0, 0.0, 0, 0
        raw = open(path, encoding="utf-8").read()
        m = re.search(r"(?m)^// (?:FUNCTION|STUB): \w+ 0x%08x[^\n]*\n" % addr, raw)
        start = m.end()
        brace = raw.index("\n{\n", start)
        end = raw.index("\n}\n", brace)
        self.source = raw[start:end + 3]
        self.head = raw[start:brace + 1]
        text, self.name, _ = isolate(raw, addr)
        pos = text.index(self.source)
        # the annotation line stays in the header part; what follows the function is not needed
        self.pre = text[:pos]
        self.nodes = Parser(strip_inner(raw[brace + 3:end + 3])).block()
        self.pe = PE(os.path.join(C.ROOT, "orig", C.MODULE_FILES[mod]))
        self.orig = self.pe.read(addr - self.pe.image_base, size)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.lo, self.hi = self.pe.image_base + 0x1000, self.pe.image_base + 0x2000000
        self.ol = self.lines(self.orig)
        self.om = [x.split(" ")[0] for x in self.ol]
        self.env = dict(os.environ, PATH=BIN + ";" + os.environ["PATH"], TMP=tmp, TEMP=tmp,
                        INCLUDE=os.path.join(C.ROOT, "include") + ";" + os.path.dirname(path) + ";" + VC + r"\INCLUDE")
        self.flags = "/nologo /c /MT /W0 /O2 /DWIN32 /DNDEBUG /D_WINDOWS".split() + ({"game": ["/GX", "/Ob2"], "logs": ["/GX"]}.get(mod, []))
        if "_gb_" not in os.path.basename(path):
            self.flags.append("/G6")
        with open(os.path.join(tmp, "pre.h"), "w", encoding="utf-8") as f:
            f.write(self.pre)
        with open(os.path.join(tmp, "pre.cpp"), "w") as f:
            f.write('#include "pre.h"\n')
        r = self.cl(["/Ycpre.h", "/Fppre.pch", "/Fopre.obj", "pre.cpp"])
        self.pch = r.returncode == 0
        self.error = ""
        self.full = raw[:start]

    def use_full(self):
        """Compile behind the whole file instead of the declarations only: keeps the bodies that get inlined."""
        with open(os.path.join(self.tmp, "pre.h"), "w", encoding="utf-8") as f:
            f.write(self.full)
        self.pre = self.full
        self.pch = False

    def cl(self, args):
        cmd = [os.path.join(BIN, "cl.exe"), *self.flags, *args]
        t = time.time()
        try:
            r = subprocess.run(cmd, cwd=self.tmp, env=self.env, capture_output=True, text=True, errors="replace",
                               timeout=self.patience)
        except subprocess.TimeoutExpired:  # the optimizer takes minutes for some odd variants
            self.stalls += 1
            return subprocess.CompletedProcess(cmd, 1, "timeout", "")
        self.slowest = max(self.slowest, time.time() - t)
        if self.stalls == 0 and self.runs < 5:  # learn the usual time from the first runs
            self.runs += 1
            if self.runs == 5:
                self.patience = max(3.0, 5 * self.slowest)
        return r

    def lines(self, code):
        out = []
        for _, _, m, o in self.md.disasm_lite(bytes(code), self.addr):
            if m[0] == "j" or m == "call" and o.startswith("0x"):
                out.append(m)
            else:
                out.append(m + " " + re.sub(r"0x[0-9a-f]{8}", lambda x: "G" if self.lo <= int(x[0], 16) < self.hi else x[0], o))
        while out and out[-1].startswith("nop"):
            out.pop()
        return out

    def score(self, variants):
        """One distance per variant: 0 = match, lower is better, None = does not compile.
        All variants go into one compiler run, because starting it takes most of the time."""
        for i, nodes in enumerate(variants):
            with open(os.path.join(self.tmp, "v%d.cpp" % i), "w", encoding="utf-8") as f:
                f.write('#include "pre.h"\n' + self.head + "{\n" + emit(nodes) + "}\n")
        r = self.cl((["/Yupre.h", "/Fppre.pch"] if self.pch else []) + ["v%d.cpp" % i for i in range(len(variants))])
        if r.returncode:
            self.error = r.stdout[-300:]
        out = []
        for i in range(len(variants)):
            obj = os.path.join(self.tmp, "v%d.obj" % i)
            out.append(self.score_obj(obj) if os.path.exists(obj) else None)
            if os.path.exists(obj):
                os.remove(obj)
        return out

    def score_obj(self, obj):
        o, best = RefObj(obj), None
        pre = C.mangled_prefixes(self.name)
        for n, value, sec, typ in o.symbols:
            if sec <= 0 or not typ & 0x20 or not any(n.startswith(p) for p in pre):
                continue
            s = o.sections[sec - 1]
            code = bytearray(o.data[s["ptr"] + value:s["ptr"] + s["size"]])
            q = self.distance(o, code, list(o.refs(sec, value)))
            best = q if best is None else min(best, q)
        return best

    def distance(self, o, code, refs):
        orig = self.pe.read(self.addr - self.pe.image_base, len(code)) or b""
        mask = {off + j for off, *_ in refs for j in range(4)}
        if len(orig) == len(code) and all(i in mask or code[i] == orig[i] for i in range(len(code))):
            return 0.0 if all(self.ref_ok(o, orig, *x) for x in refs) else 0.5
        for off, rtype, _, _ in refs:
            if rtype == 6:
                struct.pack_into("<I", code, off, self.lo + 0x1000)
        new = self.lines(code)
        full = difflib.SequenceMatcher(None, self.ol, new, autojunk=False)
        mnem = difflib.SequenceMatcher(None, self.om, [x.split(" ")[0] for x in new], autojunk=False)
        total = len(self.ol) + len(new)
        a = total - 2 * sum(m.size for m in full.get_matching_blocks())
        b = total - 2 * sum(m.size for m in mnem.get_matching_blocks())
        return 1.0 + a + 2 * b

    def ref_ok(self, o, orig, off, rtype, addend, sym):
        raw = struct.unpack_from("<I", orig, off)[0]
        if rtype != 6:
            return True
        target = (raw - addend) & 0xffffffff
        g = GLOBAL.match(sym[0])
        if g:
            return int(g.group(1), 16) == target
        if sym[0].startswith(("__real@", "??_C@", "$SG")) and sym[2] > 0:
            want = o.contents(sym)
            if sym[0].startswith("__real@"):
                want = want[:int(sym[0].split("@")[1])]
            elif b"\0" in want:
                want = want[:want.index(b"\0") + 1]
            return self.pe.read(target - self.pe.image_base, len(want)) == want
        return True


def result_path(mod, addr):
    return os.path.join(C.ROOT, "build", "autoperm", mod, "%08x.txt" % addr)


def load_result(mod, addr):
    try:
        return json.load(open(result_path(mod, addr), encoding="utf-8"))
    except (OSError, ValueError):
        return None


def work(job):
    mod, path, addr, size, seconds, seed, wide = job
    above, per_score, keep = WIDE if wide else NARROW
    tmp = tempfile.mkdtemp(prefix="ap_")
    try:
        t = Target(mod, path, addr, size, tmp)
        start = t.score([t.nodes])[0]
        if start != 0 and t.full != t.pre:
            small, pch = t.pre, t.pch
            t.use_full()
            other = t.score([t.nodes])[0]
            if other is not None and (start is None or other < start):
                start = other
                r = t.cl(["/Ycpre.h", "/Fppre.pch", "/Fopre.obj", "pre.cpp"])  # faster, if bodies in it still get inlined
                t.pch = r.returncode == 0
                if t.pch and t.score([t.nodes])[0] != start:
                    t.pch = False
            else:
                # the precompiled header still belongs to the short text
                t.pre, t.pch = small, pch
                with open(os.path.join(tmp, "pre.h"), "w", encoding="utf-8") as f:
                    f.write(small)
        if start is None:
            return addr, None, None, 0, "does not compile: " + t.error[-150:]
        sha = hashlib.sha1((t.pre + t.source).encode()).hexdigest()
        rnd, pool, seen, tries = random.Random(seed), [(start, 0, t.nodes)], set(), 0
        old = load_result(mod, addr)
        if old and old["sha"] == sha and old["score"] < start:
            pool.append((old["score"], 1, old["nodes"]))
        pool.sort(key=lambda x: x[:2])
        mut = Mutator(rnd, t.pre, t.head)
        end = time.time() + seconds
        stuck = 0
        while time.time() < end and pool[0][0] > 0:
            batch, idle = [], 0
            while len(batch) < BATCH and idle < 500:
                nodes = mut.mutate(pool[min(int(rnd.expovariate(0.12 if wide else 0.35)), len(pool) - 1)][2])
                key = nodes and hash(emit(nodes))
                if not nodes or key in seen:
                    idle += 1
                    continue
                seen.add(key)
                batch.append(nodes)
            if not batch:
                break
            tries += len(batch)
            limit, top = pool[0][0] + above, pool[0][0]
            new = [(s, tries, n) for s, n in zip(t.score(batch), batch) if s is not None and s <= limit]
            if not new:
                continue
            pool += new
            pool.sort(key=lambda x: (x[0], len(emit(x[2]))))
            # only some variants per score, so that equal ones do not crowd out the rest
            kept, per = [], {}
            for x in pool:
                per[x[0]] = per.get(x[0], 0) + 1
                if per[x[0]] <= per_score:
                    kept.append(x)
            pool = kept[:keep]
            stuck = 0 if pool[0][0] < top else stuck + 1
            mut.bold = stuck % 40 > (10 if wide else 25)  # in turns, about every 500 variants
        best = pool[0]
        if best[0] < start:
            os.makedirs(os.path.dirname(result_path(mod, addr)), exist_ok=True)
            with open(result_path(mod, addr), "w", encoding="utf-8") as f:
                json.dump(dict(score=best[0], start=start, sha=sha, path=path, text=t.head + "{\n" + emit(best[2]) + "}\n",
                               nodes=best[2]), f)
        return addr, start, best[0], tries, ""
    except Exception as e:  # noqa: BLE001  one odd function must not stop the run
        return addr, None, None, 0, f"{type(e).__name__}: {e}"
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def whole_file_matches(mod, path, addr, size, raw):
    """The search compiles one function; the finished file can still give other registers."""
    tmp = tempfile.mkdtemp(prefix="ap_")
    try:
        t = Target(mod, path, addr, size, tmp)
        with open(os.path.join(tmp, "whole.cpp"), "w", encoding="utf-8") as f:
            f.write(raw)
        t.cl(["whole.cpp"])
        obj = os.path.join(tmp, "whole.obj")
        return os.path.exists(obj) and t.score_obj(obj) == 0
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def apply(mod):
    size = {int(r["address"], 16): int(r["size"])
            for r in csv.DictReader(open(os.path.join(C.ROOT, "data", mod, "functions.csv")))}
    for p in sorted(glob.glob(os.path.join(os.path.dirname(result_path(mod, 0)), "*.txt"))):
        r = json.load(open(p, encoding="utf-8"))
        if r["score"] != 0:
            continue
        addr = int(os.path.basename(p)[:-4], 16)
        # results may come from another checkout: use the same file in this one
        path = os.path.join(C.ROOT, "src", mod, os.path.basename(r["path"]))
        if not os.path.exists(path):
            continue
        raw = open(path, encoding="utf-8").read()
        m = re.search(r"(?m)^// STUB: (\w+) 0x%08x[^\n]*\n" % addr, raw)
        if not m:
            continue
        end = raw.index("\n}\n", raw.index("\n{\n", m.end())) + 3
        raw = raw[:m.start()] + "// FUNCTION: %s 0x%08x\n" % (m[1], addr) + r["text"] + raw[end:]
        if not whole_file_matches(mod, path, addr, size[addr], raw):
            print(f"0x{addr:08x} skipped: no match when the whole file is compiled")
            continue
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(raw)
        print(f"0x{addr:08x} applied to {os.path.relpath(path, C.ROOT)}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("--min", type=float, default=90)
    ap.add_argument("--max", type=float, default=100)
    ap.add_argument("--seconds", type=float, default=120)
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4) - 2))
    ap.add_argument("--wide", action="store_true", help="keep worse variants too and change more at once; for long runs")
    ap.add_argument("--only", nargs="*")
    ap.add_argument("--new", action="store_true", help="only stubs without a result of an earlier run")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()
    mod = args.module
    if args.apply:
        return apply(mod)
    data = os.path.join(C.ROOT, "data", mod)
    pct = {int(r["address"], 16): float(r["match"]) for r in csv.DictReader(open(os.path.join(data, "compare.csv")))}
    size = {int(r["address"], 16): int(r["size"]) for r in csv.DictReader(open(os.path.join(data, "functions.csv")))}
    only = {int(a, 16) for a in args.only or []}
    seed = int(time.time())
    jobs = [(mod, path, addr, size[addr], args.seconds, seed + addr, args.wide) for kind, addr, _, path, _ in C.annotations(mod)
            if kind == "STUB" and addr in size and (addr in only if only else args.min <= pct.get(addr, 0) < args.max)]
    jobs = [j for j in jobs if not (load_result(mod, j[2]) or {"score": 1})["score"] == 0]
    if args.new:
        jobs = [j for j in jobs if not load_result(mod, j[2])]
    jobs.sort(key=lambda j: j[3])
    print(f"{len(jobs)} stubs, {args.jobs} at a time, about {len(jobs) * args.seconds / args.jobs / 60:.0f} min at most", flush=True)
    found = 0
    with mp.Pool(args.jobs) as pool:
        for addr, a, b, n, err in pool.imap_unordered(work, jobs):
            found += b == 0
            print(f"0x{addr:08x} " + (err if err else f"{a:g} -> {b:g}{'  MATCH' if b == 0 else ''}  ({n} variants)"), flush=True)
    print(f"{found} matches; write them to src/ with --apply")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    main()
