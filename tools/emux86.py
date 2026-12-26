"""x86 to Python translator and machine for tools/emutest.py: 32 bit integer code, string instructions, x87.

A basic block becomes one Python function f(m, R, S) that returns the next address; `m` is the Machine,
R the eight registers, S the x87 stack (doubles). Memory is a dict of aligned dwords; what has not been
written yet comes from Machine.miss(), which emutest.py supplies.
"""
import math
import re
import struct

import capstone
from capstone import x86

M32 = 0xffffffff
STACK = 0x70000000              # esp at entry
STACK_LO, STACK_HI = STACK - 0x100000, STACK + 0x1000
RETURN = 0xdead0000             # return address of the tested function
FS = 0x7c000000                 # base of the fs segment (exception list), never compared
MAX_BLOCK = 200

_f, _d, _i, _q = (struct.Struct("<" + c) for c in "fdIQ")
R32 = {n: i for i, n in enumerate("eax ecx edx ebx esp ebp esi edi".split())}
R16 = {n: i for i, n in enumerate("ax cx dx bx sp bp si di".split())}
R8 = {n: (i & 3, i & 4 and 8) for i, n in enumerate("al cl dl bl ah ch dh bh".split())}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


class Stop(Exception):
    """The run cannot go on; args[0] says why."""


def f2i(x):
    """Bits of x as a 32 bit float."""
    try:
        return _i.unpack(_f.pack(x))[0]
    except OverflowError:
        return 0x7f800000 if x > 0 else 0xff800000


def i2f(v):
    return _f.unpack(_i.pack(v))[0]


def sx(v, bits):
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


def fdiv(a, b):
    if b:
        return a / b
    if a != a or a == 0:
        return math.nan
    return math.copysign(math.inf, a) * math.copysign(1, b)


def is_stack(a):
    return STACK_LO <= a < STACK_HI


