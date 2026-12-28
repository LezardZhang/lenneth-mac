from unicorn import *
from unicorn.mips_const import *
import struct,sys
def test(file,actor=1,inc=2000):
 b=open(file,'rb').read()
 u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32+UC_MODE_LITTLE_ENDIAN)
 u.mem_map(0,2097152)
 u.mem_write(0,b)
 for reg,value in [(UC_MIPS_REG_SP,0x801ff000),(UC_MIPS_REG_RA,0x80008000),(UC_MIPS_REG_A0,actor),(UC_MIPS_REG_A1,inc),(UC_MIPS_REG_A2,0x801dfe9c),(UC_MIPS_REG_A3,0)]:
  u.reg_write(reg,value)
 def stats():return struct.unpack('<IIhhhh',u.mem_read(0x1dfe9c+(actor-1)*236,16))
 before=stats()
 try:u.emu_start(0x8004512c if 'menu' in file or 'mmax' in file else 0x80099800,0x80008000,count=30000)
 except UcError as e:print(hex(u.reg_read(UC_MIPS_REG_PC)),e);raise
 assert u.reg_read(UC_MIPS_REG_PC)==0x80008000
 return tuple(a-b for a,b in zip(stats(),before))
if __name__=='__main__':
 for file in sys.argv[1:]:print(file,test(file))
