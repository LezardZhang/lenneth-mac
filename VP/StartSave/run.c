#include "../Cheats.h"
#include "../Core.h"
#include <unistd.h>
#define R(a) (*(uint32_t*)(ram+a))
int main(int argc,char**argv){
 char root[4096],file[4096];realpath("StartSave",root);realpath("Discs/Game.m3u",file);
 if(!boot(root,file,getenv("DISC")?atoi(getenv("DISC")):0))return 1;
 uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 size_t size=retro_serialize_size();void *state=malloc(size);
 if(strcmp(argv[1],"0")){FILE *in=fopen(argv[1],"rb");if(!in||fread(state,size,1,in)!=1||!retro_unserialize(state,size))return 3;fclose(in);}
 if(getenv("CARD")){FILE*i=fopen(getenv("CARD"),"rb");if(!i||fread(card(),cardSize(),1,i)!=1)return 9;fclose(i);}
 int end=atoi(argv[2]),step=atoi(argv[3]);
 for(int t=1;t<=end;t++){
 mask=0;queued=0;
 for(int k=4;k<argc;k++){int f,b,d=5,r=999999;sscanf(argv[k],"%d:%d:%d:%d",&f,&b,&d,&r);if(t>=f&&(t-f)%r<d)mask|=1u<<b;}
 runPlayerFrame();
 if((t%step==0||t==end)&&width){char path[64];sprintf(path,"StartSave/frame%d.ppm",t);FILE*out=fopen(path,"wb");fprintf(out,"P6\n%u %u\n255\n",width,height);
 for(int j=0;j<width*height;j++){putc(pixels[j]>>16,out);putc(pixels[j]>>8,out);putc(pixels[j],out);}fclose(out);
 printf("%d mp=%u exp=%u eval=%x time=%x chapter=%x\n",t,R(0x1f5f80),R(0x1e5bf8),R(0x1f6264),R(0x1f5f84),R(0x1e5c40));fflush(stdout);}
 }
 FILE *out=fopen("StartSave/last","wb");if(!retro_serialize(state,size))return 4;fwrite(state,size,1,out);fclose(out);
 out=fopen("StartSave/test.mcr","wb");fwrite(card(),cardSize(),1,out);fclose(out);
 out=fopen("StartSave/ram","wb");fwrite(ram,2097152,1,out);fclose(out);
}
