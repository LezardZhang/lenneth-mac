#include <zlib.h>
// A single atomic file keeps the disc, growth switch and core state together.
// Increment format when upgrading to an incompatible core.
typedef struct {uint32_t magic,format,flags,checksum;} StateHeader;
static NSData *undoPoint;
static NSMenu *stateMenu;
static NSMenuItem *undoItem,*padItemQuick;
static NSInteger slot;
static unsigned padHeld;
static NSString *statePath(NSInteger index){
 return [folder stringByAppendingPathComponent:[NSString stringWithFormat:@"即时存档-%ld.vps",(long)index]];
}
static uint32_t stateCRC(NSData *d){
 uLong sum=crc32(0,d.bytes,offsetof(StateHeader,checksum));
 return (uint32_t)crc32(sum,(const Bytef*)d.bytes+sizeof(StateHeader),d.length-sizeof(StateHeader));
}
static NSData *captureState(void){
 size_t size=retro_serialize_size();
 unsigned disc=tray.get_image_index();
 if(!size||disc>3||tray.get_eject_state())return nil;
 NSMutableData *data=[NSMutableData dataWithLength:sizeof(StateHeader)+size];
 StateHeader *h=data.mutableBytes;
 *h=(StateHeader){0x53505056,1,disc|(perfect?4u:0u),0};
 if(!retro_serialize(h+1,size))return nil;
 h->checksum=stateCRC(data);
 return data;
}
static BOOL stateValid(NSData *data){
 if(data.length!=sizeof(StateHeader)+retro_serialize_size())return NO;
 StateHeader h;[data getBytes:&h length:sizeof h];
 return h.magic==0x53505056&&h.format==1&&h.flags<8&&h.checksum==stateCRC(data);
}
static BOOL restoreState(NSData *data,NSData *memory){
 const StateHeader *h=data.bytes;
 unsigned disc=h->flags&3;
 if((disc!=tray.get_image_index()||tray.get_eject_state())&&!swapDisc(disc))return NO;
 BOOL ok=retro_unserialize(h+1,data.length-sizeof *h);
 // Never rewind the player's current memory card with the emulator snapshot.
 if(!card()||cardSize()!=memory.length)return NO;
 memcpy(card(),memory.bytes,memory.length);
 if(!ok||tray.get_image_index()!=disc||tray.get_eject_state())return NO;
 perfect=(h->flags&4)!=0;
 return YES;
}
static void stateNotice(NSString *message){
 static unsigned sequence;
 unsigned current=++sequence;
 title();window.title=[NSString stringWithFormat:@"%@　｜　%@",message,window.title];
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{
  if(current==sequence&&ready)title();
 });
}
static BOOL sticksAvailable(void){
 return ![padSources containsObject:@14]&&![padSources containsObject:@15];
}
