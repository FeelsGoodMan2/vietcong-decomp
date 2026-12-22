# usage: [VC_MODULE=logs] cdump.py ADDR...   disassembles functions of the original (default: game)
import sys,csv,os
M=os.environ.get('VC_MODULE','game')
sys.path.insert(0,'G:/vietcong-decomp/tools')
from pe import PE
from compare import MODULE_FILES
import capstone
p=PE('G:/vietcong-decomp/orig/'+MODULE_FILES[M])
sz={int(r['address'],16):int(r['size']) for r in csv.DictReader(open(f'G:/vietcong-decomp/data/{M}/functions.csv'))}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in sys.argv[1:]:
    va=int(a,16); n=sz.get(va,64)
    print('==',hex(va),n)
    for i in md.disasm(p.read(va-p.image_base,n),va):
        print(f'{i.address:x} {i.mnemonic} {i.op_str}')