class Machine:
    """Registers, flags, x87 stack and memory of one run. Subclassed by emutest.py (miss, call)."""

    def __init__(self, entry, lo, hi, max_steps, noise=None):
        self.entry, self.lo, self.hi, self.max = entry, lo, hi, max_steps
        self.R, self.S = [0] * 8, []
        self.fl = ("l", 0, 0, 1, 0)     # kind, operands and result shifted to 32 bits, that shift
        self.sw, self.cw, self.df = 0, 0x27f, 0
        self.com_args, self.nan = (0.0, 0.0), False
        self.mem, self.log = {}, []
        self.steps = 0
        self.cov, self.br = set(), []   # edges of the tested function; (address, taken, flags, float operands, reads)
        self.reads = []                 # keys of the inputs in the order of their first use
        self.noise = noise              # random.Random: disturb every rounded float a little
        self.blocks = {}

    # ---- memory
    def rd(self, a):
        a &= M32
        if a & 3:
            b, k = a & ~3, (a & 3) * 8
            return ((self.rd(b) >> k) | (self.rd(b + 4) << (32 - k))) & M32
        v = self.mem.get(a)
        return self.miss(a) if v is None else v

    def wr(self, a, v):
        a &= M32
        if a & 3:
            for i in range(4):
                self.wb(a + i, v >> (8 * i))
            return
        if a < 0x10000:
            raise Stop("null", a)
        self.mem[a] = v
        if not STACK_LO <= a < STACK_HI:
            self.log.append((a, v))

    def rb(self, a):
        return self.rd(a & ~3) >> ((a & 3) * 8) & 255

    def wb(self, a, v):
        b, k = a & M32 & ~3, (a & 3) * 8
        self.wr(b, self.rd(b) & ~(255 << k) & M32 | ((v & 255) << k))

    def rw(self, a):
        return self.rb(a) | self.rb(a + 1) << 8

    def ww(self, a, v):
        self.wb(a, v)
        self.wb(a + 1, v >> 8)

    def rf(self, a):
        return i2f(self.rd(a))

    def rdq(self, a):
        return _d.unpack(_q.pack(self.rd(a) | self.rd(a + 4) << 32))[0]

    def wdq(self, a, x):
        v = _q.unpack(_d.pack(x))[0]
        self.wr(a, v & M32)
        self.wr(a + 4, v >> 32)

    # ---- x87
    def shake(self, x):
        """x with a rounding error, if x is not exactly a float anyway."""
        if self.noise and x == x and abs(x) < 1e30 and i2f(f2i(x)) != x:
            return x * (1 + self.noise.uniform(-4e-7, 4e-7))
        return x

    def compare_floats(self, a, b):
        a, b = self.shake(a), self.shake(b)
        self.com_args = (a, b)
        if a != a or b != b:
            self.nan = True
            self.sw = 0x45
        else:
            self.sw = 0 if a > b else 1 if a < b else 0x40

    def to_int(self, x, bits, truncate=False):
        """Bits of x as an integer; the indefinite value if it does not fit."""
        x = self.shake(x)
        rc = 3 if truncate else self.cw >> 10 & 3
        if x != x or abs(x) >= 1 << (bits - 1):
            return 1 << (bits - 1)
        return (round, math.floor, math.ceil, int)[rc](x) & ((1 << bits) - 1)

    # ---- flags
    def cond(self, c):
        k, a, b, r, sh = self.fl[:5]
        z, s = r == 0, r >> 31 & 1
        cf = of = 0
        if k == "s":
            cf, of = a < b, ((a ^ b) & (a ^ r)) >> 31 & 1
        elif k == "a":
            cf, of = r < a, (~(a ^ b) & (a ^ r)) >> 31 & 1
        elif k == "x":                  # carry and overflow computed by the instruction
            cf, of = a, b
        elif k == "f":                  # sahf
            cf, z, s = a & 1, bool(a & 0x40), a >> 7 & 1
        elif k == "i":                  # inc, dec: carry of the flags before
            of = ((a ^ r) & (r ^ (b and M32))) >> 31 & 1 if b else (~a & r) >> 31 & 1
            old, self.fl = self.fl, self.fl[5]
            cf = self.cond("b")
            self.fl = old
        if c in ("p", "np"):
            even = bool(a & 4) if k == "f" else bin(r >> sh & 255).count("1") % 2 == 0
            return even == (c == "p")
        return bool({"e": z, "ne": not z, "b": cf, "ae": not cf, "be": cf or z, "a": not (cf or z),
                     "l": s != of, "ge": s == of, "le": z or s != of, "g": not z and s == of,
                     "s": s, "ns": not s, "o": of, "no": not of}[c])

    # ---- running
    def run(self, args, this):
        R = self.R
        for i, a in enumerate([RETURN] + args):
            self.mem[STACK + 4 * i] = a
        R[:] = [0x3d000004, this, 0x3d000008, 0x11110001, STACK, 0x11110002, 0x11110003, 0x11110004]
        ip, blocks = self.entry, self.blocks
        while ip != RETURN:
            self.at = ip
            b = blocks.get(ip)
            if b is None:
                b = blocks[ip] = translate(self.code(ip), ip, self.lo, self.hi)
            self.steps += b[1]
            if self.steps > self.max:
                raise Stop("steps")
            ip = b[0](self, R, self.S)
        self.saved = R[3:4] + R[5:] == [0x11110001, 0x11110002, 0x11110003, 0x11110004]


# ---------------------------------------------------------------- translation
class Unsupported(Exception):
    pass


def ea(o, ins):
    m = o.mem
    p = [str(FS)] if m.segment == x86.X86_REG_FS else []
    if m.base:
        p.append("R[%d]" % R32[ins.reg_name(m.base)])
    if m.index:
        p.append("R[%d]*%d" % (R32[ins.reg_name(m.index)], m.scale))
    if m.disp or not p:
        p.append(str(m.disp))
    return "(%s)&%d" % ("+".join(p), M32)


