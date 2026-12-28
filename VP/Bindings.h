// Indices follow the libretro digital pad bit layout.
static NSArray<NSNumber *> *defaultsForPad(void){
 return @[@(kVK_ANSI_K),@(kVK_ANSI_J),@(kVK_Space),@(kVK_Return),
   @(kVK_ANSI_W),@(kVK_ANSI_S),@(kVK_ANSI_A),@(kVK_ANSI_D),
   @(kVK_ANSI_L),@(kVK_ANSI_I),@(kVK_ANSI_Q),@(kVK_ANSI_E),@(kVK_ANSI_U),@(kVK_ANSI_O)];
}
static NSArray *actionsForPad(void){
 return @[@"×  叉（取消）",@"□  方块",@"Select",@"Start",@"↑  上",@"↓  下",@"←  左",@"→  右",@"○  圆圈（确认）",@"△  三角",@"L1",@"R1",@"L2",@"R2"];
}
static NSArray<NSNumber *> *keycodes;
static NSString *const bindingKey=@"PSKeyboardV1";
static NSString *keyName(NSNumber *code){
 static NSDictionary *special;
 static NSArray *letters;
 if(!special){
 special=@{@36:@"回车",@48:@"Tab",@49:@"空格",@51:@"退格",@76:@"小键盘回车",
 @123:@"←",@124:@"→",@125:@"↓",@126:@"↑",@115:@"Home",@119:@"End",@116:@"Page Up",@121:@"Page Down",@117:@"Delete",
 @122:@"F1",@120:@"F2",@99:@"F3",@118:@"F4",@96:@"F5",@97:@"F6",@98:@"F7",@100:@"F8",@101:@"F9",@109:@"F10",@103:@"F11",@111:@"F12"};
 letters=[@"A S D F H G Z X C V § B Q W E R Y T 1 2 3 4 6 5 = 9 7 - 8 0 ] O U [ I P Enter L J ' K ; \\ , / N M . Tab Space `" componentsSeparatedByString:@" "];
 }
 if(special[code])return special[code];
 if(code.unsignedIntegerValue<letters.count)return letters[code.unsignedIntegerValue];
 return [NSString stringWithFormat:@"键码 %@",code];
}
static void loadBindings(NSUserDefaults *prefs){
 NSArray *saved=[prefs arrayForKey:bindingKey];keycodes=defaultsForPad();
 if(saved.count!=keycodes.count||[NSSet setWithArray:saved].count!=saved.count)return;
 for(id n in saved)if(![n isKindOfClass:NSNumber.class]||[n unsignedIntegerValue]>127||[n intValue]==53)return;
 keycodes=saved;
}
@interface BindingPanel:NSPanel
@property(nonatomic,strong) NSMutableArray<NSNumber*> *draft;
@property(nonatomic,strong) NSMutableArray<NSButton*> *buttons;
@property(nonatomic,strong) NSTextField *hint;
@property(nonatomic) NSInteger listening;
@end
@implementation BindingPanel
-(void)refresh{
 for(NSButton *b in self.buttons)b.title=b.tag==self.listening?@"请按键…":keyName(self.draft[b.tag]);
}
-(void)choose:(NSButton*)sender{
 self.listening=sender.tag;
 self.hint.stringValue=[NSString stringWithFormat:@"正在设置 %@，按 Esc 取消录入。",actionsForPad()[sender.tag]];
 [self refresh];
}
-(void)sendEvent:(NSEvent*)event{
 if(self.listening>=0&&event.type==NSEventTypeKeyDown){
 if(event.isARepeat||event.modifierFlags&NSEventModifierFlagCommand)return;
 NSNumber *newKey=@(event.keyCode);
 NSInteger index=self.listening;self.listening=-1;
 if(event.keyCode!=kVK_Escape){
 NSUInteger other=[self.draft indexOfObject:newKey];
 if(other!=NSNotFound&&other!=index){
 self.draft[other]=self.draft[index];
 self.hint.stringValue=[NSString stringWithFormat:@"已与 %@ 交换按键，保存后生效。",actionsForPad()[other]];
 }else self.hint.stringValue=@"已修改，保存后生效。";
 self.draft[index]=newKey;
 }else self.hint.stringValue=@"已取消本次录入。";
 [self refresh];return;
 }
 [super sendEvent:event];
}
-(void)restore:(id)sender{
 self.draft=[defaultsForPad() mutableCopy];self.listening=-1;
 self.hint.stringValue=@"已恢复默认布局，保存后生效。";[self refresh];
}
-(void)accept:(id)sender{[NSApp stopModalWithCode:NSModalResponseOK];}
-(void)cancelOperation:(id)sender{[NSApp stopModalWithCode:NSModalResponseCancel];}
-(void)editWithPreferences:(NSUserDefaults*)prefs{
 self.title=@"自定义按键";self.listening=-1;
 self.draft=[keycodes mutableCopy];self.buttons=[NSMutableArray new];
 self.hint=[NSTextField labelWithString:@"点击按键后按下新键。重复使用同一键会自动交换。"];
 self.hint.frame=NSMakeRect(22,320,470,25);[self.contentView addSubview:self.hint];
 int order[]={4,5,6,7,2,3,12,1,0,8,9,10,11,13};
 for(int i=0;i<14;i++){
 int x=22+245*(i/7),y=282-36*(i%7),n=order[i];
 NSTextField *l=[NSTextField labelWithString:actionsForPad()[n]];
 l.frame=NSMakeRect(x,y+4,117,20);[self.contentView addSubview:l];
 NSButton *b=[NSButton buttonWithTitle:@"" target:self action:@selector(choose:)];
 b.frame=NSMakeRect(x+116,y,108,30);b.tag=n;
 [self.buttons addObject:b];[self.contentView addSubview:b];
 }
 [self refresh];
 NSButton *reset=[NSButton buttonWithTitle:@"恢复默认" target:self action:@selector(restore:)];
 NSButton *cancel=[NSButton buttonWithTitle:@"取消" target:self action:@selector(cancelOperation:)];
 NSButton *apply=[NSButton buttonWithTitle:@"保存" target:self action:@selector(accept:)];
 reset.frame=NSMakeRect(15,14,108,31);cancel.frame=NSMakeRect(305,14,86,31);apply.frame=NSMakeRect(397,14,98,31);
 apply.keyEquivalent=@"\r";cancel.keyEquivalent=@"\033";
 for(NSButton *b in @[reset,cancel,apply])[self.contentView addSubview:b];
 [self center];
 if([NSApp runModalForWindow:self]==NSModalResponseOK){
 keycodes=[self.draft copy];[prefs setObject:keycodes forKey:bindingKey];
 }
 [self orderOut:nil];
}
@end

