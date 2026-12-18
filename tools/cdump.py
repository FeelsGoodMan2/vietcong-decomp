import sys,csv
sys.path.insert(0,'G:/vietcong-decomp/tools')
from pe import PE
import capstone
p=PE('G:/vietcong-decomp/orig/game.dll')
sz={int(r['address'],16):int(r['size']) for r in csv.DictReader(open('G:/vietcong-decomp/data/game/functions.csv'))}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in sys.argv[1:]:
    va=int(a,16); n=sz.get(va,64)
    print('==',hex(va),n)
    for i in md.disasm(p.read(va-p.image_base,n),va):
        print(f'{i.address:x} {i.mnemonic} {i.op_str}')
