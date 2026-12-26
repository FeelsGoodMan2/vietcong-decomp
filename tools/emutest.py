"""Differential test of recompiled functions: does our code behave like the original?

Emulates the original function from the DLL and ours from build/<module>/*.obj on the same made-up inputs and
compares what can be seen from outside: calls with their arguments, memory writes (at every call and at the end)
and the return value. For functions marked STUB, whose bytes differ. Build first: tools/build.ps1 <module>.

Usage: .venv/Scripts/python tools/emutest.py game|logs|pd3d8 0xADDR... [options]
       .venv/Scripts/python tools/emutest.py game|logs|pd3d8 --all [--jobs 12] [--seconds 20] [--out FILE]

Verdicts
  DIFF   the first difference, with the input that shows it; worth a look by a human
  OK     no difference; how many branches of the original (and of ours) the finished runs covered
  WEAK   no difference, but few branches covered or few runs finished: says little
  ERROR  could not be tested (not compiled, unknown callee, instruction that is not emulated ...)

How it works
  Memory is made up on first use, as a value that serves as pointer and as float, or a small number. Every value has
  a name that does not depend on addresses, shown in the output and accepted by --set:
    [[A1+8]+4]+64   memory reached from argument 1 (also `this`, or a plain address of a global)
    a2              value of argument 2;   Name#0   result of the first call of Name;   Name#0.1+4   what it wrote
                    to its argument 1;   Name#0.1@4   the same in a local, if the size of the argument is unknown
  Callees that both sides call are not executed: the call is recorded, and result and output parameters are made up.
  Callees that only one side calls (the other has them inline) are executed. The number of arguments comes from the
  decorated names, `ret n` and tables; for virtual calls from the classes in the source and the stack balance.
  The search follows the compares of both sides: it changes the inputs that took part in a branch.
  A difference counts only if it survives rounding noise, other junk in uninitialised locals and other addresses.

Options for a single function
  --seconds S      time per function, large ones get more  --seed N     run only this seed (with --set: replay)
  --set NAME=VAL   fix an input: 0x10, 1.5                 -v           both call traces of the difference
  --exec 0xADDR    execute this callee, --stub 0xADDR[:NARGS] never execute it
  --vcall OFF:N    the virtual method at vtable offset OFF (hex) takes N arguments
"""
import argparse
import math
import multiprocessing
import os
import random
import re
import struct
import sys
import time
import traceback
import zlib
from collections import Counter

from capstone import x86

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import ROOT  # noqa: E402
from emulink import (OWN, UNRESOLVED, VALUE, Flow, Linked, Module, Sig, Types, c_signature,  # noqa: E402
                     demangle, import_signature, split_commas)
from emux86 import FS, M32, R32, STACK, Machine, Stop, f2i, i2f, is_stack, md  # noqa: E402

M64 = (1 << 64) - 1
THIS = 0x60000000                   # the object the method is called on
ARGS = 0x50000000                   # what pointer argument i points to: ARGS + i * REGION
HEAP = 0x64000000                   # result of allocation i: HEAP + i * REGION
REGION = 0x100000
POINTER = "pointer"                 # override: a pointer, not a small number
JUNK = (0x3f8abcd0, 0x40490fd0)     # contents of uninitialised locals
SAVED = 0x11110001, 0x11110002, 0x11110003, 0x11110004      # ebx, ebp, esi, edi at entry, see Machine.run
MAX_STEPS = 25000
MIN_COVERAGE, MIN_RUNS = 0.6, 20    # for the verdict OK


def mix(a, b):
    """A 64 bit hash, never a valid address."""
    x = (a * 0x9E3779B97F4A7C15 + (b & M64) + 0x632BE59BD9B4E019) & M64
    x = ((x ^ x >> 29) * 0xBF58476D1CE4E5B9) & M64
    return x ^ x >> 32 | 1 << 63


# ---------------------------------------------------------------- inputs
class Env:
    """The made-up world both sides run in: values by key. The key of memory is its address, or, if a made-up
    pointer leads there, a hash of (key of that pointer, offset), so that it does not depend on the address."""
    TOPS = [0x3e00, 0x3e80, 0x3f00, 0x3f80, 0x4000, 0x4080, 0x4100]     # floats from 0.125 to 16

    def __init__(self, seed, overrides, salt=0, junk=JUNK[0]):
        self.seed, self.overrides, self.salt, self.junk = seed, overrides, salt, junk
        self.small = (6, 40, 100, 170)[mix(seed, 1) & 3]       # of 256 values
        self.values, self.slots, self.origin = {}, {}, {}

    def key(self, a):
        """Key of the memory at address a."""
        slot = self.slots.get(a >> 16) or self.slots.get((a >> 16) - 1)     # an object may be larger than a slot
        if not slot:
            return a
        k = mix(slot[1], a - slot[0])
        self.origin.setdefault(k, (slot[1], a - slot[0]))
        return k

    def value(self, key):
        v = self.values.get(key)
        if v is None:
            v = self.overrides.get(key)
            h = mix(key, self.seed)
            if v is None and h & 255 < self.small:
                v = (0, 0, 1, 1, 2, 3, 4, 0)[h >> 8 & 7]
            elif v is None or v == POINTER:
                v = self.pointer(key)
            self.values[key] = v
        return v

    def pointer(self, key):
        """A fresh 64 KB slot whose address is a plausible float; past 1700 of them only the float."""
        h = mix(mix(key, self.seed), self.salt)
        page = (self.TOPS[h % 7] | (h >> 8 & 127) | (0x8000 if h >> 16 & 255 < 80 else 0))
        low = 0x4000 + (h >> 24 & 0x3ff) * 16
        if len(self.slots) < 1700:
            while page in self.slots:
                page = page + 1 if page & 0x7fff < 0x417f else (page & 0x8000 ^ 0x8000) | 0x3e00
            self.slots[page] = (page << 16 | low, key)
        return page << 16 | low

    def name(self, key):
        """How the output and --set call the value with this key."""
        at = self.origin.get(key)
        if at is None:
            for i in range(16):
                if ARGS + i * REGION <= key < ARGS + (i + 1) * REGION:
                    return offset("A%d" % (i + 1), key - ARGS - i * REGION)
            if THIS <= key < THIS + REGION:
                return offset("this", key - THIS)
            return "%x" % key
        if isinstance(at, str):
            return at
        return offset("[%s]" % self.name(at[0]), at[1])


def offset(base, n):
    return base + ("+%x" % n if n > 0 else "-%x" % -n if n else "")


def parse_key(s):
    """Key of a name printed by Env.name."""
    m = re.match(r"(\[.*\]|A\d+|this|[0-9a-f]{8})(?:([+-])([0-9a-f]+))?$", s)
    if not m:
        return mix(zlib.crc32(s.encode()), 0)
    off = int(m[3] or "0", 16) * (-1 if m[2] == "-" else 1)
    if m[1][0] == "[":
        return mix(parse_key(m[1][1:-1]), off)
    return off + (THIS if m[1] == "this" else ARGS + (int(m[1][1:]) - 1) * REGION if m[1][0] == "A" else int(m[1], 16))


