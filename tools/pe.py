"""Minimal PE32 parser used by the analysis scripts (no third-party deps)."""
import struct


class Section:
    def __init__(self, name, va, vsize, raw_off, raw_size, chars):
        self.name, self.va, self.vsize = name, va, vsize
        self.raw_off, self.raw_size, self.chars = raw_off, raw_size, chars

    @property
    def is_code(self):
        return bool(self.chars & 0x20)


class PE:
    def __init__(self, path):
        self.path = path
        self.data = d = open(path, "rb").read()
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        self.machine, nsec, self.timestamp = struct.unpack_from("<HHI", d, pe + 4)
        opt_size = struct.unpack_from("<H", d, pe + 20)[0]
        opt = pe + 24
        self.entry_rva = struct.unpack_from("<I", d, opt + 16)[0]
        self.image_base = struct.unpack_from("<I", d, opt + 28)[0]
        ndd = struct.unpack_from("<I", d, opt + 92)[0]
        self.dirs = [struct.unpack_from("<II", d, opt + 96 + 8 * i) for i in range(ndd)]
        so = opt + opt_size
        self.sections = []
        for i in range(nsec):
            o = so + 40 * i
            name = d[o:o + 8].rstrip(b"\0").decode(errors="replace")
            vsize, va, rsize, roff = struct.unpack_from("<IIII", d, o + 8)
            chars = struct.unpack_from("<I", d, o + 36)[0]
            self.sections.append(Section(name, va, vsize, roff, rsize, chars))

    # --- address helpers -------------------------------------------------
    def section_of(self, rva):
        for s in self.sections:
            if s.va <= rva < s.va + max(s.vsize, s.raw_size):
                return s
        return None

    def off(self, rva):
        s = self.section_of(rva)
        if s is None or rva - s.va >= s.raw_size:
            return None
        return rva - s.va + s.raw_off

    def read(self, rva, n):
        o = self.off(rva)
        return None if o is None else self.data[o:o + n]

    def u32(self, rva):
        return struct.unpack_from("<I", self.data, self.off(rva))[0]

    def cstr(self, rva):
        o = self.off(rva)
        return self.data[o:self.data.index(b"\0", o)].decode("latin-1")

    # --- directories -----------------------------------------------------
    def exports(self):
        """Return list of (rva, name)."""
        rva, size = self.dirs[0]
        if not rva:
            return []
        base, nfun, nnames, af, an, ao = struct.unpack_from("<IIIIII", self.data, self.off(rva) + 16)
        funcs = [self.u32(af + 4 * i) for i in range(nfun)]
        out = []
        for i in range(nnames):
            name = self.cstr(self.u32(an + 4 * i))
            ordi = struct.unpack_from("<H", self.data, self.off(ao + 2 * i))[0]
            out.append((funcs[ordi], name))
        return out

    def imports(self):
        """Return dict iat_rva -> 'dll!name'."""
        rva, size = self.dirs[1]
        res = {}
        if not rva:
            return res
        i = 0
        while True:
            ilt, _, _, name_rva, iat = struct.unpack_from("<IIIII", self.data, self.off(rva + 20 * i))
            if not name_rva:
                break
            dll = self.cstr(name_rva)
            src = ilt or iat
            j = 0
            while True:
                ent = self.u32(src + 4 * j)
                if not ent:
                    break
                fn = f"#{ent & 0xFFFF}" if ent & 0x80000000 else self.cstr(ent + 2)
                res[iat + 4 * j] = f"{dll}!{fn}"
                j += 1
            i += 1
        return res

    def relocs(self):
        """Return list of RVAs that hold absolute (HIGHLOW) pointers."""
        rva, size = self.dirs[5] if len(self.dirs) > 5 else (0, 0)
        out = []
        if not rva:
            return out
        pos, end = rva, rva + size
        while pos < end:
            page, bsize = struct.unpack_from("<II", self.data, self.off(pos))
            if bsize == 0:
                break
            for k in range((bsize - 8) // 2):
                e = struct.unpack_from("<H", self.data, self.off(pos + 8 + 2 * k))[0]
                if e >> 12 == 3:
                    out.append(page + (e & 0xFFF))
            pos += bsize
        return out