def get(o, ins):
    if o.type == x86.X86_OP_IMM:
        return str(o.imm & ((1 << 8 * o.size) - 1))
    if o.type == x86.X86_OP_REG:
        r = ins.reg_name(o.reg)
        if r in R32:
            return "R[%d]" % R32[r]
        if r in R8:
            return "(R[%d]>>%d&255)" % R8[r]
        if r in R16:
            return "(R[%d]&65535)" % R16[r]
        raise Unsupported(r)
    if o.size not in (1, 2, 4):
        raise Unsupported("size")
    return "m.%s(%s)" % ({4: "rd", 1: "rb", 2: "rw"}[o.size], ea(o, ins))


def put(o, ins, v):
    if o.type == x86.X86_OP_REG:
        r = ins.reg_name(o.reg)
        if r in R32:
            return "R[%d]=%s" % (R32[r], v)
        if r in R8:
            i, k = R8[r]
            return "R[%d]=R[%d]&%d|((%s)&255)<<%d" % (i, i, M32 & ~(255 << k), v, k)
        if r in R16:
            return "R[%d]=R[%d]&0xffff0000|(%s)&65535" % (R16[r], R16[r], v)
        raise Unsupported(r)
    if o.size not in (1, 2, 4):
        raise Unsupported("size")
    return "m.%s(%s,%s)" % ({4: "wr", 1: "wb", 2: "ww"}[o.size], ea(o, ins), v)


ALU = {"add": ("a", "a+b"), "sub": ("s", "a-b"), "cmp": ("s", "a-b"), "and": ("l", "a&b"), "test": ("l", "a&b"),
       "or": ("l", "a|b"), "xor": ("l", "a^b")}
SIMPLE = {
    "cdq": "R[2]=4294967295 if R[0]>>31 else 0", "std": "m.df=1", "cld": "m.df=0",
    "cwde": "R[0]=sx(R[0]&65535,16)&4294967295", "cbw": "R[0]=R[0]&0xffff0000|sx(R[0]&255,8)&65535",
    "sahf": "m.fl=('f',R[0]>>8&255,0,1,0)", "leave": "R[4]=R[5];R[5]=m.rd(R[4]);R[4]+=4",
    "pushfd": "R[4]-=4;m.wr(R[4],0x202)", "popfd": "R[4]+=4",
    "nop": "pass", "wait": "pass", "fwait": "pass", "emms": "pass", "fclex": "pass", "fnclex": "pass",
}
STRING = re.compile(r"(?:(rep|repe|repne) )?(mov|sto|cmp|sca|lod)s([bwd])$")


