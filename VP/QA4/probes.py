# Generate sparse color checks for the four localized disc prompts.
from pathlib import Path
def frame(p):
 return Path('QA4/'+p+'.ppm').read_bytes().split(b'\n',3)[3]
def pixel(d,x,y):
 i=(y*512+x)*3
 return int.from_bytes(d[i:i+3],'big')
def spread(items,n):
 return [items[(2*i+1)*len(items)//(2*n)] for i in range(n)]
print('static const struct {uint16_t x,y; uint32_t rgb;} promptSamples[4][32]={')
for disc in range(4):
 d=frame('cross/test-'+str(3900+10000*disc))
 alt=frame('test-6187') if disc==0 else d
 other=frame('cross/test-'+str(3900+10000*(disc^1)))
 y0=376 if disc<2 else 330
 split=370 if disc<2 else 398
 probes=[]
 for x0,x1,n in [(250 if disc<2 else 275,split,20),(split,401 if disc<2 else 426,12)]:
  choices=[]
  for y in range(y0,y0+34,2):
   for x in range(x0,x1,2):
    c=pixel(d,x,y)
    if c!=pixel(alt,x,y) or c==pixel(other,x,y):continue
    if c in (0xf0f0f0,0xf0e8f0,0x6840d0,0x080808,0xe0d8f0,0xb0a8e8):choices.append((x,y,c))
  assert len(choices)>n
  probes+=spread(choices,n)
 print('{ //', ['CN2','CN1','JP2','JP1'][disc])
 for i in range(0,32,4):print(' '+''.join('{%d,%d,0x%06x},'%p for p in probes[i:i+4]))
 print('},')
print('};')
