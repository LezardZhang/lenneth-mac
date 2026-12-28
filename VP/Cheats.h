// PS1 SLPM-86379/80. Data fields only. Never freeze overlay / executable addresses.
// https://w.atwiki.jp/ps_par/pages/32.html
// https://gameha.com/works/kaizou/kaizou/code/user2010/PS_SLPM-86379~86380.html
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
enum { VP_MP=0x1f5f80, VP_EXP=0x1e5bf8, VP_FAVOR=0x1f6264, VP_PARTY=0x1f6278,
 VP_ACTOR=0x1dfe98, VP_STRIDE=236, VP_CP=212, VP_LIMIT=99999999 };
static uint32_t readGame(const uint8_t *ram,unsigned off,unsigned n){
 uint32_t v=0;memcpy(&v,ram+off,n);return v;
}
static bool gameReady(const uint8_t *ram,size_t size){
 return ram&&size==2097152&&readGame(ram,VP_ACTOR,4)==0x801df364&&
 ram[VP_ACTOR+4]>=1&&ram[VP_ACTOR+4]<=99&&
 readGame(ram,VP_MP,4)<=VP_LIMIT&&readGame(ram,VP_EXP,4)<=VP_LIMIT&&
 readGame(ram,VP_FAVOR,2)<=100&&ram[0x1e5c41]<=8;
}
static void raiseStat(uint8_t *ram,unsigned off,unsigned len,unsigned value){
 if(readGame(ram,off,len)<value)memcpy(ram+off,&value,len);
}
static void boostParty(uint8_t *ram){
 for(unsigned i=0;i<4;i++){
 unsigned actor=ram[VP_PARTY+i];if(!actor||actor>25)continue;
 unsigned p=VP_ACTOR+(actor-1)*VP_STRIDE;
 if(ram[p+4]&&ram[p+4]<=99)raiseStat(ram,p+VP_CP,2,999);
 }
}
// Only when a complete level-up overlay is resident. These scratch locations
// contain unrelated data outside of battle results and the party menu.
static bool growthOverlay(uint8_t *ram,unsigned dme,bool active){
 unsigned offsets[]={0,0xa8,0xf8,0x148,0x198};
 if(readGame(ram,dme-4,4)!=0x00031840||readGame(ram,dme+8,4)!=0x00e28821)return false;
 for(int i=0;i<5;i++){
 unsigned pos=dme+offsets[i];
 unsigned old=i?0:0x00431023,highest=i?0x24020004:0x24020045;
 unsigned cur=readGame(ram,pos,4);
 if(cur!=old&&cur!=highest)return false;
 if(i&&(readGame(ram,pos+4,4)!=(unsigned)(0x96030006+i*2)||
        readGame(ram,pos-0x1c,4)!=0x0c0258fb))return false;
 }
 for(int i=0;i<5;i++){
 uint32_t target=active?(i?0x24020004:0x24020045):(i?0:0x00431023);
 memcpy(ram+dme+offsets[i],&target,4);
 }
 return true;
}
static unsigned toggleGrowth(uint8_t *ram,bool active){
 unsigned mask=0;
 if(growthOverlay(ram,0x453bc,active))mask|=1;
 if(growthOverlay(ram,0x99a90,active))mask|=2;
 return mask;
}
