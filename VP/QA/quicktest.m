#define main player_main
#import "../Player.m"
#undef main
int main(int argc,char**argv){@autoreleasepool{
 [NSApplication sharedApplication];
 smoke=YES;ready=true;names=@[@"CN1",@"CN2",@"JP1",@"JP2"];
 folder=[NSString stringWithUTF8String:argv[1]];
 char file[4096];assert(realpath("Discs/Game.m3u",file));
 assert(boot(folder.fileSystemRepresentation,file,argc==2?0:1));
 Player *p=[Player new];loadPad(NSUserDefaults.standardUserDefaults);[p setupStates:[NSMenu new]];
 unsigned char *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 NSString *ref=[folder stringByAppendingPathComponent:@"ram"];
 if(argc==2){
  NSData *battle=[NSData dataWithContentsOfFile:@"165000"];assert(battle.length==retro_serialize_size());
  assert(retro_unserialize(battle.bytes,battle.length));
  for(int i=0;i<10;i++){queued=0;runPlayerFrame();}
  assert([[NSData dataWithBytes:ram length:2097152] writeToFile:ref atomically:YES]);
  [p stateAction:[stateMenu itemAtIndex:0]];
  NSMutableData *d=[NSMutableData dataWithContentsOfFile:statePath(1)];assert(stateValid(d));
  ((char*)d.mutableBytes)[900]^=1;assert(!stateValid(d));
  [p selectState:[stateMenu itemAtIndex:5]];assert(slot==2);
  [p stateAction:[stateMenu itemAtIndex:0]];assert(stateValid([NSData dataWithContentsOfFile:statePath(2)]));
  [p selectState:[stateMenu itemAtIndex:4]];
 }
 for(int i=0;i<150;i++){queued=0;runPlayerFrame();}
 NSData *pre=[NSData dataWithBytes:ram length:2097152];
 memset(card(),0x55,131072);
 NSData *mc=[NSData dataWithBytes:card() length:131072];
 [p stateAction:[stateMenu itemAtIndex:1]];
 assert(tray.get_image_index()==0);
 assert(!memcmp(ram,[NSData dataWithContentsOfFile:ref].bytes,2097152));
 assert(!memcmp(card(),mc.bytes,131072));
 for(int i=0;i<30;i++){queued=0;runPlayerFrame();}
 assert(memcmp(ram,[NSData dataWithContentsOfFile:ref].bytes,2097152));
 [p stateAction:undoItem];
 assert(tray.get_image_index()==(argc==2?0:1));
 assert(!memcmp(ram,pre.bytes,2097152)&&!memcmp(card(),mc.bytes,131072));
 fprintf(stderr,"quick save, load, RAM, disc, undo and card passed %d\n",argc);
 retro_unload_game();retro_deinit();
}}
