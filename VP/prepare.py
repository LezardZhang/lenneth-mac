from pathlib import Path
import hashlib,struct,zipfile
out=Path('Discs');out.mkdir(exist_ok=True)
with zipfile.ZipFile('Source/VP.zip') as z:
 files=z.infolist()
 for i,md in enumerate(['3f81ccb4fe47b37a4105df448b6e5a79','af311d15269af3d9c3d19bda7ca63e25']):
  n=i+1;b=bytearray(z.read(files[i+2]));p=z.read(files[i])
  got=hashlib.md5(b).hexdigest()
  print(n,got,md==got,b[0x9320:0x9340],len(b),struct.unpack_from('<I',p,56),p[60:1084]==b[0x9320:0x9720],b.find(b'SLPM_863.'))
  if got!=md:
   a,src=[(184679,175832),(216890,225737)][i]
   def bcd(x):return x//10*16+x%10
   with z.open(files[3-i]) as alt:
    alt.seek((src-1)*2352)
    for j in range(-1,119):
     sec=bytearray(alt.read(2352));addr=a+j+150
     sec[12:15]=bytes([bcd(addr//4500),bcd(addr//75%60),bcd(addr%75)])
     b[(a+j)*2352:(a+j+1)*2352]=sec
  if hashlib.md5(b).hexdigest()!=md:raise ValueError('Disc checksum mismatch')
  print('verified JP',n,md)
  assert p[:5]==b'PPF20' and int.from_bytes(p[56:60],'little')==len(b) and p[60:1084]==b[0x9320:0x9720]
  def write(tag):
   name=f'{tag}{n}'
   (out/(name+'.bin')).write_bytes(b)
   (out/(name+'.cue')).write_text(f'FILE "{name}.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')
  write('JP')
  pos=1084
  while pos<len(p):
   off,size=struct.unpack_from('<IB',p,pos);pos+=5
   assert off+size<=len(b) and pos+size<=len(p)
   b[off:off+size]=p[pos:pos+size];pos+=size
  print('patched',n,hashlib.sha256(b).hexdigest())
  write('CN')
(out/'Game.m3u').write_text('CN1.cue\nCN2.cue\nJP1.cue\nJP2.cue\n')