def integer(ins, m, o):
    """Python statements for one integer instruction; None if it is not one."""
    if m in SIMPLE:
        return [SIMPLE[m]]
    if m == "mov":
        return [put(o[0], ins, get(o[1], ins))]
    if m == "lea":
        return [put(o[0], ins, ea(o[1], ins))]
    if m == "push":
        v = str(o[0].imm & M32) if o[0].type == x86.X86_OP_IMM else get(o[0], ins)
        return ["v=%s;R[4]=(R[4]-4)&4294967295;m.wr(R[4],v)" % v]
    if m == "pop":
        return ["v=m.rd(R[4]);R[4]=(R[4]+4)&4294967295;" + put(o[0], ins, "v")]
    if m in ALU:
        kind, op = ALU[m]
        sh = 32 - 8 * o[0].size
        up = "<<%d&4294967295" % sh if sh else ""
        out = ["a=%s%s;b=%s%s;r=(%s)&4294967295;m.fl=(%r,a,b,r,%d)"
               % (get(o[0], ins), up, get(o[1], ins), up, op, kind, sh)]
        return out if m in ("cmp", "test") else out + [put(o[0], ins, "r>>%d" % sh)]
    if m in ("adc", "sbb"):
        sh, sign = 32 - 8 * o[0].size, "+" if m == "adc" else "-"
        return ["c=int(m.cond('b'));a=%s<<%d;b=%s<<%d;t=a%s(b+(c<<%d));r=t&4294967295" %
                (get(o[0], ins), sh, get(o[1], ins), sh, sign, sh),
                "u=sx(a,32)%s(sx(b,32)+(c<<%d));m.fl=('x',int(t!=r),int(u!=sx(r,32)),r,%d)" % (sign, sh, sh),
                put(o[0], ins, "r>>%d" % sh)]
    if m in ("inc", "dec"):
        sh = 32 - 8 * o[0].size
        return ["a=%s<<%d;r=(a%s%d)&4294967295;m.fl=('i',a,%d,r,%d,m.fl[5] if m.fl[0]=='i' else m.fl)" %
                (get(o[0], ins), sh, "+" if m == "inc" else "-", 1 << sh, m == "dec", sh),
                put(o[0], ins, "r>>%d" % sh)]
    if m == "neg":
        sh = 32 - 8 * o[0].size
        return ["b=%s<<%d;r=-b&4294967295;m.fl=('s',0,b,r,%d)" % (get(o[0], ins), sh, sh),
                put(o[0], ins, "r>>%d" % sh)]
    if m == "not":
        return [put(o[0], ins, "~%s&%d" % (get(o[0], ins), (1 << 8 * o[0].size) - 1))]
    if m in ("shl", "sal", "shr", "sar", "rol", "ror"):
        b = o[0].size * 8
        full = (1 << b) - 1
        c = get(o[1], ins) if len(o) > 1 else "1"
        calc = {"shr": "r=a>>c;f=a>>(c-1)&1", "sar": "r=(sx(a,%d)>>c)&%d;f=sx(a,%d)>>(c-1)&1" % (b, full, b),
                "rol": "c%%=%d;r=(a<<c|a>>(%d-c))&%d;f=r&1" % (b, b, full),
                "ror": "c%%=%d;r=(a>>c|a<<(%d-c))&%d;f=r>>%d" % (b, b, full, b - 1)
                }.get(m, "r=(a<<c)&%d;f=(a<<c)>>%d&1" % (full, b))
        return ["a=%s;c=(%s)&31" % (get(o[0], ins), c),
                "if c: %s;m.fl=('x',f,0,(r<<%d)&4294967295,%d);%s" % (calc, 32 - b, 32 - b, put(o[0], ins, "r"))]
    if m in ("shld", "shrd"):
        x, y, c = (get(q, ins) for q in o)
        calc = "(a<<c|b>>(32-c))&4294967295" if m == "shld" else "(a>>c|b<<(32-c))&4294967295"
        return ["a=%s;b=%s;c=(%s)&31;r=%s if c else a;m.fl=('l',a,b,r,0)" % (x, y, c, calc), put(o[0], ins, "r")]
    if m == "imul" and len(o) > 1:
        x, y = o[-2:]
        return [put(o[0], ins, "(sx(%s,%d)*sx(%s,%d))&%d" % (get(x, ins), 8 * o[0].size, get(y, ins), 8 * o[0].size,
                                                          (1 << 8 * o[0].size) - 1))]
    if m in ("mul", "imul") and o[0].size == 4:
        return [("p=R[0]*%s" if m == "mul" else "p=sx(R[0],32)*sx(%s,32)") % get(o[0], ins),
                "R[0]=p&4294967295;R[2]=p>>32&4294967295"]
    if m in ("mul", "imul") and o[0].size == 1:
        p = "(R[0]&255)*%s" if m == "mul" else "sx(R[0]&255,8)*sx(%s,8)"
        return ["R[0]=R[0]&0xffff0000|(%s)&65535" % (p % get(o[0], ins))]
    if m in ("div", "idiv") and o[0].size == 4:
        if m == "div":
            return ["a=R[0]|R[2]<<32;b=%s" % get(o[0], ins), "if not b or a//b>>32: raise Stop('div0')",
                    "R[0]=a//b;R[2]=a%b"]
        return ["a=sx(R[0]|R[2]<<32,64);b=sx(%s,32)" % get(o[0], ins), "if not b: raise Stop('div0')",
                "q=abs(a)//abs(b)*(1 if (a<0)==(b<0) else -1);R[0]=q&4294967295;R[2]=(a-q*b)&4294967295"]
    if m == "movzx":
        return [put(o[0], ins, get(o[1], ins))]
    if m == "movsx":
        return [put(o[0], ins, "sx(%s,%d)&4294967295" % (get(o[1], ins), 8 * o[1].size))]
    if m == "xchg":
        return ["a=%s;b=%s" % (get(o[0], ins), get(o[1], ins)), put(o[0], ins, "b"), put(o[1], ins, "a")]
    if m == "bswap":
        return [put(o[0], ins, "int.from_bytes(%s.to_bytes(4,'little'),'big')" % get(o[0], ins))]
    if m == "bt" and o[0].type == x86.X86_OP_REG:
        return ["m.fl=('x',%s>>(%s&31)&1,0,1,0)" % (get(o[0], ins), get(o[1], ins))]
    if m.startswith("set"):
        return [put(o[0], ins, "int(m.cond(%r))" % m[3:])]
    q = STRING.match(m)
    if q and not any(ins.reg_name(p.reg).startswith("xmm") for p in o if p.type == x86.X86_OP_REG):
        return string(*q.groups())
    return None