# ---------------------------------------------------------------- one run of one side
class Side(Machine):
    def __init__(self, case, env, own, noise=None):
        span = (case.own.entry, case.own.stop) if own else (case.addr, case.end)
        super().__init__(span[0], span[0], span[1], case.max_steps, noise)
        self.case, self.env, self.own = case, env, own
        self.blocks = case.blocks[own]
        self.calls = []             # (name, object, arguments, length of the write log before the call)
        self.counts, self.allocated = {}, 0
        self.passed = []            # (address, name, size) of locals whose address a callee got
        self.junk_used = False

    def code(self, ip):
        if OWN <= ip < self.case.own.end:
            return self.case.own.read(ip, 4000)
        m = self.case.module
        return m.pe.read(ip - m.base, 4000) if m.text[0] <= ip < m.text[1] else None

    def made_up(self, a):
        """Is a in one of the regions a sensible program could reach, not somewhere due to a random index?"""
        page = a >> 16
        return page in self.env.slots or page - 1 in self.env.slots or ARGS <= a < HEAP + 256 * REGION \
            or self.case.module.base <= a < self.case.module.image_end or OWN <= a < self.case.own.end \
            or FS <= a < FS + 0x1000

    def input(self, key):
        self.reads.append(key)
        return self.env.value(key)

    def miss(self, a):
        """First access to an aligned dword."""
        if a < 0x10000:
            raise Stop("null", a)
        if a in self.case.own.unresolved:
            raise Stop("callee without address: %s" % self.case.own.unresolved[a])
        if is_stack(a):
            at = max((p for p in self.passed if p[0] <= a < p[0] + p[2]), default=None, key=lambda p: p[0])
            if at:
                v = self.input(self.named("%s@%x" % (at[1], a - at[0])))
            else:
                self.junk_used, v = True, self.env.junk
        elif OWN <= a < self.case.own.end:
            v = int.from_bytes(self.case.own.read(a, 4) or b"", "little")
        else:
            v = self.case.initial(a, self.env)
            if v is None:
                if not self.made_up(a):
                    raise Stop("wild", a)
                v = self.input(self.env.key(a))
        self.mem[a] = v
        return v

    def address_registers(self, a):
        """Register values that make up the address a in the block where the run stopped."""
        for ins in md.disasm(self.code(self.at) or b"", self.at):
            for o in ins.operands:
                if o.type == x86.X86_OP_MEM and o.mem.segment != x86.X86_REG_FS:
                    regs = [self.R[R32[ins.reg_name(r)]] for r in (o.mem.base, o.mem.index) if r]
                    scaled = zip(regs, (1, o.mem.scale) if o.mem.base else (o.mem.scale,))
                    if (sum(v * n for v, n in scaled) + o.mem.disp - a) & M32 < 4:
                        return regs
            if ins.mnemonic in ("ret", "jmp"):
                break
        return [a]

    # ---- calls
    def call(self, target, ret, site):
        """Returns the next address: the callee to execute it, `ret` if it was replaced."""
        handler = self.case.handler(target)
        if handler is None:
            R = self.R
            R[4] = (R[4] - 4) & M32
            self.wr(R[4], ret)
            return target
        handler(self, target, site)
        return ret

    def arg(self, i):
        return self.rd(self.R[4] + 4 * i)

    def key_of_call(self, name):
        n = self.counts.get(name, 0)
        self.counts[name] = n + 1
        return "%s#%d" % (name, n)

    def named(self, name):
        key = mix(zlib.crc32(name.encode()), 0)
        self.env.origin.setdefault(key, name)
        return key

    def text_at(self, a, limit=200):
        """Bytes up to the terminator, only what is already there."""
        out = bytearray()
        while len(out) < limit:
            if is_stack(a) and a & ~3 not in self.mem:
                break
            c = self.rb(a)
            if not c:
                break
            out.append(c)
            a += 1
        return bytes(out)

    def seen(self, v, p=VALUE):
        """A dword as it can be compared between the sides: addresses of locals and of our data differ."""
        if is_stack(v):
            if p.text:
                return "local", self.text_at(v)
            return "local", tuple(self.seen(self.mem[v + 4 * i]) if v + 4 * i in self.mem and not v & 3 else None
                                  for i in range(p.size))
        if p.mask != M32:
            return v & p.mask
        if v in SAVED:              # a saved register taken for an argument
            return None
        if OWN <= v < self.case.own.end:
            return "own", v, self.text_at(v)
        return v

    def stub(self, target, name, sig, count, this=None, pop=None):
        """Record a call and make up its results. count: dwords of arguments, pop: bytes the callee removes."""
        env, R = self.env, self.R
        label = self.key_of_call(name)
        raw = [self.arg(i) for i in range(count)]
        params, i = [], 0
        for p in sig.params:
            params.append((i, p))
            i += p.n
        typed = {i: p._replace(size=0) if p.out and i < count and is_stack(raw[i])
                 and self.case.only_output(target, i, p, sig) else p for i, p in params}
        self.calls.append((name, None if this is None else self.seen(this),
                           [self.seen(v, typed.get(i, VALUE)) for i, v in enumerate(raw)], len(self.log)))
        for i, p in params:
            a = raw[i] if i < count else 0
            if a < 0x10000 or p.n > 1:
                continue
            into = "%s.%d" % (label, i + 1)
            if p.out and not a & 3 and (p.size <= 4 or p.size <= 16 and is_stack(a)):
                for q in range(p.size):
                    self.wr(a + 4 * q, self.input(self.named(offset(into, 4 * q))))
            elif is_stack(a):
                self.passed.append((a, into, 4 * p.size or 0x200))
        if this is not None and is_stack(this):
            self.passed.append((this, label + ".0", 0x200))
        if sig.ret == "p" and count:
            R[0] = raw[0]
        elif sig.ret == "f":
            self.S.append(i2f(self.input(self.named(label))))
        else:
            R[0] = self.input(self.named(label))
        R[1], R[2] = 0x3c000004, 0x3c000008
        R[4] = (R[4] + (4 * count if pop is None else pop)) & M32

    def indirect(self, target, site):
        """Call through a made-up pointer: a virtual method or a function pointer."""
        if target < 0x10000:
            raise Stop("null", target)
        env, case = self.env, self.case
        slot = env.slots.get(target >> 16)
        if not slot or slot[0] != target:
            raise Stop("call of %x" % target)
        at, this, name = env.origin.get(slot[1]), None, None
        off = None
        if isinstance(at, tuple):                   # [table + off], table = [object]
            off = at[1]
            obj = env.origin.get(at[0], at[0])
            name = "v%x" % (off & M32)
            if isinstance(obj, tuple) and env.values.get(obj[0]):
                this = (env.values[obj[0]] + obj[1]) & M32
            elif isinstance(obj, int):
                this = obj
        name = name or "(%s)" % env.name(slot[1])
        popped, pushed = case.sites.get(site, (0, 0))
        count = popped or (pushed if off is None else 0)        # a function pointer may be __cdecl
        sig = case.virtual_signature(off, count, site in case.float_result)
        self.stub(None, name, sig, count, this, 4 * popped)


# ---------------------------------------------------------------- C runtime
def text(i, limit=2000):
    return lambda m: m.text_at(m.arg(i), limit)


def write_text(m, a, s):
    for i, c in enumerate(s + b"\0"):
        m.wb(a + i, c)


def integer_result(f):
    def run(m, target, site):
        m.R[0] = f(m) & M32
        m.R[1], m.R[2] = 0x3c000004, 0x3c000008
    return run


def copy(m, n=None):
    dst, src, n = m.arg(0), m.arg(1), m.arg(2) if n is None else n
    if n > MAX_STEPS:
        raise Stop("steps")
    data = [m.rb(src + i) for i in range(n)]
    for i, c in enumerate(data):
        m.wb(dst + i, c)
    return dst


def fill(m):
    if m.arg(2) > MAX_STEPS:
        raise Stop("steps")
    for i in range(m.arg(2)):
        m.wb(m.arg(0) + i, m.arg(1))
    return m.arg(0)


