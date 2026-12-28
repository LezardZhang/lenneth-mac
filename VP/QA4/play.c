#include "../Cheats.h"
#include "../Core.h"
#include <unistd.h>
#define R(a) (*(uint32_t*)(ram+a))
int main(int argc,char**argv){
 char root[4096],file[4096];realpath("QA4",root);realpath("Discs/Game.m3u",file);
 if(!boot(root,file,getenv("DISC")?atoi(getenv("DISC")):0))return 1;
 uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 size_t size=retro_serialize_size();void *state=malloc(size);
 if(strcmp(argv[1],"0")){FILE *in=fopen(argv[1],"rb");if(!in||fread(state,size,1,in)!=1||!retro_unserialize(state,size))return 3;fclose(in);}
 if(getenv("CARD")){FILE*i=fopen(getenv("CARD"),"rb");if(!i||fread(card(),cardSize(),1,i)!=1)return 9;fclose(i);}
 if(getenv("CH"))ram[0x1e5c41]=atoi(getenv("CH"));
 if(getenv("P"))ram[0x1e5c42]=atoi(getenv("P"));
 int end=atoi(argv[2]),step=atoi(argv[3]);
 if(getenv("BOOST")){R(0x1f5f80)=1234567;R(0x1e5bf8)=765432;*(uint16_t*)(ram+0x1f6264)=95;for(int i=0;i<5;i++)*(uint16_t*)(ram+0x1dff6c+236*i)=990+i;}
 for(int t=1;t<=end;t++){
 mask=0;queued=0;
 for(int k=4;k<argc;k++){int f,b,d=5,r=999999;sscanf(argv[k],"%d:%d:%d:%d",&f,&b,&d,&r);if(t>=f&&(t-f)%r<d)mask|=1u<<b;}
 if(getenv("GROW")){int hit=toggleGrowth(ram,true);if(hit)fprintf(stderr,"%d %d %d\n",t,hit,ram[0x1dfe9c]);} 
 if(getenv("NEAR")&&t==1)R(0x1dff68)=1;
 if(getenv("SWAP")&&t==atoi(getenv("SWAP"))){if(!swapDisc(1))return 8;}
 if(getenv("PARTY")&&t==atoi(getenv("PARTY"))){FILE*in=fopen("QA4/me","rb");unsigned char *m=malloc(2097152);fread(m,2097152,1,in);fclose(in);
 memcpy(ram+0x1f6204,m+0x1f6204,0x60);
 memcpy(ram+0x1f6278,m+0x1f6278,0x1000);
 memcpy(ram+0x1dfe98,m+0x1dfe98,236*25);free(m);}
 if(getenv("SET")){char*arg=getenv("SET");while(arg){unsigned t1,a,v;if(sscanf(arg,"%u:%x:%x",&t1,&a,&v)==3&&t==t1&&a<2097152)ram[a]=v;arg=strchr(arg,',');if(arg)arg++;}}
 retro_run();
 static unsigned prev;if(prev!=R(0x1eda3c)){prev=R(0x1eda3c);fprintf(stderr,"%d %08x %08x\n",t,prev,R(0x1eda1c));}
 if(getenv("SWAP")&&t==atoi(getenv("SWAP"))+35)sleep(3);
 if(getenv("SNAP")&&t%20==0){char p[60];sprintf(p,"QA4/r%d",t);FILE*o=fopen(p,"wb");fwrite(ram,2097152,1,o);fclose(o);}
 if((t%step==0||t==end)&&width){char path[64];sprintf(path,"QA4/frame%d.ppm",t);FILE*out=fopen(path,"wb");fprintf(out,"P6\n%u %u\n255\n",width,height);
 for(int j=0;j<width*height;j++){putc(pixels[j]>>16,out);putc(pixels[j]>>8,out);putc(pixels[j],out);}fclose(out);
 printf("%d mp=%u exp=%u eval=%x time=%x chapter=%x\n",t,R(0x1f5f80),R(0x1e5bf8),R(0x1f6264),R(0x1f5f84),R(0x1e5c40));fflush(stdout);}
 }
 FILE *out=fopen("QA4/last","wb");if(!retro_serialize(state,size))return 4;fwrite(state,size,1,out);fclose(out);
 out=fopen("QA4/test.mcr","wb");fwrite(card(),cardSize(),1,out);fclose(out);
 out=fopen("QA4/ram","wb");fwrite(ram,2097152,1,out);fclose(out);
}
