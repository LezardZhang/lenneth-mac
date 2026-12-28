#import <Cocoa/Cocoa.h>
#import <Carbon/Carbon.h>
#import "Gamepad.h"
#import "Bindings.h"
#import <WebKit/WebKit.h>
static BOOL smoke;
#import <GameController/GameController.h>
#import <AVFoundation/AVFoundation.h>
#include <stdatomic.h>
#include <sys/file.h>
#include "Core.h"
#include "AutoDisc.h"
#include "Cheats.h"
static NSMenu *tricks;
static bool perfect,backed;
static unsigned speed=1;
extern void VPGuideShow(void);
static unsigned keys;
static bool paused,ready;
static NSString *folder,*cardPath;
static NSData *lastCard;
static NSArray *names;
static NSWindow *window;
static AVAudioEngine *audio;
static int16_t ring[32768];
static _Atomic unsigned wr,rd;
static void startAudio(void){
 audio=[AVAudioEngine new];
 AVAudioFormat *fmt=[[AVAudioFormat alloc]initStandardFormatWithSampleRate:44100 channels:2];
 AVAudioSourceNode *node=[[AVAudioSourceNode alloc]initWithFormat:fmt renderBlock:^OSStatus(BOOL *silent,const AudioTimeStamp *time,AVAudioFrameCount count,AudioBufferList *buf){
 unsigned r=atomic_load(&rd),w=atomic_load(&wr);
 for(unsigned i=0;i<count;i++){
 for(unsigned c=0;c<2;c++)((float*)buf->mBuffers[c].mData)[i]=r==w?0:ring[(r%16384)*2+c]/32768.f;
 if(r!=w)r++;
 }atomic_store(&rd,r);return noErr;}];
 [audio attachNode:node];NSError *err=nil;
 if(@available(macOS 27.0,*)){if(![audio connect:node to:audio.mainMixerNode format:fmt error:&err]){NSLog(@"%@",err);return;}}
 else [audio connect:node to:audio.mainMixerNode format:fmt];
 if(![audio startAndReturnError:&err])NSLog(@"%@",err);
}
static void warn(NSString *s){NSAlert *a=[NSAlert new];a.messageText=s;[a runModal];}
static void title(void){
 window.title=[NSString stringWithFormat:@"北欧女神 · 蕾娜斯    |    %@    %@    ⌘G 攻略    ⌘K 操作",names[tray.get_image_index()],paused?@"暂停":@""];
 if(perfect)window.title=[window.title stringByAppendingString:@"　最高成长"];
 if(speed>1)window.title=[window.title stringByAppendingFormat:@"　%u×",speed];
}
static bool saveCard(bool backup){
 if(!ready||!card()||cardSize()!=131072)return false;
 NSData *d=[NSData dataWithBytes:card() length:cardSize()];
 NSError *e=nil;
 if(![d isEqual:lastCard]){
 if(![d writeToFile:cardPath options:NSDataWritingAtomic error:&e]){paused=true;warn(e.localizedDescription);return false;}
 lastCard=d;
 }
 if(backup){
 NSString *path=[folder stringByAppendingPathComponent:[NSString stringWithFormat:@"换盘前-%.3f.mcr",NSDate.date.timeIntervalSince1970]];
 if(![d writeToFile:path options:NSDataWritingWithoutOverwriting error:&e]){warn(e.localizedDescription);return false;}
 }return true;
}
#include "QuickState.h"
@interface Screen:NSView
@end
@implementation Screen
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)isOpaque{return YES;}
-(void)drawRect:(NSRect)r{
 [NSColor.blackColor setFill];NSRectFill(self.bounds);if(!width||!height)return;
 CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
 CGDataProviderRef data=CGDataProviderCreateWithData(NULL,pixels,width*height*4,NULL);
 CGImageRef im=CGImageCreate(width,height,8,32,width*4,space,kCGBitmapByteOrder32Little|kCGImageAlphaNoneSkipFirst,data,NULL,false,kCGRenderingIntentDefault);
 CGFloat w=self.bounds.size.width,h=self.bounds.size.height,f=MIN(w/4,h/3);
 CGContextRef ctx=NSGraphicsContext.currentContext.CGContext;CGContextSetInterpolationQuality(ctx,kCGInterpolationLow);
 CGContextDrawImage(ctx,CGRectMake((w-4*f)/2,(h-3*f)/2,4*f,3*f),im);
 CGImageRelease(im);CGDataProviderRelease(data);CGColorSpaceRelease(space);
}
-(void)key:(NSEvent*)e down:(BOOL)down{
 if(down && (e.modifierFlags & NSEventModifierFlagCommand))return;
 for(unsigned i=0;i<keycodes.count;i++)
   if(keycodes[i].unsignedShortValue==e.keyCode){if(down)keys|=1u<<i;else keys&=~(1u<<i);}
}
-(void)keyDown:(NSEvent*)e{[self key:e down:YES];}
-(void)keyUp:(NSEvent*)e{[self key:e down:NO];}
@end
@interface Player:NSObject<NSApplicationDelegate,NSWindowDelegate>
@end
@implementation Player
#include "Tricks.inc"
#include "QuickState.inc"
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)app{return YES;}
-(void)windowWillClose:(NSNotification*)note{[NSApp terminate:nil];}
-(void)windowDidResignKey:(NSNotification*)note{keys=0;}
-(void)applicationWillTerminate:(NSNotification*)note{if(ready){[audio stop];saveCard(false);ready=false;retro_unload_game();retro_deinit();}}
-(void)game:(id)sender{[window makeKeyAndOrderFront:nil];}
-(void)guide:(id)sender{VPGuideShow();}
-(void)pause:(id)sender{paused=!paused;keys=0;title();}
-(void)showFolder:(id)sender{[NSWorkspace.sharedWorkspace openURL:[NSURL fileURLWithPath:folder]];}
-(void)bindings:(id)sender{
 BOOL previous=paused;paused=true;keys=0;
 BOOL pad=[sender tag]==1;
 id panel=[[(pad?ControllerPanel.class:BindingPanel.class) alloc]initWithContentRect:NSMakeRect(0,0,pad?620:512,pad?409:361) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:NO];
 [panel editWithPreferences:NSUserDefaults.standardUserDefaults];
 [self refreshStates];padHeld=readPads();
 paused=previous;keys=0;[window makeKeyAndOrderFront:nil];[window makeFirstResponder:window.contentView];
}
-(void)controls:(id)sender{
 NSMutableString *s=[NSMutableString stringWithString:@"⌘, 键盘　⇧⌘, 手柄　⌘P 暂停\n⌘S 即时存档　⌘L 即时读档\n⌘G 打开攻略　⌘J 返回游戏\n\n"];
 for(NSNumber *n in @[@4,@6,@5,@7,@1,@0,@8,@9,@3,@2,@10,@11,@12,@13]){
 NSUInteger i=n.unsignedIntegerValue;
 [s appendFormat:@"%@　%@　/　%@\n",actionsForPad()[i],keyName(keycodes[i]),sourceNames()[padSources[i].unsignedIntValue]];}
 [s appendString:@"\n左摇杆与方向键共用设置。请在游戏内存档。"];
 warn(s);
}
-(void)help:(id)sender{
 warn(@"确认读档后，如果游戏要求另一张盘，应用会自动备份记忆卡并切换到同一语言的对应光盘。第四章结束时也会自动换盘。请等几秒，进入第五章后另存一格。若提示一直未消失，可从「换盘」菜单手动载入提示中的光盘。\n\n若卡住，选择「重启到日文 CD1」并读取第四章记忆卡档。等游戏要求换盘时切到日文 CD2，进入第五章后另存新档。最后「重启到中文 CD2」，读取新档。\n\n四个盘位共用同一张记忆卡，每次换盘前另存备份。重启会丢弃未保存的进度。");
}
-(void)change:(NSMenuItem*)item{
 int n=(int)(item.tag%4);BOOL restart=item.tag>=4;
 if(restart){NSAlert*a=[NSAlert new];a.messageText=item.title;a.informativeText=@"将从该盘重新启动，尚未写入记忆卡的进度会丢失。";[a addButtonWithTitle:@"重新启动"];[a addButtonWithTitle:@"取消"];if([a runModal]!=NSAlertFirstButtonReturn)return;}
 [self loadDisc:n restart:restart automatic:NO];
}
-(void)loadDisc:(int)n restart:(BOOL)restart automatic:(BOOL)automatic{
 if(!saveCard(true))return;
 if(!automatic){[self disableTricks];backed=false;}
 if(!swapDisc(n)){warn(@"换盘失败，请检查应用内镜像。");return;}
 if(restart)retro_reset();
 [NSUserDefaults.standardUserDefaults setInteger:n forKey:@"Disc"];
 if(!automatic){paused=false;keys=0;[window makeKeyAndOrderFront:nil];}
 title();
}
-(void)applicationDidFinishLaunching:(NSNotification*)note{
 names=@[@"中文 CD1",@"中文 CD2",@"日文 CD1",@"日文 CD2"];
 smoke=[NSProcessInfo.processInfo.arguments containsObject:@"--verify-vp"];
 folder=smoke?[NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString]:[NSHomeDirectory() stringByAppendingPathComponent:@"Library/Application Support/LennethPS"];
 NSError *error=nil;
 if(![NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:&error]){warn(error.localizedDescription);[NSApp terminate:nil];return;}
 int lock=open([folder stringByAppendingPathComponent:@"session.lock"].fileSystemRepresentation,O_CREAT|O_RDWR,0600);
 if(lock<0||flock(lock,LOCK_EX|LOCK_NB)){warn(@"无法独占记忆卡，请确认只打开了一份游戏。");[NSApp terminate:nil];return;}
 NSString *path=[NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"Discs/Game.m3u"];
 NSInteger index=[NSUserDefaults.standardUserDefaults integerForKey:@"Disc"];
 if(smoke||index<0||index>3)index=0;
 if(!boot(folder.fileSystemRepresentation,path.fileSystemRepresentation,(unsigned)index)||!card()||cardSize()!=131072){warn(@"无法载入双盘游戏或记忆卡。");[NSApp terminate:nil];return;}
 cardPath=[folder stringByAppendingPathComponent:@"Lenneth.mcr"];
 if([NSFileManager.defaultManager fileExistsAtPath:cardPath]){
 lastCard=[NSData dataWithContentsOfFile:cardPath];if(lastCard.length!=cardSize()){warn(@"记忆卡文件大小异常，已停止启动，原文件未覆盖。");[NSApp terminate:nil];return;}
 memcpy(card(),lastCard.bytes,lastCard.length);}
 ready=true;
 NSMenu *bar=[NSMenu new];NSApp.mainMenu=bar;
 NSMenu *(^menu)(NSString*)=^NSMenu*(NSString*s){NSMenu *m=[[NSMenu alloc]initWithTitle:s];[bar addItemWithTitle:s action:nil keyEquivalent:@""].submenu=m;return m;};
 NSMenu*app=menu(@"北欧女神");[app addItemWithTitle:@"退出北欧女神" action:@selector(terminate:) keyEquivalent:@"q"];
 loadBindings(NSUserDefaults.standardUserDefaults);
 loadPad(NSUserDefaults.standardUserDefaults);
 NSMenu*play=menu(@"游戏");
 [play addItemWithTitle:@"自定义键盘按键…" action:@selector(bindings:) keyEquivalent:@","].target=self;
 NSMenuItem *padItem=[play addItemWithTitle:@"自定义手柄按键…" action:@selector(bindings:) keyEquivalent:@","];
 padItem.target=self;padItem.tag=1;padItem.keyEquivalentModifierMask=NSEventModifierFlagCommand|NSEventModifierFlagShift;
 [play addItemWithTitle:@"操作说明" action:@selector(controls:) keyEquivalent:@"k"];
 [play addItemWithTitle:@"打开英灵手册" action:@selector(guide:) keyEquivalent:@"g"];
 [play addItemWithTitle:@"返回游戏" action:@selector(game:) keyEquivalent:@"j"];
 [play addItemWithTitle:@"暂停或继续" action:@selector(pause:) keyEquivalent:@"p"];
 [play addItemWithTitle:@"打开存档目录" action:@selector(showFolder:) keyEquivalent:@""];
 [self setupStates:menu(@"即时存档")];
 tricks=menu(@"金手指");[self createTricks];
 NSMenu *discs=menu(@"换盘");
 [discs addItemWithTitle:@"自动换盘说明" action:@selector(help:) keyEquivalent:@""];
 for(int i=0;i<8;i++){
 if(i%4==0)[discs addItem:NSMenuItem.separatorItem];
 NSMenuItem *it=[discs addItemWithTitle:[(i<4?@"载入 ":@"重启到 ") stringByAppendingString:names[i%4]] action:@selector(change:) keyEquivalent:@""];it.tag=i;it.target=self;}
 window=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,960,720) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
 window.releasedWhenClosed=NO;window.delegate=self;window.contentView=[[Screen alloc]initWithFrame:NSMakeRect(0,0,960,720)];window.contentMinSize=NSMakeSize(320,240);
 [window center];[window setFrameAutosaveName:@"GameWindow"];title();[window makeKeyAndOrderFront:nil];[window makeFirstResponder:window.contentView];[NSApp activateIgnoringOtherApps:YES];
 startAudio();if(smoke)audio.mainMixerNode.outputVolume=0;
 struct retro_system_av_info info;retro_get_system_av_info(&info);
 [NSTimer scheduledTimerWithTimeInterval:1.0/info.timing.fps target:self selector:@selector(tick:) userInfo:nil repeats:YES];
}
-(void)tick:(id)sender{
 static unsigned frame;if(paused||!ready)return;
 unsigned raw=readPads(),edge=raw&~padHeld;padHeld=raw;
 if(window.isKeyWindow&&padItemQuick.state&&((raw>>14)==1||(raw>>14)==2)&&(edge&0xc000)){
  [self stateAction:[stateMenu itemAtIndex:(edge&0x4000)?0:1]];return;
 }
 mask=window.isKeyWindow?(keys|mapButtons(raw,padSources)):0;
 for(unsigned i=0;i<speed;i++){
  if(perfect){
   uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
   if(gameReady(ram,retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)))toggleGrowth(ram,true);
  }
  queued=0;runPlayerFrame();
  int target=requestedDisc();
  if(target>=0){[self loadDisc:target restart:NO automatic:YES];break;}
 }
 if(speed>1)queued=0;
 unsigned w=atomic_load(&wr);
 if(w-atomic_load(&rd)+queued<=8192){for(unsigned i=0;i<queued;i++)memcpy(ring+((w+i)%16384)*2,samples+i*2,4);atomic_store(&wr,w+queued);}
 [window.contentView setNeedsDisplay:YES];if(++frame%120==0)saveCard(false);
#include "QA/verify.inc"
}
@end
int main(){@autoreleasepool{
 [NSApplication sharedApplication];[NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
 __attribute__((objc_precise_lifetime)) Player *p=[Player new];NSApp.delegate=p;[NSApp run];return 0;}}
