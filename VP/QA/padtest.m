#import <Cocoa/Cocoa.h>
#import <Carbon/Carbon.h>
#import "../Gamepad.h"
#import "../Bindings.h"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];
 NSString *suite=NSUUID.UUID.UUIDString;
 NSUserDefaults *prefs=[[NSUserDefaults alloc]initWithSuiteName:suite];
 loadPad(prefs);
 for(unsigned i=0;i<14;i++)assert(mapButtons(1u<<i,padSources)==(1u<<i));
 assert(mapButtons(257,padSources)==257);
 for(int pass=0;pass<3;pass++){
  ControllerPanel *p=[[ControllerPanel alloc]initWithContentRect:NSMakeRect(0,0,620,409) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:NO];
  NSTimer *timer=[NSTimer timerWithTimeInterval:0.25 repeats:NO block:^(NSTimer*t){
   fprintf(stderr,"input: %s\n",p.status.stringValue.UTF8String);
   assert(p.menus.count==14);
   if(!pass){
    assert(p.presets.selectedSegment==0);
    p.presets.selectedSegment=1;[p preset:p.presets];
    assert(mapButtons(1,p.draft)==256);
    NSPopUpButton *b=p.menus[0];
    [b selectItemAtIndex:1];[p choose:b];
    assert(mapButtons(2,p.draft)==512&&mapButtons(512,p.draft)==2);
    [b selectItemAtIndex:14];[p choose:b];
    assert(mapButtons(1<<14,p.draft)==512);
    [p accept:nil];
   }else{
    assert(p.presets.selectedSegment==-1);
    p.presets.selectedSegment=0;[p preset:p.presets];
    if(pass==1)[p cancelOperation:nil];else [p accept:nil];
   }
  }];
  [NSRunLoop.mainRunLoop addTimer:timer forMode:NSModalPanelRunLoopMode];
  [p editWithPreferences:prefs];padSources=nil;loadPad(prefs);
  if(pass<2)assert(mapButtons(1,padSources)==256&&mapButtons(1<<14,padSources)==512);
  else assert([padSources isEqual:defaultSources()]);
 }
 [prefs removePersistentDomainForName:suite];puts("pad UI OK");
}}
