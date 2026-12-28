#include "../Core.h"
#include "../AutoDisc.h"
#include <unistd.h>
#include <assert.h>
static void screenshot(int t) {
 char path[64];sprintf(path,"QA4/test-%d.ppm",t); FILE*f=fopen(path,"wb");assert(f);
 fprintf(f,"P6\n%u %u\n255\n",width,height);
 for(int j=0;j<width*height;j++){putc(pixels[j]>>16,f);putc(pixels[j]>>8,f);putc(pixels[j],f);}fclose(f);
}
int main(int argc,char**argv){
 char root[4096];assert(realpath("QA4",root));unsigned disc=atoi(argv[1]);
 assert(boot(root,"/Applications/北欧女神·蕾娜斯.app/Contents/Resources/Discs/Game.m3u",disc));
 FILE*in=fopen(disc?"QA4/saved.mcr":"QA4/ch4.mcr","rb");assert(in&&cardSize()==131072&&fread(card(),131072,1,in)==1);fclose(in);
 const unsigned char*ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 int switched=0;
 for(int t=1;t<=(disc?3750:9900);t++){
 mask=queued=0;
 for(int k=2;k<argc;k++){int f,b,d=5;sscanf(argv[k],"%d:%d:%d",&f,&b,&d);if(t>=f&&t<f+d)mask|=1u<<b;}
 runPlayerFrame();
 int target=requestedDisc();if(target>=0){assert(target==1);
  assert(!disc&&!switched&&t>6000&&t<6900);
  switched=t;screenshot(t);fprintf(stderr,"auto swap at %d\n",t);
  assert(swapDisc(target));
 }
 if(switched&&t==switched+35)sleep(3);
 if(t%150==0&&t>=1500){printf("%d %u %u %u\n",t,tray.get_image_index(),ram[0x1e5c40],ram[0x1e5c41]);screenshot(t+10000*disc);}
 }
 assert(ram[0x1e5c40]==5&&tray.get_image_index()==1);
 if(!disc){FILE*f=fopen("QA4/saved.mcr","wb");assert(f&&fwrite(card(),131072,1,f)==1);fclose(f);}
}
