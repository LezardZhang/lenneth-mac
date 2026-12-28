import mmap
d=[mmap.mmap(open('Discs/JP%d.bin'%n,'rb').fileno(),0,access=1) for n in []]
for n in (1,2):
 f=open('Discs/JP%d.bin'%n,'rb');d.append(mmap.mmap(f.fileno(),0,access=1))
for m,alt,a in [(d[0],d[1],184679),(d[1],d[0],216890)]:
 off=a*2352
 buf=m[off:off+119*2352]
 sync=b'\0'+b'\xff'*10+b'\0'
 print('sync count',buf.count(sync),buf.find(sync),buf.rfind(sync))
 for j in [-2,119,120]:
  pos=off+2352*j+24
  print(j,alt.find(m[pos:pos+2048])//2352)
 print('after',m[off+119*2352-60:off+119*2352].hex())
import hashlib
def bcd(n):return 16*(n//10)+n%10
for m,alt,a,b,ref,n in [(d[0],d[1],184679,175832,'3f81ccb4fe47b37a4105df448b6e5a79',1),(d[1],d[0],216890,225737,'af311d15269af3d9c3d19bda7ca63e25',2)]:
 raw=bytearray(m)
 diffs=[]
 for i in range(-8,128):
  addr=a+i+150
  t=(a+i)*2352;src=(b+i)*2352
  sec=alt[src:src+12]+bytes([bcd(addr//4500),bcd(addr//75%60),bcd(addr%75)])+alt[src+15:src+2352]
  if raw[t:t+2352]!=sec:diffs.append(i)
  raw[t:t+2352]=sec
 h=hashlib.md5(raw).hexdigest()
 print(n,min(diffs),max(diffs),len(diffs),h,ref==h)
 if h==ref:open('Discs/Restored%d.bin'%n,'wb').write(raw)
