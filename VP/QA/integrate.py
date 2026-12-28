from pathlib import Path
p=Path('Player.m')
s=p.read_text().replace('#include "Core.h"','#include "Core.h"\n#include "Cheats.h"\nstatic NSMenu *tricks;\nstatic bool perfect,backed;\nstatic unsigned speed=1;')
s=s.replace('paused?@"暂停":@""];','paused?@"暂停":@""];\n if(perfect)window.title=[window.title stringByAppendingString:@"　最高成长"];\n if(speed>1)window.title=[window.title stringByAppendingFormat:@"　%u×",speed];')
s=s.replace('@implementation Player\n','@implementation Player\n#include "Tricks.inc"\n')
s=s.replace('if(!swapDisc(n))','[self disableTricks];backed=false;\n if(!swapDisc(n))')
s=s.replace(' NSMenu *discs=menu', ' tricks=menu(@"金手指");[self createTricks];\n NSMenu *discs=menu')
s=s.replace('mask=buttons();queued=0;retro_run();','''mask=buttons();
 for(unsigned i=0;i<speed;i++){
  if(perfect){
   uint8_t *ram=retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
   if(gameReady(ram,retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM)))toggleGrowth(ram,true);
  }
  queued=0;retro_run();
 }
 if(speed>1)queued=0;''')
p.write_text(s)
