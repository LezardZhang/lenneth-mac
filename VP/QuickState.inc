-(void)refreshStates{
 for(NSMenuItem *item in stateMenu.itemArray){
  if(item.action!=@selector(selectState:))continue;
  NSDate *date=[NSFileManager.defaultManager attributesOfItemAtPath:statePath(item.tag) error:nil].fileModificationDate;
  NSString *stamp=date?[NSDateFormatter localizedStringFromDate:date dateStyle:NSDateFormatterShortStyle timeStyle:NSDateFormatterMediumStyle]:@"空";
  item.title=[NSString stringWithFormat:@"槽位 %ld　%@",(long)item.tag,stamp];
  item.state=item.tag==slot?NSControlStateValueOn:NSControlStateValueOff;
 }
 undoItem.enabled=undoPoint!=nil;
 padItemQuick.enabled=sticksAvailable();
 padItemQuick.state=sticksAvailable()&&[NSUserDefaults.standardUserDefaults boolForKey:@"QuickSticks"];
 padItemQuick.title=sticksAvailable()?@"手柄快捷键　L3 存档，R3 读档":@"手柄快捷键不可用（L3 或 R3 已绑定）";
}
-(void)selectState:(NSMenuItem*)sender{
 slot=sender.tag;
 if(!smoke)[NSUserDefaults.standardUserDefaults setInteger:slot forKey:@"QuickSlot"];
 [self refreshStates];
}
-(void)toggleSticks:(id)sender{
 BOOL on=!padItemQuick.state;
 [NSUserDefaults.standardUserDefaults setBool:on forKey:@"QuickSticks"];
 padHeld=readPads();[self refreshStates];
}
-(void)stateAction:(NSMenuItem*)sender{
 if(!ready||NSApp.modalWindow)return;
 if(NSApp.currentEvent.type==NSEventTypeKeyDown&&NSApp.currentEvent.isARepeat)return;
 BOOL writing=sender.tag==1,undo=sender.tag==2;
 NSString *path=statePath(slot);
 NSData *target=nil;
 if(!writing){
  target=undo?undoPoint:[NSData dataWithContentsOfFile:path];
  if(!target){stateNotice(undo?@"没有可撤销的读档":@"当前槽位没有可读取的存档");return;}
  if(!stateValid(target)){warn(@"即时存档损坏或版本不兼容，已保留当前进度。");return;}
 }
 NSData *before=captureState();
 if(!before){stateNotice(@"无法记录当前进度，请稍后重试");return;}
 if(writing){
  NSError *error=nil;
  if(![before writeToFile:path options:NSDataWritingAtomic error:&error]){warn(error.localizedDescription);return;}
  [self refreshStates];
  stateNotice([NSString stringWithFormat:@"已存入槽位 %ld",(long)slot]);return;
 }
 if(!card()||cardSize()!=131072)return;
 NSData *memory=[NSData dataWithBytes:card() length:cardSize()];
 if(!restoreState(target,memory)){
  if(!restoreState(before,memory)){paused=true;warn(@"无法恢复进度，游戏已暂停。请重新启动。");}
  else warn(@"读档失败，已返回原进度。");
  return;
 }
 undoPoint=before;
 if(!smoke)[NSUserDefaults.standardUserDefaults setInteger:tray.get_image_index() forKey:@"Disc"];
 keys=mask=queued=0;paused=false;backed=false;
 [self syncTricks];[self refreshStates];
 stateNotice(undo?@"已返回读档前":[NSString stringWithFormat:@"已读取槽位 %ld",(long)slot]);
}
-(void)setupStates:(NSMenu*)menu{
 stateMenu=menu;menu.autoenablesItems=NO;
 slot=[NSUserDefaults.standardUserDefaults integerForKey:@"QuickSlot"];
 if(slot<1||slot>3||smoke)slot=1;
 for(NSNumber *index in @[@1,@0,@2]){
  int i=index.intValue;
  NSMenuItem *item=[menu addItemWithTitle:@[@"即时读档",@"即时存档",@"撤销上次读档"][i] action:@selector(stateAction:) keyEquivalent:@[@"l",@"s",@""][i]];
  item.tag=i;item.target=self;if(i==2)undoItem=item;
 }
 [menu addItem:NSMenuItem.separatorItem];
 for(int i=1;i<=3;i++){
  NSMenuItem *item=[menu addItemWithTitle:@"" action:@selector(selectState:) keyEquivalent:@""];
  item.tag=i;item.target=self;
 }
 [menu addItem:NSMenuItem.separatorItem];
 padItemQuick=[menu addItemWithTitle:@"" action:@selector(toggleSticks:) keyEquivalent:@""];
 padItemQuick.target=self;[self refreshStates];
}
