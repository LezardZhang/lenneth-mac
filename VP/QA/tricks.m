#define main vp_application_main
#include "../Player.m"
#undef main
static void check(BOOL ok){if(!ok)abort();}
static void runCheat(Player *p,int tag){NSMenuItem*i=[tricks itemWithTag:tag];check(i!=nil);[p trick:i];}
static void load(char *path){
 FILE *f=fopen(path,"rb");size_t n=retro_serialize_size();void *s=malloc(n);
 assert(f&&fread(s,n,1,f)==1);fclose(f);assert(retro_unserialize(s,n));free(s);
}
int main(){@autoreleasepool{
 [NSApplication sharedApplication];[NSApp setActivationPolicy:NSApplicationActivationPolicyProhibited];
 folder=[NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString];
 [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:NULL];
 cardPath=[folder stringByAppendingPathComponent:@"temp.mcr"];
 char file[4096];realpath("Discs/Game.m3u",file);assert(boot(folder.fileSystemRepresentation,file,0));
 Player *p=[Player new];tricks=[[NSMenu alloc]initWithTitle:@"金手指"];[p createTricks];ready=true;
 load("162000");
 uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 assert(gameReady(ram,2097152));assert(!perfect&&speed==1);
 runCheat(p,1);assert(perfect&&readGame(ram,0x453bc,4)==0x24020045);
 runCheat(p,1);assert(!perfect&&readGame(ram,0x453bc,4)==0x00431023);
 runCheat(p,4);assert(readGame(ram,VP_MP,4)==100000);
 runCheat(p,5);assert(readGame(ram,VP_MP,4)==VP_LIMIT);
 runCheat(p,6);for(int i=0;i<4;i++)assert(readGame(ram,VP_ACTOR+i*VP_STRIDE+VP_CP,2)==999);
 ram[VP_FAVOR]=20;runCheat(p,7);assert(readGame(ram,VP_FAVOR,2)==100);
 runCheat(p,2);assert(speed==2);runCheat(p,3);assert(speed==3);runCheat(p,9);assert(speed==1);
 assert([NSFileManager.defaultManager contentsOfDirectoryAtPath:folder error:NULL].count==2);
 load("165000");runCheat(p,1);int seen=0;
 for(int t=1;t<=2360;t++){
  mask=0;queued=0;
  if(t>=2&&(t-2)%24<4)mask|=256;
  if((t-1)%28<6)mask|=2;
  if(t>=3&&(t-3)%23<6)mask|=1;
  if(t>=10&&(t-10)%33<4)mask|=512;
  if(t>=43&&(t-43)%138<6)mask|=8;
  if(perfect&&gameReady(ram,2097152))seen|=toggleGrowth(ram,true);
  retro_run();
 }
 printf("battle overlays %d DME %u STR %u INT %u AGL %u DEX %u\n",seen,readGame(ram,VP_ACTOR+8,4),ram[VP_ACTOR+12],ram[VP_ACTOR+14],ram[VP_ACTOR+16],ram[VP_ACTOR+18]);
 assert((seen&2)&&readGame(ram,VP_ACTOR+8,4)==1099&&ram[VP_ACTOR+12]==25&&ram[VP_ACTOR+14]==24&&ram[VP_ACTOR+16]==16&&ram[VP_ACTOR+18]==10);
 retro_unload_game();retro_deinit();puts("all cheats & backup passed");
}}