def string(rep, op, size):
    n = {"b": 1, "w": 2, "d": 4}[size]
    rd, wr = {1: ("rb", "wb"), 2: ("rw", "ww"), 4: ("rd", "wr")}[n]
    full = (1 << 8 * n) - 1
    step = "%s=(%s+(-%d if m.df else %d))&4294967295"
    si, di = step % ("R[6]", "R[6]", n, n), step % ("R[7]", "R[7]", n, n)
    if op in ("mov", "sto", "lod"):
        body = {"mov": "m.%s(R[7],m.%s(R[6]));%s;%s" % (wr, rd, si, di), "sto": "m.%s(R[7],R[0]&%d);%s" % (wr, full, di),
                "lod": "R[0]=R[0]&%d|m.%s(R[6]);%s" % (M32 & ~full, rd, si)}[op]
        if not rep:
            return [body]
        return ["m.steps+=R[1]", "if m.steps>m.max: raise Stop('steps')", "for _ in range(R[1]): " + body, "R[1]=0"]
    sh = 32 - 8 * n
    left = "R[0]&%d" % full if op == "sca" else "m.%s(R[6])" % rd
    body = "a=(%s)<<%d;b=m.%s(R[7])<<%d;%s%s;m.fl=('s',a,b,(a-b)&4294967295,%d)" % (
        left, sh, rd, sh, di, ";" + si if op == "cmp" else "", sh)
    if not rep:
        return [body]
    return ["while R[1]:", " R[1]-=1;m.steps+=1;" + body, " if m.steps>m.max: raise Stop('steps')",
            " if (a==b)==%s: break" % (rep == "repne")]


def sti(ins, o):
    return -1 - int(re.sub(r"\D", "", ins.reg_name(o.reg)) or 0)


def fmem(o, ins, as_int=False):
    a = ea(o, ins)
    if as_int:
        return {4: "float(sx(m.rd(%s),32))", 2: "float(sx(m.rw(%s),16))",
                8: "float(sx(m.rd(%s)|m.rd((%s)+4)<<32,64))"}[o.size] % ((a, a) if o.size == 8 else a)
    if o.size not in (4, 8):
        raise Unsupported("80 bit float")
    return ("m.rf(%s)" if o.size == 4 else "m.rdq(%s)") % a


