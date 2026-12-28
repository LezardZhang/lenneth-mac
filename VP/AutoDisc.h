#pragma once
#include "PromptSamples.inc"

// Each row checks the opposite disc prompt in the current language.
// Use the lettering (20 samples) and number (12), ignoring the artwork.
static bool showsDiscPrompt(unsigned current){
 if(current>=4||width!=512||height!=480)return false;
 unsigned letters=0,number=0;
 for(unsigned i=0;i<32;i++){
  const typeof(promptSamples[0][0])*p=&promptSamples[current][i];
  if((pixels[p->y*width+p->x]&0xffffffu)!=p->rgb)continue;
  if(i<20)letters++;else number++;
 }
 return letters>=17&&number>=10;
}

static int requestedDisc(void){
 static unsigned matches,previous=4;
 unsigned current=tray.get_image_index();
 if(previous!=current){previous=current;matches=0;}
 if(tray.get_eject_state()||!showsDiscPrompt(current)){
  matches=0;return -1;
 }
 // The game requests a disc after confirming a save or finishing chapter 4.
 // Never act on menu highlights or retry a failed backup on every frame.
 if(matches>=30)return -1;
 return ++matches==30?(int)(current^1u):-1;
}
