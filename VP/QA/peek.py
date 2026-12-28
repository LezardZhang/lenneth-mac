from capstone import *
import sys
b=open(sys.argv[1],'rb').read()
md=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32+CS_MODE_LITTLE_ENDIAN);md.skipdata=True
for t in sys.argv[2:]:
 a,n=map(lambda x:int(x,16),t.split(':'))
 for x in md.disasm(b[a:a+n],0x80000000+a):print('%06x'%(x.address-0x80000000),x.mnemonic,x.op_str)
