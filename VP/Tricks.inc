-(void)syncTricks{
 for(NSMenuItem *item in tricks.itemArray){
  if(item.action!=@selector(trick:))continue;
  item.state=((item.tag==1&&perfect)||(item.tag==2&&speed==2)||(item.tag==3&&speed==3))?NSControlStateValueOn:NSControlStateValueOff;
 }
 title();
}
-(void)disableTricks{
 if(perfect&&retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)==2097152){
  uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
  if(ram)toggleGrowth(ram,false);
 }
 perfect=false;speed=1;[self syncTricks];
}
-(void)trick:(NSMenuItem*)item{
 keys=0;NSInteger action=item.tag;
 if(action==0){
  warn(@"贤者之石效果　请在战斗结算或分配经验之前勾选。只影响之后的升级，DME、力量、智力、敏捷、灵巧取本级最高随机增量。保留角色差异，不补过去的等级，不添加道具。\n\n资源补给　进入游戏并获得队伍后使用，退出再打开游戏内菜单刷新。只补一次。\n\n倍速时静音，再点同一倍速恢复。换盘、重启与退出会关闭开关，已经获得的成长和资源会随游戏内存档保留。\n\n首次修改前自动备份记忆卡，备份不含未存进度。请另存一格。");
  return;
 }
 if(action==9){[self disableTricks];return;}
 if(action==2||action==3){speed=(speed==action)?1:(unsigned)action;[self syncTricks];return;}
 if(action==1&&perfect){
  if(retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)==2097152){
   uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
   if(ram)toggleGrowth(ram,false);
  }
  perfect=false;[self syncTricks];return;
 }
 if(tray.get_image_index()>1){warn(@"成长与资源补给仅适用于天幻 1.04 中文盘。");return;}
 uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
 if(!ram||retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)!=2097152)return;
 if(action!=1&&!gameReady(ram,2097152)){warn(@"请先载入游戏进度，等队伍可以操作后再使用补给。");return;}
 if(!backed){
  if(!saveCard(false))return;
  NSString *dest=[folder stringByAppendingPathComponent:[NSString stringWithFormat:@"金手指前-%.3f.mcr",NSDate.date.timeIntervalSince1970]];
  NSError *error=nil;
  if(![lastCard writeToFile:dest options:NSDataWritingWithoutOverwriting error:&error]){warn(error.localizedDescription);return;}
  backed=true;
 }
 switch(action){
  case 1:perfect=true;if(gameReady(ram,2097152))toggleGrowth(ram,true);break;
  case 4:raiseStat(ram,VP_MP,4,100000);break;
  case 5:raiseStat(ram,VP_MP,4,VP_LIMIT);break;
  case 6:boostParty(ram);break;
  case 7:raiseStat(ram,VP_FAVOR,2,100);break;
  default:return;
 }
 [self syncTricks];
 if(action>=4){
  window.title=[NSString stringWithFormat:@"已执行「%@」　重新打开游戏内菜单查看",item.title];
  dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{if(ready)title();});
 }
}
-(void)createTricks{
 NSArray *options=@[@"使用说明与存档备份…",@"贤者之石效果 · 升级五项最高成长",@"2 倍速（静音）",@"3 倍速（静音）",@"MP 补至 10 万",@"MP 补至 99,999,999",@"出战队员 CP 补至 999",@"评价值恢复至 100",@"",@"关闭成长和倍速"];
 for(NSNumber *index in @[@1,@4,@5,@6,@7,@2,@3,@9,@0]){
  NSInteger i=index.integerValue;
  if(i==4||i==2||i==9)[tricks addItem:NSMenuItem.separatorItem];
  NSMenuItem *b=[tricks addItemWithTitle:options[i] action:@selector(trick:) keyEquivalent:@""];
  b.target=self;b.tag=i;
 }
}