FPU = {
    "fld1": "S.append(1.0)", "fldz": "S.append(0.0)", "fldpi": "S.append(math.pi)", "fldln2": "S.append(math.log(2))",
    "fldl2e": "S.append(1/math.log(2))", "fldlg2": "S.append(math.log10(2))", "fabs": "S[-1]=abs(S[-1])",
    "fchs": "S[-1]=-S[-1]", "fsqrt": "S[-1]=math.sqrt(S[-1]) if S[-1]>=0 else math.nan",
    "fsin": "S[-1]=math.sin(S[-1]) if abs(S[-1])<1e18 else math.nan;m.sw=0",
    "fcos": "S[-1]=math.cos(S[-1]) if abs(S[-1])<1e18 else math.nan;m.sw=0",
    "fptan": "S[-1]=math.tan(S[-1]) if abs(S[-1])<1e18 else math.nan;S.append(1.0)",
    "fpatan": "x=S.pop();S[-1]=math.atan2(S[-1],x)", "frndint": "S[-1]=float(sx(m.to_int(S[-1],64),64))",
    "ftst": "m.compare_floats(S[-1],0.0)", "fxch": "S[-1],S[-2]=S[-2],S[-1]",
    "fcompp": "m.compare_floats(S[-1],S[-2]);S.pop();S.pop()",
    "fyl2x": "x=S.pop();S[-1]=S[-1]*math.log2(x) if x>0 else math.nan",
}
FPU["fucompp"] = FPU["fcompp"]
ARITH = re.compile(r"f(i?)(add|subr|sub|mul|divr|div)(p?)$")


def x87(ins, m, o):
    mem = bool(o) and o[0].type == x86.X86_OP_MEM
    if m in ("fnstsw", "fstsw"):
        return ["R[0]=R[0]&0xffff0000|m.sw<<8"]
    if m in ("fnstcw", "fstcw"):
        return ["m.ww(%s,m.cw)" % ea(o[0], ins)]
    if m == "fldcw":
        return ["m.cw=m.rw(%s)" % ea(o[0], ins)]
    if m == "fxch" and o:
        return ["S[-1],S[%d]=S[%d],S[-1]" % (sti(ins, o[-1]), sti(ins, o[-1]))]
    if m in FPU:
        return [FPU[m]]
    if m == "fld":
        return ["S.append(%s)" % (fmem(o[0], ins) if mem else "S[%d]" % sti(ins, o[0]))]
    if m == "fild":
        return ["S.append(%s)" % fmem(o[0], ins, True)]
    pop = ["S.pop()"] if m[-1] == "p" else []
    if m in ("fst", "fstp"):
        if not mem:
            return ["S[%d]=S[-1]" % sti(ins, o[0])] + pop
        if o[0].size == 4:
            return ["m.wr(%s,f2i(m.shake(S[-1])))" % ea(o[0], ins)] + pop
        if o[0].size == 8:
            return ["m.wdq(%s,S[-1])" % ea(o[0], ins)] + pop
        raise Unsupported("80 bit float")
    if m in ("fist", "fistp"):
        if o[0].size == 8:
            return ["v=m.to_int(S[-1],64);a=%s;m.wr(a,v&4294967295);m.wr(a+4,v>>32)" % ea(o[0], ins)] + pop
        return ["m.%s(%s,m.to_int(S[-1],%d))" % ("wr" if o[0].size == 4 else "ww", ea(o[0], ins), 8 * o[0].size)] + pop
    if m in ("fcom", "fcomp", "fucom", "fucomp", "ficom", "ficomp"):
        other = fmem(o[0], ins, m[1] == "i") if mem else "S[%d]" % (sti(ins, o[-1]) if o else -2)
        return ["m.compare_floats(S[-1],%s)" % other] + pop
    q = ARITH.match(m)
    if not q:
        raise Unsupported(m)
    op = q[2]

    def expr(a, b):
        if op[-1] == "r":
            a, b = b, a
        return "fdiv(%s,%s)" % (a, b) if op[:3] == "div" else a + {"add": "+", "sub": "-", "mul": "*"}[op[:3]] + b
    if mem:
        return ["S[-1]=" + expr("S[-1]", fmem(o[0], ins, bool(q[1])))]
    if q[3]:
        k = sti(ins, o[0]) if o else -2
        return ["S[%d]=%s;S.pop()" % (k, expr("S[%d]" % k, "S[-1]"))]
    dst, src = (-1, sti(ins, o[0])) if len(o) == 1 else (sti(ins, o[0]), sti(ins, o[1]))
    if len(o) == 1 and ins.bytes[0] == 0xdc:
        dst, src = src, -1
    return ["S[%d]=%s" % (dst, expr("S[%d]" % dst, "S[%d]" % src))]


