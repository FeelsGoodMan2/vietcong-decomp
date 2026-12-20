"""Helpers for picking the next game.dll function to decompile.

  python tools/find.py todo  <min_addr> <min_size> <max_size>   unannotated code functions in a size range
  python tools/find.py scan  <regex> <min_size> <max_size>      unannotated functions whose disassembly matches
  python tools/find.py names <addr>...                         import name or string at an address

`scan` skips functions with SEH frames (fs:). Its regex runs over "mnemonic op_str;..." text,
e.g. "0x101e8030" finds callers of SCR_ExecScript through the import table.
"""
import csv
import glob
import re
import sys

sys.path.insert(0, 'tools')
from pe import PE

MODULE = 'game'
BASE = 0x10000000


def done_set():
    done = set()
    for f in glob.glob(f'src/{MODULE}/*'):
        text = open(f, errors='ignore').read()
        for m in re.finditer(r'(?:FUNCTION|STUB): GAME (0x[0-9a-fA-F]+)', text):
            done.add(int(m.group(1), 16))
    return done


def functions():
    for r in csv.DictReader(open(f'data/{MODULE}/functions.csv')):
        if r['kind'] == 'code':
            yield int(r['address'], 16), int(r['size'])


def todo(lo, mn, mx):
    done = done_set()
    out = ['%x:%d' % (a, s) for a, s in functions() if a >= lo and mn <= s <= mx and a not in done]
    print(len(out), ' '.join(out))


def scan(pat, mn, mx):
    import capstone
    p = PE(f'orig/{MODULE}.dll')
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    done = done_set()
    out = []
    for a, s in functions():
        if a in done or not (mn <= s <= mx):
            continue
        t = ';'.join(f'{i.mnemonic} {i.op_str}' for i in md.disasm(p.read(a - p.image_base, s), a))
        if re.search(pat, t) and 'fs:' not in t:
            out.append('%x:%d' % (a, s))
    print(len(out), ' '.join(out))


def names(addrs):
    p = PE(f'orig/{MODULE}.dll')
    imports = p.imports()
    for a in addrs:
        rva = int(a, 16) - BASE
        if rva in imports:
            print(hex(rva + BASE), imports[rva])
        else:
            b = p.read(rva, 80)
            print(hex(rva + BASE), b.split(b'\0')[0] if b else None)


if __name__ == '__main__':
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == 'todo':
        todo(int(args[0], 16), int(args[1]), int(args[2]))
    elif cmd == 'scan':
        scan(args[0], int(args[1]), int(args[2]))
    elif cmd == 'names':
        names(args)
    else:
        sys.exit(__doc__)
