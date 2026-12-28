#include "Core.h"
#include <unistd.h>
int main(int argc,char**argv){
 char root[4096],file[4096];realpath("QA",root);realpath("Discs/Game.m3u",file);
 unsigned id=atoi(argv[1]);
 if(!boot(root,file,id)){fprintf(stderr,"boot failed %u\n",tray.get_image_index?tray.get_image_index():99);return 1;}
 fprintf(stderr,"mounted %u card=%zu fmt=%u\n",id,cardSize(),pixfmt);
 for(int t=1;t<=atoi(argv[2]);t++){
 mask=0;queued=0;
 for(int k=3;k<argc;k++){int f,b;sscanf(argv[k],"%d:%d",&f,&b);if(t>=f&&t<f+6)mask|=1u<<b;}
 if(id==1&&t==3600){fprintf(stderr,"insert disc 1\n");if(!swapDisc(0))return 4;}
 retro_run();
 if(t%120==0&&width){char path[64];sprintf(path,"QA/%d-%d.ppm",id,t);FILE*out=fopen(path,"wb");fprintf(out,"P6\n%u %u\n255\n",width,height);
 for(int j=0;j<width*height;j++){putc(pixels[j]>>16,out);putc(pixels[j]>>8,out);putc(pixels[j],out);}fclose(out);}
 }
 if(cardSize()!=131072||!card()||!width)return 2;
 unsigned char cp[131072];memcpy(cp,card(),131072);
 for(unsigned i=0;i<4;i++)if(!swapDisc(i)||memcmp(cp,card(),131072))return 3;
 fprintf(stderr,"swap test OK %u x %u audio %u\n",width,height,queued);retro_unload_game();retro_deinit();
}
