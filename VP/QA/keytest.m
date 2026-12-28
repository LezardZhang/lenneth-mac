#define main player_main
#import "../Player.m"
#undef main
@interface Stroke : NSObject
@property unsigned short keyCode;
@property NSEventModifierFlags modifierFlags;
@end
@implementation Stroke
@end
int main(){@autoreleasepool{
 keycodes=defaultsForPad(); Screen *view=[[Screen alloc] initWithFrame:NSZeroRect]; Stroke *s=[Stroke new];
 unsigned code[]={40,38,49,36,13,1,0,2,37,34,12,14,32,31};
 for(unsigned i=0;i<14;i++){
 s.keyCode=code[i];[view keyDown:(id)s];assert(keys==(1u<<i));[view keyUp:(id)s];assert(!keys);
 }
 s.keyCode=13;[view keyDown:(id)s];s.keyCode=37;[view keyDown:(id)s];assert(keys==272);
 [view keyUp:(id)s];assert(keys==16);s.keyCode=13;[view keyUp:(id)s];assert(!keys);
 s.modifierFlags=NSEventModifierFlagCommand;s.keyCode=38;[view keyDown:(id)s];assert(!keys);
 puts("14 bindings, simultaneous keys, key release and Command-J passed");
}}
