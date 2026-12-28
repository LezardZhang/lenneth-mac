#include <stdint.h>
#include <stdio.h>
#include <string.h>
int main(int c,char**v){uint32_t tab[256];for(unsigned i=0;i<256;i++){unsigned x=i;for(int j=0;j<8;j++)x=(x>>1)^((x&1)?0xd8018001:0);tab[i]=x;}
for(int k=1;k<c;k++){FILE*f=fopen(v[k],"rb");unsigned char b[2352];int n=0,bad=0,zero=0,sync=0;while(fread(b,2352,1,f)){int end=b[18]&32?2348:2072;unsigned x=0,exp;for(int j=16;j<end;j++)x=(x>>8)^tab[(x^b[j])&255];memcpy(&exp,b+end,4);if(exp!=x){if(!exp)zero++;else if(bad++<7)printf(" %d",n);}if(b[15]!=2||memcmp(b+16,b+20,4))sync++;n++;}printf(" %s %d sectors edc errors %d missing %d headers %d\n",v[k],n,bad,zero,sync);fclose(f);}}
