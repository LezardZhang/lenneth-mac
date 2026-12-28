#include "../Core.h"
#include "../AutoDisc.h"
#include <unistd.h>
#include <assert.h>
static void screenshot(int t) {
 char path[64];sprintf(path,"QA4/cross/test-%d.ppm",t); FILE*f=fopen(path,"wb");assert(f);
 fprintf(f,"P6\n%u %u\n255\n",width,height);
 for(int j=0;j<width*height;j++){putc(pixels[j]>>16,f);putc(pixels[j]>>8,f);putc(pixels[j],f);}fclose(f);
}
int main(int argc,char**argv){
 char root[4096];assert(realpath("QA4",root));unsigned disc=atoi(argv[1]);
 assert(boot(root,"/Applications/北欧女神·蕾娜斯.app/Contents/Resources/Discs/Game.m3u",disc));
 FILE*in=fopen("QA4/saved.mcr","rb");assert(in&&cardSize()==131072&&fread(card(),131072,1,in)==1);fclose(in);
 const unsigned char*ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 int switched=0;
 for(int t=1;t<=4650;t++){
 mask=queued=0;
 for(int k=2;k<argc;k++){int f,b,d=5;sscanf(argv[k],"%d:%d:%d",&f,&b,&d);if(t>=f&&t<f+d)mask|=1u<<b;}
 if(t>=3800&&t<3810)mask|=1u<<8;
 if(t>=4000&&t<4600)mask|=1u<<4;
 if(t>=4150&&t<4300)mask|=1u<<7;
 runPlayerFrame();
 int target=requestedDisc();
 if(target>=0){
  assert(!switched&&t>2000&&target==(disc^1));
  fprintf(stderr,"disc %u -> %d frame %d\n",disc,target,t);
  switched=t;assert(swapDisc(target));
 }
 if(switched&&t==switched+35)sleep(3);
 if(t==4650){
  assert(switched&&tray.get_image_index()==(disc^1));
  assert(ram[0x1e5c40]==(disc%2?4:5)&&width!=512);
  unsigned visible=0;
  for(unsigned y=0;y<height;y++)for(unsigned x=0;x<width/3;x++)
   if(pixels[y*width+x]&0xffffffu)visible++;
  fprintf(stderr,"disc %u terrain %u pixels\n",disc^1,visible);
  assert(visible>width*height/10);
  FILE*inCard=fopen("QA4/saved.mcr","rb");assert(inCard);unsigned char original[131072];
  assert(fread(original,sizeof original,1,inCard)==1&&!memcmp(card(),original,sizeof original));fclose(inCard);
 }
 if(t%150==0&&t>=1500){printf("%d %u %u %u\n",t,tray.get_image_index(),ram[0x1e5c40],ram[0x1e5c41]);screenshot(t+10000*disc);}
 }
}