ENV = {"sx": sx, "Stop": Stop, "math": math, "f2i": f2i, "fdiv": fdiv}


def translate(code, ip, lo, hi):
    """(function, instruction count) for the block at ip; code from [lo, hi) records its branches."""
    if not code:
        raise Stop("jump to %x" % ip)
    top = lo <= ip < hi
    out, n, floats, done = [], 0, False, False
    for ins in md.disasm(code, ip):
        n += 1
        m, o, after = ins.mnemonic, ins.operands, ins.address + ins.size
        try:
            if m == "ret":
                out.append("v=m.rd(R[4]);R[4]=(R[4]+%d)&4294967295;return v" % (4 + (o[0].imm if o else 0)))
                done = True
            elif m == "call":
                out.append("return m.call(%s,%d,%d)" % (get(o[0], ins), after, ins.address))
                done = True
            elif m == "jmp":
                t = o[0].imm & M32 if o[0].type == x86.X86_OP_IMM else None
                if t is not None and (lo <= t < hi) == top and (top or abs(t - ip) < 0x1000):
                    out.append("return %d" % t)
                elif t is None and o[0].type == x86.X86_OP_MEM and o[0].mem.index:   # switch
                    out.append("v=%s" % get(o[0], ins))
                    if top:
                        out.append("m.cov.add((%d,v))" % ins.address)
                    out.append("return v")
                else:                           # tail call
                    out.append("t=%s;v=m.rd(R[4]);R[4]=(R[4]+4)&4294967295;return m.call(t,v,%d)"
                               % (t if t is not None else get(o[0], ins), ins.address))
                done = True
            elif m == "loop":
                out.append("R[1]=(R[1]-1)&4294967295;c=R[1]!=0;m.cov.add((%d,c));return %d if c else %d" % (ins.address, o[0].imm & M32, after))
                done = True
            elif m[0] == "j":
                c = "R[1]==0" if m == "jecxz" else "m.cond(%r)" % m[1:]
                if top:
                    out.append("c=%s;m.cov.add((%d,c));m.br.append((%d,c,m.fl,%s,len(m.reads)))"
                               % (c, ins.address, ins.address, "m.com_args" if floats else None))
                    c = "c"
                out.append("return %d if %s else %d" % (o[0].imm & M32, c, after))
                done = True
            else:
                if m in ("fnstsw", "fstsw"):
                    floats = True
                elif m in ("cmp", "test") and "ah" not in ins.op_str and "ax" not in ins.op_str:
                    floats = False
                out += integer(ins, m, o) or x87(ins, m, o)
        except (Unsupported, KeyError):
            out.append("raise Stop('instruction %s')" % m)
            done = True
        if done:
            break
        if n >= MAX_BLOCK:
            out.append("return %d" % after)
            done = True
            break
    if not done:
        out.append("raise Stop('end of code')")
    env = dict(ENV)
    exec("def f(m,R,S):\n " + "\n ".join(out), env)
    return env["f"], n