def order(a, b):
    return (a > b) - (a < b)


def find(m, s, what, last=False):
    if not what[0:1]:
        return m.arg(0)
    i = s.rfind(what) if last else s.find(what)
    return m.arg(0) + i if i >= 0 else 0


def copy_text(m, append=False, limit=None):
    dst, s = m.arg(0), m.text_at(m.arg(1), 2000)
    if append:
        write_text(m, dst + len(m.text_at(dst, 2000)), s)
    elif limit is None:
        write_text(m, dst, s)
    else:
        if limit > MAX_STEPS:
            raise Stop("steps")
        for i in range(limit):
            m.wb(dst + i, s[i] if i < len(s) else 0)
    return dst


def number(s, kind):
    q = re.match(rb"\s*[-+]?\d+" if kind is int else rb"\s*[-+]?(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?", s)
    return kind(q[0]) if q else kind(0)


FORMAT = re.compile(rb"%([-+ #0]*)(\*|\d*)(?:\.(\*|\d*))?(I64|[hlL]?)([a-zA-Z%])")


def format_text(m, fmt, arg):
    """sprintf; arg(i) reads dword i of the variable arguments. Returns (text, dwords used)."""
    used = 0

    def one(q):
        nonlocal used
        flags, width, precision, size, kind = q.groups()
        if kind == b"%":
            return b"%"
        if b"*" in (width, precision):
            raise Stop("format")
        spec = "%" + flags.decode() + width.decode() + ("." + precision.decode() if precision is not None else "")
        v = arg(used)
        used += 1
        if kind in b"eEfgG" or size == b"I64":
            v |= arg(used) << 32
            used += 1
            if kind in b"eEfgG":
                x = m.shake(struct.unpack("<d", v.to_bytes(8, "little"))[0])
                return (spec + kind.decode()).__mod__(x).encode()
        if kind == b"s":
            return ((spec + "s") % m.text_at(v).decode("latin-1")).encode("latin-1")
        if kind == b"c":
            return bytes([v & 255])
        bits = 64 if size == b"I64" else 16 if size == b"h" else 32
        v &= (1 << bits) - 1
        if kind in b"di":
            v = v - (1 << bits) if v >> (bits - 1) else v
        elif kind not in b"xXu":
            raise Stop("format")
        return ((spec + {"u": "d", "i": "d"}.get(kind.decode(), kind.decode())) % v).encode()
    return FORMAT.sub(one, fmt), used


def sprintf(m, pointer=False):
    fmt = m.text_at(m.arg(1), 2000)
    if len(fmt) > 1000:
        raise Stop("format")
    base = m.arg(2) if pointer else None
    out, _ = format_text(m, fmt, lambda i: m.rd(base + 4 * i) if pointer else m.arg(2 + i))
    write_text(m, m.arg(0), out)
    return len(out)


def variadic(sig):
    """Other functions with `...`: the format string tells the number of arguments."""
    def run(m, target, site):
        name = m.case.label(target)
        fixed = sum(p.n for p in sig.params)
        count = fixed
        if sig.params and sig.params[-1].text:
            try:
                count += format_text(m, m.text_at(m.arg(fixed - 1), 1000), lambda i: m.arg(fixed + i))[1]
            except Stop:
                pass
        m.stub(target, name, sig, count, pop=0)
    return run


def allocate(m, target, site):
    label = m.key_of_call("alloc")
    v = m.input(m.named(label))
    m.allocated += 1
    m.R[0] = HEAP + m.allocated * REGION if v else 0
    m.R[1], m.R[2] = 0x3c000004, 0x3c000008


def release(m, target, site):
    m.stub(None, "free", Sig("A", "v", M32, [VALUE], False), 1, pop=0)


def file_read(m, target, site):
    """fread: made-up contents of the first 256 bytes."""
    name = "fread#%d.1" % m.counts.get("fread", 0)
    to, size = m.arg(0), m.arg(1) * m.arg(2)
    m.stub(None, "fread", Sig("A", "i", M32, [VALUE] * 4, False), 4, pop=0)
    if to >= 0x10000:
        for i in range(0, min(size, 256), 4):
            v = m.input(m.named(offset(name, i)))
            if size - i >= 4:
                m.wr(to + i, v)
            else:
                for j in range(size - i):
                    m.wb(to + i + j, v >> 8 * j & 255)


def float_function(f, n=1, on_stack=False):
    """Math function with arguments on the x87 stack (__CIxxx) or doubles on the stack."""
    def run(m, target, site):
        args = [m.rdq(m.R[4] + 8 * i) for i in range(n)] if on_stack else [m.S.pop() for _ in range(n)][::-1]
        try:
            m.S.append(float(f(*map(m.shake, args))))
        except (ValueError, OverflowError, ZeroDivisionError):
            m.S.append(math.nan)
    return run


def ftol(m, target, site):
    v = m.to_int(m.S.pop(), 64, truncate=True)
    m.R[0], m.R[2] = v & M32, v >> 32


def chkstk(m, target, site):
    m.R[4] = (m.R[4] - m.R[0]) & M32


def lower(s):
    return bytes(c + 32 if 65 <= c < 91 else c for c in s)


def unsupported(m, target, site):
    raise Stop("exception")


RUNTIME = {
    "__ftol": ftol, "__chkstk": chkstk, "__alloca_probe": chkstk,
    "_malloc": allocate, "??2@YAPAXI@Z": allocate, "_calloc": allocate, "_free": release, "_fread": file_read, "??3@YAXPAX@Z": release,
    "__CxxThrowException@8": unsupported, "__EH_prolog": unsupported,
}
for _name, _f in {
        "rand": lambda m: m.input(m.named(m.key_of_call("rand"))) & 0x7fff,
        "memcpy": copy, "memmove": copy, "memset": fill, "sprintf": sprintf, "vsprintf": lambda m: sprintf(m, True),
        "memcmp": lambda m: order(*(bytes(m.rb(m.arg(k) + i) for i in range(min(m.arg(2), MAX_STEPS))) for k in (0, 1))),
        "strlen": lambda m: len(text(0)(m)), "strcmp": lambda m: order(text(0)(m), text(1)(m)),
        "_stricmp": lambda m: order(lower(text(0)(m)), lower(text(1)(m))),
        "strncmp": lambda m: order(text(0)(m)[:m.arg(2)], text(1)(m)[:m.arg(2)]),
        "strcpy": copy_text, "strcat": lambda m: copy_text(m, True), "strncpy": lambda m: copy_text(m, limit=m.arg(2)),
        "strchr": lambda m: find(m, text(0)(m) + b"\0", bytes([m.arg(1) & 255])),
        "strrchr": lambda m: find(m, text(0)(m) + b"\0", bytes([m.arg(1) & 255]), True),
        "strstr": lambda m: find(m, text(0)(m), text(1)(m)),
        "toupper": lambda m: m.arg(0) - 32 if 97 <= m.arg(0) < 123 else m.arg(0),
        "tolower": lambda m: m.arg(0) + 32 if 65 <= m.arg(0) < 91 else m.arg(0),
        "isdigit": lambda m: 4 * (48 <= m.arg(0) < 58), "atoi": lambda m: number(text(0)(m), int),
        "atol": lambda m: number(text(0)(m), int)}.items():
    RUNTIME["_" + _name] = integer_result(_f)
RUNTIME["_atof"] = lambda m, target, site: m.S.append(number(text(0)(m), float))
for _name in "acos asin atan exp log sqrt tan sin cos floor ceil fabs".split():
    RUNTIME["__CI" + _name] = float_function(getattr(math, _name))
    RUNTIME["_" + _name] = float_function(getattr(math, _name), on_stack=True)