@interface ControllerPanel : NSPanel
@property(nonatomic,strong) NSMutableArray *draft;
@property(nonatomic,strong) NSMutableArray<NSPopUpButton*> *menus;
@property(nonatomic,strong) NSTextField *status,*hint;
@property(nonatomic,strong) NSSegmentedControl *presets;
@end
@implementation ControllerPanel
-(void)refresh{
 for(NSPopUpButton *b in self.menus)[b selectItemAtIndex:[self.draft[b.tag] integerValue]];
 self.presets.selectedSegment=[self.draft isEqual:presetSources(NO)]?0:[self.draft isEqual:presetSources(YES)]?1:-1;
}
-(void)preset:(NSSegmentedControl*)sender{
 self.draft=[presetSources(sender.selectedSegment==1) mutableCopy];
 self.hint.stringValue=@"已套用整套布局，保存后生效。";[self refresh];
}
-(void)choose:(NSPopUpButton*)b{
 NSInteger other=assignSource(self.draft,b.tag,@(b.indexOfSelectedItem));
 self.hint.stringValue=other<0?@"已修改，保存后生效。":[NSString stringWithFormat:@"已与 %@ 交换按键，保存后生效。",actionsForPad()[other]];
 [self refresh];
}
-(void)checkInput:(id)sender{
 unsigned raw=readPads();
 NSMutableArray *labels=[NSMutableArray array];
 for(unsigned i=0;i<16;i++)if(raw&(1u<<i))[labels addObject:sourceNames()[i]];
 NSString *name=nil;
 for(GCController *c in GCController.controllers)if(c.extendedGamepad){name=c.vendorName?:@"手柄";break;}
 NSString *text=name?[NSString stringWithFormat:@"%@　%@",name,raw?[labels componentsJoinedByString:@" + "]:@"按手柄键测试输入"]:@"未检测到手柄，仍可预先设置。";
 if(![self.status.stringValue isEqual:text])self.status.stringValue=text;
}
-(void)accept:(id)sender{[NSApp stopModalWithCode:NSModalResponseOK];}
-(void)cancelOperation:(id)sender{[NSApp stopModalWithCode:NSModalResponseCancel];}
-(void)editWithPreferences:(NSUserDefaults*)prefs{
 self.title=@"手柄按键";
 self.draft=[padSources mutableCopy];self.menus=[NSMutableArray new];
 self.presets=[NSSegmentedControl segmentedControlWithLabels:@[@"B 确认 · A 取消（默认）",@"A 确认 · B 取消"] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(preset:)];
 self.presets.frame=NSMakeRect(22,369,576,29);
 [self.contentView addSubview:self.presets];
 self.status=[NSTextField labelWithString:@""];
 self.status.frame=NSMakeRect(26,336,565,22);self.status.lineBreakMode=NSLineBreakByTruncatingTail;
 [self.contentView addSubview:self.status];
 int order[]={9,1,8,0,3,2,12,4,5,6,7,10,11,13};
 for(int i=0;i<14;i++){
  int x=26+296*(i/7),y=299-34*(i%7),n=order[i];
  NSTextField *l=[NSTextField labelWithString:actionsForPad()[n]];
  l.frame=NSMakeRect(x,y+3,118,20);[self.contentView addSubview:l];
  NSPopUpButton *b=[[NSPopUpButton alloc]initWithFrame:NSMakeRect(x+116,y,154,26) pullsDown:NO];
  [b addItemsWithTitles:sourceNames()];b.target=self;b.action=@selector(choose:);b.tag=n;
  [self.menus addObject:b];[self.contentView addSubview:b];
 }
 self.hint=[NSTextField labelWithString:@"重复选键会自动交换。左摇杆与方向键共用设置。"];
 self.hint.frame=NSMakeRect(26,58,570,23);self.hint.textColor=NSColor.secondaryLabelColor;
 [self.contentView addSubview:self.hint];
 NSButton *cancel=[NSButton buttonWithTitle:@"取消" target:self action:@selector(cancelOperation:)];
 NSButton *apply=[NSButton buttonWithTitle:@"保存" target:self action:@selector(accept:)];
 cancel.frame=NSMakeRect(401,14,95,31);apply.frame=NSMakeRect(500,14,98,31);
 apply.keyEquivalent=@"\r";cancel.keyEquivalent=@"\033";
 for(NSButton *b in @[cancel,apply])[self.contentView addSubview:b];
 [self refresh];[self checkInput:nil];[self center];
 NSTimer *timer=[NSTimer timerWithTimeInterval:0.04 target:self selector:@selector(checkInput:) userInfo:nil repeats:YES];
 [NSRunLoop.mainRunLoop addTimer:timer forMode:NSModalPanelRunLoopMode];
 if([NSApp runModalForWindow:self]==NSModalResponseOK){
  padSources=[self.draft copy];[prefs setObject:padSources forKey:padKey];
 }
 [timer invalidate];[self orderOut:nil];
}
@end
