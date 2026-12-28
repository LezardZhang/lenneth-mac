import struct
m=open('QA/ram','rb').read()
for i in range(25):
 a=0x1dfe98+i*236
 print(i+1,hex(a),hex(struct.unpack_from('<I',m,a)[0]),*[int.from_bytes(m[a+j:a+j+s],'little') for j,s in ((4,1),(8,4),(176,4),(180,4),(212,2))])
