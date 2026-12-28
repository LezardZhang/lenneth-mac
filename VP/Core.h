#include "Runtime/libretro.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static struct retro_disk_control_ext_callback tray;
static const char *base;
static unsigned pixfmt,mask,width,height;
static uint32_t pixels[1024*600];
static int16_t samples[32768];
static unsigned queued;
static bool env(unsigned cmd,void *data){
 switch(cmd){
 case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:pixfmt=*(unsigned*)data;return pixfmt<=2;
 case RETRO_ENVIRONMENT_GET_CAN_DUPE:*(bool*)data=true;return true;
 case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:*(const char**)data=base;return true;
 case RETRO_ENVIRONMENT_GET_DISK_CONTROL_INTERFACE_VERSION:*(unsigned*)data=1;return true;
 case RETRO_ENVIRONMENT_SET_DISK_CONTROL_EXT_INTERFACE:memcpy(&tray,data,sizeof(tray));return true;
 case RETRO_ENVIRONMENT_SET_DISK_CONTROL_INTERFACE:memcpy(&tray,data,sizeof(struct retro_disk_control_callback));return true;
 case RETRO_ENVIRONMENT_GET_VARIABLE:{
 struct retro_variable*v=data;v->value=NULL;
 if(!strcmp(v->key,"pcsx_rearmed_bios"))v->value="HLE";
 if(!strcmp(v->key,"pcsx_rearmed_drc"))v->value="disabled";
 if(!strcmp(v->key,"pcsx_rearmed_memcard1"))v->value="libretro";
 return v->value!=NULL;}
 case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:*(bool*)data=false;return true;
 default:return false;
 }}
static void video(const void *data,unsigned w,unsigned h,size_t pitch){
 if(!data||!w||!h||w>1024||h>600)return;
 width=w;height=h;
 for(unsigned y=0;y<h;y++){
 const uint16_t *in=(const uint16_t*)((const char*)data+pitch*y);
 for(unsigned x=0;x<w;x++){
 uint32_t a=in[x];pixels[y*w+x]=pixfmt==1?((uint32_t*)in)[x]:pixfmt==2?((a&63488)<<8)|((a&2016)<<5)|((a&31)<<3):((a&31744)<<9)|((a&992)<<6)|((a&31)<<3);
 }}}
static size_t batch(const int16_t *data,size_t n){
 if(queued+n<=16384){memcpy(samples+2*queued,data,n*4);queued+=n;}return n;}
static void sound(int16_t l,int16_t r){int16_t a[]={l,r};batch(a,1);}
static void pollPad(void){}
static int16_t input(unsigned p,unsigned d,unsigned idx,unsigned id){return !p&&d==RETRO_DEVICE_JOYPAD&&id<16&&((mask>>id)&1);}
static bool boot(const char *root,const char* playlist,unsigned disc){
 base=strdup(root);
 retro_set_environment(env);retro_set_video_refresh(video);retro_set_audio_sample(sound);retro_set_audio_sample_batch(batch);retro_set_input_poll(pollPad);retro_set_input_state(input);
 retro_init();
 if(disc && tray.set_initial_image){char path[4096];snprintf(path,sizeof path,"%.*s/%s%d.cue",(int)(strrchr(playlist,'/')-playlist),playlist,disc<2?"CN":"JP",1+disc%2);tray.set_initial_image(disc,path);}
 struct retro_game_info game={.path=strdup(playlist)};
 if(!retro_load_game(&game))return false;
 retro_set_controller_port_device(0,RETRO_DEVICE_JOYPAD);
 return tray.get_num_images&&tray.get_num_images()==4&&tray.get_image_index()==disc;
}
static bool swapDisc(unsigned n){
 if(n>3||!tray.set_eject_state(true))return false;
 bool changed=tray.set_image_index(n);bool closed=tray.set_eject_state(false);
 return changed&&closed&&tray.get_image_index()==n&&!tray.get_eject_state();
}
static void *card(void){return retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);}
static size_t cardSize(void){return retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);}

// Tianhuan 1.04 moves the terrain viewport offscreen on a BIOS mismatch.
// The HLE BIOS also triggers this old VGS workaround. Restore the native
// X offset (-160) in the loaded map overlay only, never on disc or in saves.
static bool restoreTerrain(void){
 static const uint32_t setup[]={
  0xa082022c,0x3c038005,0x08014179,0x8c63f154,
  0xa48201e4,0x2402ff78,0xa48201e6,0x24020140
 };
 static const uint32_t offset[]={
  0x3c09bfc7,0x952a0000,0x340b1221,0x114b0002,
  0x2402ff60,0x24029060,0x0800c045,0x00000000
 };
 if(tray.get_image_index()>1 || retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)!=2097152)return false;
 uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 if(!ram || memcmp(ram+0x505e4,offset,sizeof offset) ||
    memcmp(ram+0x30104,setup,sizeof setup))return false;
 memcpy(ram+0x505f8,&offset[4],sizeof(uint32_t));
 return true;
}
static void runPlayerFrame(void){
 restoreTerrain();
 retro_run();
}