for _name in "pow fmod atan2".split():
    RUNTIME["__CI" + _name] = float_function(getattr(math, _name), 2)
    RUNTIME["_" + _name] = float_function(getattr(math, _name), 2, True)
# executed on both sides
PURE = {"__allmul", "__alldiv", "__aulldiv", "__allshl", "__allshr", "__aullshr", "__allrem", "__aullrem", "_wcslen",
        "_wcscpy", "_wcscat", "_wcscmp"}


# ---------------------------------------------------------------- one function
class Case:
    """One annotated function: its two versions, what their callees are, and the search for a difference."""

    def __init__(self, module, addr, options, execute=()):
        self.module, self.addr, self.options = module, addr, options
        self.own = Linked(module, addr)
        self.end = addr + module.size[addr]
        self.path = module.notes[addr][2]
        self.types = Types.of(self.path)
        self.max_steps = MAX_STEPS
        self.blocks = {}, {}
        self.sites, self.float_result, self.flows = {}, set(), {}
        self.handlers, self.labels = {}, {}
        self.signature = demangle(self.own.symbol, self.types) or c_signature(self.own.symbol) \
            or Sig("A", "i", M32, [], False)
        if self.signature.convention == "A" and not self.signature.params and self.own.symbol[0] == "_":
            self.signature = self.source_signature()
        self.symbol_at = {}
        for sym, addrs in module.known.items():
            if sym in RUNTIME or sym in PURE:
                for a in addrs:
                    self.symbol_at[a] = sym
        self.symbol_at.update({a: s for a, s in self.own.symbols.items() if a not in self.symbol_at})
        self.vcalls = dict((int(x.split(":")[0], 16), int(x.split(":")[1])) for x in options.vcall)
        self.stubs = {int(x.split(":")[0], 16): int((x.split(":") + ["-1"])[1]) for x in options.stub}
        self.execute = self.inlined() | set(execute) | {int(x, 16) for x in options.exec}
        for a in self.execute:
            self.flow(a)

    def source_signature(self):
        """extern "C" functions: parameters from the source."""
        for line in open(self.path, encoding="utf-8", errors="replace"):
            m = re.match(r"([\w\s*]+?)\b%s\s*\(([^;{)]*)\)\s*\{?\s*$" % re.escape(self.own.symbol[1:]), line)
            if m:
                params = [] if m[2].strip() in ("", "void") else [self.types.param(p) for p in split_commas(m[2])]
                ret = "f" if re.search(r"\b(float|double)\s*$", m[1]) else "v" if "void " in m[1] else "i"
                return Sig("A", ret, M32, params, False)
        return Sig("A", "i", M32, [VALUE] * 4, False)

    # ---- callees
    def flow(self, a):
        """Control flow of a function that gets executed; its indirect calls become known."""
        if a not in self.flows:
            if OWN <= a < self.own.end:
                sec = max(s for s in self.own.start if s <= a)
                lo, hi = a, sec + len(self.own.data[self.own.start.index(sec)])
                read = self.own.read
            else:
                lo, hi = a, a + self.module.size.get(a, 0x1000)

                def read(x, n):
                    return self.module.pe.read(x - self.module.base, n)
            f = self.flows[a] = Flow(read, lo, hi, self.pop_of, self.guesses)
            self.sites.update(f.sites)
            self.float_result |= f.float_result
        return self.flows[a]

    def inlined(self):
        """Callees to execute because only one side calls them."""
        own_code = {self.own.entry}
        sides = [{self.addr}, own_code]
        while True:
            calls = []
            for side in sides:
                todo, out = list(side), set()
                seen = set(todo)
                while todo:
                    for t in self.flow(todo.pop()).calls.values():
                        if OWN <= t < self.own.end:         # a local function of ours
                            if t not in seen:
                                seen.add(t)
                                todo.append(t)
                        else:
                            out.add(t)
                calls.append(out)
            done = sides[0] | sides[1]
            single = {t for t in calls[0] ^ calls[1] if t not in done and t in self.module.size
                      and t not in self.stubs and self.symbol_at.get(t) not in RUNTIME}
            unknown = [t for t in calls[1] if t >= UNRESOLVED]
            only = [t for t in single if t in calls[0]]
            if len(unknown) == len(only) == 1 and not self.labels:      # one symbol without address, one callee left
                self.labels[unknown[0]] = "%x" % only[0]
                self.symbol_at[only[0]] = self.symbol_at[unknown[0]]
                self.stubs[only[0]] = -1
                continue
            if not single or len(done) > 200:
                return done - {self.addr, self.own.entry}
            sides[0] |= single & calls[0]
            sides[1] |= single & calls[1]

    def partly_inlined(self, t):
        """Does one side call t from more places than the other? Then it may have some of the calls inline."""
        counts = [0, 0]
        for a, flow in self.flows.items():
            if a == self.addr or a >= OWN:
                counts[a >= OWN] += list(flow.calls.values()).count(t)
        return counts[0] != counts[1]

    def label(self, t):
        if t in self.labels:
            return self.labels[t]
        return self.module.imports.get(t) or self.own.unresolved.get(t) or "%x" % t

    def callee_signature(self, t):
        if t in self.module.imports:
            return import_signature(self.module.imports[t], self.types)
        sym = self.symbol_at.get(t)
        return sym and (demangle(sym, self.types) if sym[0] == "?" else c_signature(sym))

    def pop_of(self, target):
        """Bytes of arguments a call target removes, None if that has to be found out (see Flow)."""
        if isinstance(target, tuple):
            target = self.module.iat.get(target[1]) if target[0] == "slot" else None
        if target is None:
            return None
        if self.module.text[0] <= target < self.module.text[1]:
            return self.module.pop(target)
        sig = self.callee_signature(target) if target >= UNRESOLVED else None
        if sig:
            return 0 if sig.convention == "A" or sig.variadic else 4 * sum(p.n for p in sig.params)
        if OWN <= target < self.own.end:
            for ins in md.disasm(self.own.read(target, 1 << 16), target):
                if ins.mnemonic == "ret":
                    return ins.operands[0].imm if ins.operands else 0
        return 0

    def slots_at(self, off):
        """The virtual methods the source declares at a vtable offset: (name, parameters, return type)."""
        return [v[off // 4] for v in self.types.virtuals.values() if 0 <= off < 4 * len(v) and not off & 3]

    def guesses(self, off):
        if off in self.vcalls:
            return [self.vcalls[off]]
        return list(dict.fromkeys(sum(p.n for p in self.params(text)) for _, text, _ in self.slots_at(off)))

    def params(self, text):
        return [] if text.strip() in ("", "void") else [self.types.param(p) for p in split_commas(text)]

    def virtual_signature(self, off, count, is_float):
        for _, text, _ in self.slots_at(off) if off is not None else ():
            params = self.params(text)
            if sum(p.n for p in params) == count:
                return Sig("E", "f" if is_float else "i", M32, params, False)
        return Sig("E", "f" if is_float else "i", M32, [VALUE] * count, False)

    def handler(self, t):
        """What a call of t does: None to execute it, or a function of (machine, target, site)."""
        if t not in self.handlers:
            self.handlers[t] = self.make_handler(t)
        return self.handlers[t]

    def make_handler(self, t):
        code = self.module.text[0] <= t < self.module.text[1]
        if self.addr < t < self.end:            # call of the next instruction, to get its address
            return None
        sym = self.symbol_at.get(t)
        if sym in RUNTIME:
            return RUNTIME[sym]
        if OWN <= t < self.own.end or code and (sym in PURE or t in self.execute and t not in self.stubs):
            return None
        if not code and t not in self.module.imports and t not in self.own.unresolved:
            return Side.indirect
        sig = self.callee_signature(t)
        if sig is None and not code:
            return missing_signature
        if sig and sig.variadic:
            return variadic(sig)
        pop = self.module.pop(t) if code else 0 if sig.convention == "A" else 4 * sum(p.n for p in sig.params)
        sig = sig or Sig("E" if pop else "A", "i", M32, [VALUE] * (pop // 4), False)
        count = max(sum(p.n for p in sig.params), pop // 4)
        if self.stubs.get(t, -1) >= 0:
            count = self.stubs[t]
        name, method = self.label(t), sig.convention == "E"
        if name in ("HeapAlloc", "GlobalAlloc", "VirtualAlloc"):
            method = False
        return lambda m, target, site: m.stub(target, name, sig, count, m.R[1] if method else None, pop)

    def initial(self, a, env):
        """Contents of the original image at a, None if made up: outside of it, or a zero in .data."""
        mod = self.module
        if not mod.base <= a < mod.image_end:
            return None
        if a in mod.iat:
            return mod.iat[a]
        lo, hi = mod.sections[".data"]
        raw = mod.pe.read(a - mod.base, 4)
        if lo <= a < hi and (not raw or len(raw) < 4 or raw == b"\0\0\0\0" or a in env.overrides):
            before = mod.pe.read(a - 4 - mod.base, 4) or b"\0\0\0\0"
            if a in env.overrides or not all(32 <= c < 127 for c in before[2:]):    # not the end of a string
                return None
        return int.from_bytes(raw or b"", "little")

    def only_output(self, target, i, p, sig):
        """Does the callee only write what argument i points to? A local may then hold anything before the call."""
        known = self.module.outputs
        if (target, i) not in known:
            known[target, i] = p.size == 1
            module, addr = self.module, target
            if target in module.imports and module.mod == "game":       # the callee is in the other DLL
                module = other_module("logs")
                addr = next(iter(module.exports.get(self.module.imports[target], ())), None)
            if addr in module.size:
                case = Callee(module, addr, sig)
                uses = set()
                for seed in range(1, 200):
                    uses.add(case.use_of_argument(seed, i, p.size))
                    if "read" in uses or "written" in uses and seed > 16:
                        break
                known[target, i] = "read" not in uses and "written" in uses
        return known[target, i]

    # ---- runs
    def run(self, seed, overrides, own, env=None, noise=None):
        env = env or Env(seed, overrides)
        m = Side(self, env, own, noise)
        args = []
        for p in self.signature.params:
            for _ in range(p.n):
                i = len(args)
                key = m.named("a%d" % (i + 1))
                if p.n == 1 and (p.size or p.text or p.out) and key not in overrides:
                    args.append(ARGS + i * REGION)
                    env.values[key] = args[-1]
                    m.reads.append(key)
                else:
                    if key not in overrides and p.n == 1 and mix(key, seed) % 4:
                        env.values[key] = mix(seed, key) % 5            # often an index or a flag
                    v = m.input(key)
                    if p.mask in (0xff, 0xffff):        # callers push a char or short extended
                        v &= p.mask
                        v -= (v & p.mask + 1 >> 1) * 2
                    args.append(v & M32)
        m.error = None
        try:
            m.run(args, THIS)
        except Stop as e:
            m.error = e.args
        except IndexError:
            m.error = ("x87 stack",)
        except (OverflowError, ValueError) as e:
            m.error = ("arithmetic: %s" % e,)
        wild = [page for page in {a >> 16 for a, _ in m.log} if not m.made_up(page << 16)]
        if wild and not (m.error and m.error[0] == "wild"):
            m.error = ("wild", wild[0] << 16)
        return m

    def pair(self, seed, overrides, salt=0, junk=JUNK[0], noise=None):
        env = Env(seed, overrides, salt, junk)
        return [self.run(seed, overrides, own, env, noise and random.Random(noise)) for own in (0, 1)]

    def same(self, a, p, b, q):
        """2 equal, 1 perhaps only rounded differently, 0 different. p was seen by machine a, q by b."""
        if p == q or p is None or q is None:
            return 2
        if isinstance(p, tuple) and isinstance(q, tuple) and p[0] == q[0] == "local":
            if isinstance(p[1], bytes) or isinstance(q[1], bytes):
                return 0
            return min([2] + [self.same(a, x, b, y) for x, y in zip(p[1], q[1])])
        if isinstance(p, tuple) and p[0] == "own":
            a, p, b, q = b, q, a, p
        if isinstance(q, tuple) and q[0] == "own" and isinstance(p, int):       # constants, strings, vtables, callbacks
            if not self.module.base <= p < self.module.image_end:
                return 0
            symbol = b.case.own.names.get(q[1], "")
            in_code = self.module.text[0] <= p < self.module.text[1]
            return 2 * (in_code or symbol.startswith("??_7") or self.image_text(p) == q[2])
        if isinstance(p, tuple) or isinstance(q, tuple):
            return 0
        x, y = i2f(p), i2f(q)
        if {p, q} & {0x7fc00000, 0xffc00000, 0x7f800000, 0xff800000} or x == y:     # not a number, infinite, -0
            return 2
        if x != x or y != y:
            return 0
        if abs(p - q) < 4 and p >> 16 not in a.env.slots:       # the last bits of a float, not a pointer
            return 2
        if abs(x) > 1e30 and abs(y) > 1e30:
            return 2
        return int(abs(x - y) <= 2e-3 * max(abs(x), abs(y)) + (1e-4 if min(abs(x), abs(y)) > 1e-30 or 0 in (p, q) else 0)
                   and max(abs(x), abs(y)) > 1e-30)

    def image_text(self, a):
        return (self.module.pe.read(a - self.module.base, 200) or b"").split(b"\0")[0]

    def show(self, v):
        """A value for the output, with the string it points to."""
        if isinstance(v, int) and self.module.sections[".rdata"][0] <= v < self.module.image_end:
            return "0x%x %r" % (v, self.image_text(v)[:40].decode("latin-1"))
        return show(v)

    def compare(self, a, b):
        """[(place, soft, text)] in the order of the run, at most one step of it: a call, the writes before it,
        or the end. soft: may be rounding."""
        out = []
        state, position = ({}, {}), [0, 0]
        env = a.env

        data = self.module.sections[".data"]
        own_statics = any(OWN <= addr < self.own.end for addr, _ in b.log)

        def writes(ends):
            changed = {}
            for k, m in enumerate((a, b)):
                for addr, v in m.log[position[k]:ends[k]]:
                    state[k][addr] = v
                    changed[addr] = None
                position[k] = ends[k]
            for addr in changed:
                if FS <= addr < FS + 0x1000 or OWN <= addr < self.own.end:
                    continue
                v = [s.get(addr) for s in state]
                if v[0] == v[1]:
                    continue
                if v[1] is None and own_statics and data[0] <= addr < data[1]:
                    continue                        # a static that ours keeps under its own name
                before = None
                if None in v:
                    before = self.initial(addr, env)
                    before = env.value(env.key(addr)) if before is None else before
                x, y = (m.seen(before if w is None else w) for m, w in zip((a, b), v))
                s = self.same(a, x, b, y)
                if s < 2:
                    place = env.name(env.key(addr))
                    out.append(("write " + place, s, "%s = %s, ours %s" % (
                        place, self.show(x) if v[0] is not None else "not written (%s)" % show(x),
                        self.show(y) if v[1] is not None else "not written (%s)" % show(y))))
        for i in range(max(len(a.calls), len(b.calls))):
            x, y = (m.calls[i] if i < len(m.calls) else None for m in (a, b))
            if x is None and a.error or y is None and b.error:
                return out                          # one side stopped before
            if x is None or y is None or x[0] != y[0]:
                ends = [len(m.log) if c is None else c[3] for m, c in ((a, x), (b, y))]
                writes(ends)
                out.append(("call %s/%s" % (x and x[0], y and y[0]), 0, "call %d: %s, ours %s" % (
                    i, call_text(x), call_text(y))))
                return out
            writes((x[3], y[3]))
            for k, (p, q) in enumerate(zip([x[1]] + x[2], [y[1]] + y[2])):
                s = self.same(a, p, b, q)
                if s < 2:
                    what = "argument %d" % k if k else "this"
                    out.append(("%s of %s" % (what, x[0]), s, "call %d %s, %s: %s, ours %s" % (
                            i, x[0], what, self.show(p), self.show(q))))
            if out:
                return out
        if a.error or b.error:
            return out
        writes((len(a.log), len(b.log)))
        ret, mask = self.signature.ret, self.signature.ret_mask
        if ret == "f" and a.S and b.S:
            x, y = f2i(a.S[-1]), f2i(b.S[-1])
        else:
            x, y = (m.seen(m.R[0], VALUE._replace(mask=mask)) for m in (a, b)) if ret == "i" else (0, 0)
        s = self.same(a, x, b, y)
        if s < 2:
            out.append(("result", s, "returns %s, ours %s" % (show(x), show(y))))
        if len(a.S) != len(b.S):
            out.append(("x87", 0, "leaves %d floats on the x87 stack, ours %d" % (len(a.S), len(b.S))))
        if a.saved and not b.saved:
            out.append(("registers", 0, "ours does not restore the registers"))
        if a.R[4] != b.R[4]:
            out.append(("esp", 0, "removes %d bytes of arguments, ours %d" % (a.R[4] - STACK - 4, b.R[4] - STACK - 4)))
        return out

    def difference(self, seed, overrides, a, b, salt=0):
        """The first difference of a pair of runs that noise does not explain, or None."""
        found = self.compare(a, b)
        if not found and not a.error and b.error:
            if b.error[0] in ("null", "div0", "wild") or b.error[0] == "steps" and a.steps < self.max_steps / 4:
                what = {"null": "reads or writes a null pointer", "wild": "accesses a random address", "div0": "divides by zero", "steps": "does not end"}
                found = [("stop", 0, "ours %s after call %d (%s), the original finishes" % (
                    what[b.error[0]], len(b.calls), b.calls[-1][0] if b.calls else "none"))]
        if not found or a.nan or b.nan or a.error and a.error[0] == "wild":
            return None
        places = {f[0] for f in found if (f[0], f[1]) not in self.rounding}
        if not places:
            return None
        noisy = set()
        variants = [(a, dict(noise=n)) for n in (1, 2, 3)] + [(b, dict(noise=n)) for n in (1, 2, 3)]
        if a.junk_used:
            variants.append((a, dict(junk=JUNK[1])))
        for k, (m, how) in enumerate(variants):
            other = self.pair(seed, overrides, salt, **how)[m.own]
            if other.error != m.error:
                return None
            changes = self.compare(m, other)
            if any(not soft for _, soft, _ in changes):
                return None
            noisy |= {c[0] for c in changes}
        for f in found:
            if f[0] in noisy:
                if f[1]:
                    self.rounding.add((f[0], 1))
            elif f[0] in places:
                return f
        return None

    # ---- search
    def search(self, seconds, first=()):
        """Run until a difference is confirmed or nothing new turns up. Returns (verdict, text).
        first: inputs (seed, overrides) to begin with."""
        rnd = random.Random(1)
        size = 1 + len(self.flow(self.addr).edges) / 300
        seconds *= size
        fixed = {parse_key(k): number_value(v) for k, v in (x.rsplit("=", 1) for x in self.options.set)}
        self.rounding = set()
        self.total = self.flow(self.addr).edges
        own_total = self.flow(self.own.entry).edges
        covered, reached, corpus = set(), set(), []
        self.compared, stops, unsure = 0, {}, {}
        pending, aimed = list(first), {}         # inputs to try next; float compare -> how often boundary() was used on it
        start, runs, last_new = time.time(), 0, 0
        while True:
            left = seconds - (time.time() - start)
            quiet = runs - last_new
            if left < 0 or quiet > 2500 * size or quiet > 1000 and covered >= self.total or self.options.seed and runs:
                break
            runs += 1
            if self.options.seed:
                seed, overrides = self.options.seed, dict(fixed)
            elif pending:
                seed, overrides = pending.pop()
            elif corpus and rnd.random() < 0.85:
                entry = rnd.choice(corpus[-30:] if rnd.random() < 0.5 else corpus)
                seed, overrides = entry[0], mutate(entry, rnd, covered, reached)
                overrides.update(fixed)
            else:
                seed, overrides = rnd.getrandbits(30) + 1, dict(fixed)
            env = Env(seed, overrides)
            a = self.repaired(seed, overrides, rnd)
            env = a.env
            b = self.run(seed, overrides, 1, env)
            if a.error:
                reason = str(a.error[0])
                stops[reason] = stops.get(reason, 0) + 1
            elif b.error:
                reason = "ours: %s" % b.error[0]
                stops[reason] = stops.get(reason, 0) + 1
            else:
                self.compared += 1
            new = a.cov - covered or b.cov - reached if not a.error else a.cov - self.touched
            self.touched |= a.cov
            if not a.error and not b.error:
                covered |= a.cov
                reached |= b.cov
            if new:
                last_new = runs
                corpus.append((seed, overrides, a, b))
                for m in corpus[-41:-40]:           # keep the memory of old runs small
                    m[2].mem, m[3].mem, m[2].log, m[3].log = {}, {}, [], []
            for at, branch in enumerate(a.br):
                if branch[3] and not a.error and aimed.get(branch[0], 0) < 6 and rnd.random() < 0.3 \
                        and all(abs(f) < 1e6 for f in branch[3]):
                    aimed[branch[0]] = aimed.get(branch[0], 0) + 1
                    pending += [(seed, {**o, **fixed}) for o in self.boundary(seed, overrides, a, at, rnd)]
            found = self.difference(seed, overrides, a, b)
            if found:
                unsure[found[0]] = unsure.get(found[0], 0) + 1
                if self.options.seed or self.confirmed(seed, overrides, found[0], a, b):
                    trace = "\n    calls: %s\n    ours:  %s" % tuple(
                        " ".join(c[0] for c in m.calls) for m in (a, b)) if self.options.verbose else ""
                    self.failing = [(seed, overrides)]
                    counts = [Counter(c[0] for c in m.calls) for m in (a, b)]
                    self.unpaired = {n for n in counts[0] | counts[1] if counts[0][n] != counts[1][n]}
                    self.at_fault = set(found[0][5:].split("/")) if found[0].startswith("call ") else set()
                    self.unpaired |= self.at_fault
                    return "DIFF", "%s | seed %d%s%s" % (found[2], seed, self.show_input(a, b, overrides), trace)
        edges, own_edges = len(covered & self.total), len(reached & own_total)
        text = "branches %d/%d, ours %d/%d, %d of %d runs finished" % (
            edges, len(self.total), own_edges, len(own_total), self.compared, runs)
        if stops:
            text += ", stops: " + ", ".join("%s %d" % s for s in sorted(stops.items(), key=lambda s: -s[1])[:3])
        if unsure:
            text += ", not confirmed: " + ", ".join(sorted(unsure, key=lambda s: -unsure[s])[:2])
        fine = self.compared >= MIN_RUNS and edges >= MIN_COVERAGE * len(self.total)
        if not self.compared and stops and any(s.startswith(("instruction", "callee", "exception")) for s in stops):
            return "ERROR", text
        return "OK" if fine else "WEAK", text

    touched = frozenset()

    def repaired(self, seed, overrides, rnd):
        """Run the original; where it stops at a null pointer or a huge loop, change that input and try again."""
        m = self.run(seed, overrides, 0)
        start = time.time()
        while time.time() - start < 0.7:
            if not m.error or m.error[0] not in ("null", "steps", "wild"):
                break
            if m.error[0] in ("null", "wild"):
                null = m.error[0] == "null"
                new = POINTER if null else rnd.randrange(4)
                recent = [k for k in dict.fromkeys(reversed(m.reads[-400:])) if (m.env.values[k] < 5) == null]
                used = m.address_registers(m.error[1])
                keys = ([k for k in recent if m.env.values[k] in used] or recent)[:6]
            else:
                bounds = {v for v in ((fl[1], fl[2]) for _, _, fl, floats, _ in m.br if not floats and fl[0] == "s")
                          if min(v) < 0x4000 and max(v) > 0x10000}
                bounds = {max(v) for v in bounds}
                keys = [k for k in dict.fromkeys(m.reads) if m.env.values[k] in bounds]
                if keys:
                    overrides.update((k, rnd.randrange(4)) for k in keys)
                    m = self.run(seed, overrides, 0)
                    continue
                passes = {}                                 # else change a branch of the loop in one of its passes
                for branch in m.br:
                    passes.setdefault(branch[0], []).append(branch)
                loop = [p for p in passes.values() if len(p) > 20]
                new = dict(overrides)
                if not loop or not aim(rnd.choice(rnd.choice(loop)[:6]), m, new, rnd):
                    break
                n = self.run(seed, new, 0)
                if n.steps < m.steps or not n.error or n.error[0] != "steps":
                    m = n
                    overrides.clear()
                    overrides.update(new)
                continue
            for k in keys:
                before = overrides.get(k)
                overrides[k] = new
                n = self.run(seed, overrides, 0)
                if not n.error or n.steps > m.steps:
                    break
                if before is None:
                    del overrides[k]
                else:
                    overrides[k] = before
            else:
                break
            m = n
        return m

    def confirmed(self, seed, overrides, place, a, b):
        """Does the same difference show with other addresses? Every second try keeps the numbers of this run and
        moves only what was used as a pointer: the difference may need exact numbers."""
        pointers = {at[0] for at in a.env.origin.values() if isinstance(at, tuple)}
        numbers = {k: a.env.values[k] for k in a.reads + b.reads if k not in pointers}
        numbers.update(overrides)
        hits = 0
        for salt in range(1, 9):
            use = numbers if salt & 1 else overrides
            found = self.difference(seed, use, *self.pair(seed, use, salt), salt)
            hits += bool(found and found[0] == place)
            if hits == 2:
                return True
        return False

    def boundary(self, seed, overrides, m, at, rnd):
        """Inputs that put the float compare m.br[at] just below and just above its limit, by the secant method.
        They tell apart sides that compare with slightly different numbers."""
        address, _, _, (x, y), count = m.br[at]
        nth = sum(b[0] == address for b in m.br[:at])

        def gap(k, v):
            """Difference of the operands if input k is v."""
            same = [b[3] for b in self.run(seed, {**overrides, k: f2i(v)}, m.own).br if b[0] == address and b[3]]
            return same[nth][0] - same[nth][1] if nth < len(same) else math.nan

        reads = list(dict.fromkeys(reversed(m.reads[max(0, count - 40):count])))
        limit = max(abs(y), 1e-3)
        for k in rnd.sample(reads, min(6, len(reads))):
            v, d = i2f(m.env.values[k]), x - y
            if not 1e-6 < abs(v) < 1e6:
                v, d = 1.0, gap(k, 1.0)
            w = v * 1.05
            for _ in range(10):
                e = gap(k, w)
                if e != e or e == d or abs(w) > 1e9:
                    break
                slope = (e - d) / (w - v)
                if abs(e) < 0.004 * limit:
                    return [{**overrides, k: f2i(w + (side * 0.01 * limit - e) / slope)} for side in (1, -1)]
                v, d, w = w, e, w - e / slope
        return []

    def show_input(self, a, b, overrides):
        """The overrides that were read, as --set accepts them."""
        used = [(a.env.name(k), overrides[k]) for k in dict.fromkeys(a.reads + b.reads) if k in overrides]
        if self.options.verbose:
            return " --set" + "".join(" '%s=%s'" % (n, v if v == POINTER else hex(v)) for n, v in used)
        return "".join(" %s=%s" % (n, v if v == POINTER else show(v)) for n, v in used[-6:]) + \
            (" (and %d more)" % (len(used) - 6) if len(used) > 6 else "")


class Callee(Case):
    """An original function on its own, to find out what it does with an argument."""

    def __init__(self, module, addr, signature):
        self.module, self.addr, self.end = module, addr, addr + module.size[addr]
        self.own = argparse.Namespace(end=OWN, entry=OWN, stop=OWN, unresolved={}, start=[], data=[])
        self.signature = signature
        self.types = Types(module.notes[addr][2] if addr in module.notes else "")
        self.max_steps, self.blocks = 5000, ({}, {})
        self.sites, self.float_result, self.flows = {}, set(), {}
        self.handlers, self.labels, self.stubs, self.vcalls, self.execute = {}, {}, {}, {}, ()
        self.symbol_at = {a: s for s in list(RUNTIME) + list(PURE) for a in module.known.get(s, ())}
        self.flow(addr)

    def only_output(self, target, i, p, sig):
        return False

    def use_of_argument(self, seed, i, size):
        """In one run with made-up inputs: is the object "read" before it is written (or passed on), "written", or None?"""
        m = self.run(seed, {}, 0)
        lo = ARGS + i * REGION
        if any(lo <= k < lo + 4 * size for k in m.reads) or any(lo in c[2] for c in m.calls):
            return "read"
        return "written" if any(lo <= addr < lo + 4 * size for addr, _ in m.log) else None


def other_module(mod, cache={}):
    if mod not in cache:
        cache[mod] = Module(mod)
    return cache[mod]


def missing_signature(m, target, site):
    raise Stop("callee %s has no known arguments" % m.case.label(target))


def number_value(s):
    if s == POINTER:
        return s
    return f2i(float(s)) if re.search(r"\d\.\d", s) else int(s, 0) & M32


def show(v):
    if isinstance(v, int):
        x = i2f(v)
        return "0x%x (%.6g)" % (v, x) if 1e-6 < abs(x) < 1e9 else "0x%x" % v if v > 9 else str(v)
    if v is None:
        return "?"
    if v[0] == "own":
        return repr(v[2])[1:] if v[2] else "our data"
    if isinstance(v[1], bytes):
        return "local " + repr(v[1])[1:]
    return "local {%s}" % ", ".join(map(show, v[1]))


def call_text(c):
    return "none" if c is None else "%s(%s)" % (c[0], ", ".join(show(x) for x in c[2][:6]))


def mutate(entry, rnd, covered, reached):
    """New overrides: near a compare of either side, or some inputs at random."""
    _, overrides, *sides = entry
    overrides = dict(overrides)
    m = sides[rnd.random() < 0.4]
    if not m.reads:
        return overrides
    values = m.env.values
    if m.br and rnd.random() < 0.7:
        done = reached if m.own else covered
        open_ = [b for b in m.br if (b[0], not b[1]) not in done]
        branch = rnd.choice(open_) if open_ and rnd.random() < 0.8 else rnd.choice(m.br)
        if aim(branch, m, overrides, rnd):
            return overrides
        reads = m.reads[max(0, branch[4] - 12):branch[4]] or m.reads
    else:
        reads = m.reads
    for _ in range(rnd.choice((1, 1, 2, 4))):
        k = rnd.choice(reads)
        r = rnd.random()
        overrides[k] = (rnd.randrange(6) if r < 0.3 else POINTER if r < 0.45 else rnd.choice((M32, 0x100, 8, 16, 0x7f, 0xff))
                        if r < 0.5 else f2i(rnd.uniform(-2, 2)) if r < 0.65 else f2i(rnd.uniform(-300, 300)) if r < 0.8
                        else f2i(rnd.choice((0.0, 1.0, -1.0, 1000.0, 1e-3, 1e6))) if r < 0.9 else values[k] ^ 0x80000000)
    return overrides


def aim(branch, m, overrides, rnd):
    """Set an input that is an operand of the compare to the other operand or next to it."""
    _, _, flags, floats, count = branch
    values, reads = m.env.values, list(dict.fromkeys(reversed(m.reads[max(0, count - 300):count])))
    if floats:
        x, y = floats
        if rnd.random() < 0.3:
            x, y = y, x
        if abs(y) > 1e30 or y != y:
            return False
        target = rnd.choice((y, y, y * 1.01, y * 0.99, y * 1.3, y * 0.7, -y, y + 1, y - 1, y * 0.5, y * 2))
        near = [k for k in reads if abs(i2f(values[k])) == abs(x)]
        if near:
            overrides[rnd.choice(near[:3])] = f2i(target)
            return True
        if not reads or x != x or abs(x) > 1e30:
            return False
        k = rnd.choice(reads[:10])          # x was computed: try a sum, a difference, a product
        v = i2f(values[k])
        overrides[k] = f2i(rnd.choice((v + target - x, v - target + x, v * target / x if x else target)))
        return True
    kind, a, b, _, shift = flags[:5]
    a, b, full = a >> shift, b >> shift, M32 >> shift
    if kind == "s":
        if rnd.random() < 0.3:
            a, b = b, a
        new = rnd.choice((b, b, b + 1, b - 1, rnd.randrange(b) if 0 < b < 0x10000 else 0)) & full
    elif kind == "l":
        new = rnd.choice((a | b, a & ~b, b, 0, 1)) if a != b else rnd.choice((0, 1, 1 << rnd.randrange(32 - shift)))
    elif kind == "i":
        new = rnd.choice((1, 1, 0, 2))
    else:
        return False
    found = []
    for k in reads:
        v = values[k]
        found += [(k, v & ~(full << lane) & M32 | new << lane) for lane in range(0, 32 if shift else 1, 32 - shift)
                  if v >> lane & full == a]
        if a != v and v & 0xffff == a and not shift:       # an extended word
            found.append((k, v & 0xffff0000 | new & 0xffff))
        if a != v and not shift and (a - v + 0x2000) & M32 < 0x4000:   # input + constant, as in the steps of a switch
            found.append((k, v + new - a & M32))
    if not found:
        return False
    k, v = rnd.choice(found[:4] if rnd.random() < 0.5 else found)
    overrides[k] = POINTER if v == a == 0 else v
    return True


# ---------------------------------------------------------------- driver
def test(module, addr, options):
    """(verdict, text) of one function. If the calls differ, tries again with that callee executed: one side may
    have only some of its calls inline."""
    start = time.time()
    try:
        case = Case(module, addr, options)
        verdict, text = case.search(options.seconds)
        first = verdict, text
        execute = set()
        while verdict == "DIFF" and len(execute) < 6 and not options.seed:
            more = {int(n, 16) for n in case.unpaired if re.fullmatch(r"[0-9a-f]{8}", n)}
            more = {t for t in more if module.size.get(t) and t not in case.stubs
                    and ("%x" % t in case.at_fault or case.partly_inlined(t))}
            if not more - execute:
                break
            execute |= more
            inputs = case.failing
            case = Case(module, addr, options, execute)
            verdict, text = case.search(options.seconds, inputs)
            if verdict in ("WEAK", "ERROR"):
                verdict, text = first
                break
            if verdict == "OK":
                text += ", executed: " + " ".join("%x" % a for a in sorted(execute))
    except (LookupError, KeyError) as e:
        verdict, text = "ERROR", "%s: %s" % (type(e).__name__, e)
    return verdict, text, time.time() - start


def work(addr):
    try:
        return (addr,) + test(work.module, addr, work.options)
    except Exception as e:              # a bug of this tool must not end the whole run
        at = traceback.extract_tb(e.__traceback__)[-1]
        return addr, "ERROR", "%s: %s in %s line %d" % (type(e).__name__, e, os.path.basename(at.filename), at.lineno), 0


def start_worker(mod, options):
    work.module, work.options = Module(mod), options


def report(module, addr, verdict, text, seconds):
    kind, name, path = module.notes[addr]
    return "0x%08x %-5s %-34s %s (%s, %.0f s)" % (addr, verdict, name, text, os.path.basename(path), seconds)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("module", choices=("game", "logs", "pd3d8"))
    ap.add_argument("addresses", nargs="*", metavar="0xADDR")
    ap.add_argument("--all", action="store_true", help="every function marked STUB")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--seconds", type=float, default=20)
    ap.add_argument("--out", help="also write the report to this file")
    ap.add_argument("--seed", type=int)
    ap.add_argument("--set", nargs="*", default=[], metavar="NAME=VALUE")
    ap.add_argument("--exec", nargs="*", default=[], metavar="0xADDR")
    ap.add_argument("--stub", nargs="*", default=[], metavar="0xADDR[:NARGS]")
    ap.add_argument("--vcall", nargs="*", default=[], metavar="OFFSET:NARGS")
    ap.add_argument("-v", "--verbose", action="store_true")
    options = ap.parse_args()
    module = Module(options.module)
    addrs = [int(a, 16) for a in options.addresses]
    if options.all:
        addrs = sorted((a for a, n in module.notes.items() if n[0] == "STUB"), key=lambda a: -module.size.get(a, 0))
    unknown = [a for a in addrs if a not in module.notes]
    if unknown or not addrs:
        sys.exit("no annotation for " + " ".join("0x%x" % a for a in unknown) if unknown else "nothing to test")
    start, results = time.time(), []
    if len(addrs) == 1 or options.jobs == 1:
        start_worker(options.module, options)
        stream = map(work, addrs)
    else:
        pool = multiprocessing.Pool(min(options.jobs, len(addrs)), start_worker, (options.module, options))
        stream = pool.imap_unordered(work, addrs)
    for result in stream:
        results.append(result)
        print(report(module, *result), flush=True)
    counts = {v: sum(r[1] == v for r in results) for v in ("DIFF", "ERROR", "WEAK", "OK")}
    summary = "%d functions: %s, %.0f s" % (len(results), ", ".join("%d %s" % (n, v) for v, n in counts.items()),
                                            time.time() - start)
    print(summary)
    if options.out:
        rank = list(counts)
        with open(options.out, "w", encoding="utf-8", newline="\n") as f:
            f.write(summary + "\n")
            for r in sorted(results, key=lambda r: (rank.index(r[1]), r[0])):
                f.write(report(module, *r) + "\n")
    return counts["DIFF"] > 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
