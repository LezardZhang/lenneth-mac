#import <GameController/GameController.h>

// Each PS action stores its physical source. Stick directions follow the D-pad.
static NSArray<NSNumber *> *padSources;
static NSString *const padKey=@"PSControllerV1";
static NSArray *defaultSources(void){
 return @[@0,@1,@2,@3,@4,@5,@6,@7,@8,@9,@10,@11,@12,@13];
}
static NSArray *sourceNames(void){
 static NSArray *names;
 if(!names)names=@[@"A · 下方",@"X · 左侧",@"View / −",@"Menu / +",
 @"方向 ↑",@"方向 ↓",@"方向 ←",@"方向 →",@"B · 右侧",@"Y · 上方",
 @"LB / L",@"RB / R",@"LT / ZL",@"RT / ZR",@"L3 左摇杆",@"R3 右摇杆"];
 return names;
}
static void loadPad(NSUserDefaults *prefs){
 NSArray *saved=[prefs arrayForKey:padKey];
 padSources=defaultSources();
 if(saved.count!=14||[NSSet setWithArray:saved].count!=14)return;
 for(id n in saved)if(![n isKindOfClass:NSNumber.class]||[n unsignedIntegerValue]>=sourceNames().count||
    ![n isEqual:@([n unsignedIntegerValue])])return;
 padSources=saved;
}
static unsigned physicalButtons(GCExtendedGamepad *g){
 unsigned v=0;
 #define BIT(i,b) if(g.b.isPressed)v|=1u<<i
 BIT(0,buttonA);BIT(1,buttonX);BIT(8,buttonB);BIT(9,buttonY);
 BIT(2,buttonOptions);BIT(3,buttonMenu);BIT(4,dpad.up);BIT(5,dpad.down);BIT(6,dpad.left);BIT(7,dpad.right);
 BIT(10,leftShoulder);BIT(11,rightShoulder);BIT(12,leftTrigger);BIT(13,rightTrigger);
 BIT(14,leftThumbstickButton);BIT(15,rightThumbstickButton);
 #undef BIT
 float x=g.leftThumbstick.xAxis.value,y=g.leftThumbstick.yAxis.value;
 if(x<-.45)v|=64;if(x>.45)v|=128;if(y<-.45)v|=32;if(y>.45)v|=16;
 return v;
}
static unsigned readPads(void){
 unsigned raw=0;
 for(GCController *c in GCController.controllers){
  GCExtendedGamepad *g=c.extendedGamepad;
  if(g)raw|=physicalButtons(g);
 }
 return raw;
}
static unsigned mapButtons(unsigned raw,NSArray<NSNumber*> *sources){
 unsigned result=0;
 if(raw)for(unsigned i=0;i<sources.count;i++)
  if(raw&(1u<<sources[i].unsignedIntValue))result|=1u<<i;
 return result;
}
static NSArray *presetSources(BOOL confirmA){
 NSMutableArray *a=[defaultSources() mutableCopy];
 if(confirmA)[a exchangeObjectAtIndex:0 withObjectAtIndex:8];
 return [a copy];
}
static NSInteger assignSource(NSMutableArray *draft, NSInteger action, NSNumber *source){
 NSUInteger other=[draft indexOfObject:source];
 if(other!=NSNotFound&&other!=action){
  [draft exchangeObjectAtIndex:action withObjectAtIndex:other];
  return other;
 }
 draft[action]=source;
 return -1;
}
