#import <Cocoa/Cocoa.h>
#import <Carbon/Carbon.h>
#import "../Bindings.h"
int main(){@autoreleasepool{
 [NSApplication sharedApplication];
 NSString *suite=NSUUID.UUID.UUIDString;
 NSUserDefaults *prefs=[[NSUserDefaults alloc]initWithSuiteName:suite];
 loadBindings(prefs);
 assert([keyName(keycodes[8]) isEqual:@"L"]);
 for(int i=0;i<3;i++){
 BindingPanel *p=[[BindingPanel alloc]initWithContentRect:NSMakeRect(0,0,512,361) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:NO];
 NSTimer *timer=[NSTimer timerWithTimeInterval:0.25 repeats:NO block:^(NSTimer *t){
 assert(p.buttons.count==14);
 if(!i){
 for(NSButton *b in p.buttons)if(b.tag==3)[p choose:b];
 [p sendEvent:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:p.windowNumber context:nil characters:@"l" charactersIgnoringModifiers:@"l" isARepeat:NO keyCode:37]];
 assert([p.draft[3] intValue]==37&&[p.draft[8] intValue]==36);
 }else [p restore:nil];
 if(i==1)[p cancelOperation:nil];else [p accept:nil];
 }];
 [NSRunLoop.currentRunLoop addTimer:timer forMode:NSModalPanelRunLoopMode];
 [p editWithPreferences:prefs];
 keycodes=nil;loadBindings(prefs);
 assert([keycodes[3] intValue]==(i==2?36:37));
 }
 [prefs removePersistentDomainForName:suite];
 puts("panel passed: remap Start, swap Circle, save, reload, cancel, restore");
}}
