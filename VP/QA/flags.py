import struct,sys
b=open(sys.argv[1],'rb').read()
for a in range(0,len(b),4):
 x=int.from_bytes(b[a:a+4],'little')
 if x&65535==0xafff and (x>>26) in [32,36,40]:print(hex(a),hex(x))
print(hex(b[0x2afff]))
