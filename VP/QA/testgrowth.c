#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include "../Cheats.h"
static uint8_t ram[2097152],original[2097152];
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(ram,sizeof ram,1,f));fclose(f);
 assert(gameReady(ram,sizeof ram));memcpy(original,ram,sizeof ram);
 int mask=toggleGrowth(ram,1);printf("activated %d\n",mask);
 assert(mask==atoi(argv[2]));
 f=fopen(argv[3],"wb");fwrite(ram,sizeof ram,1,f);fclose(f);
 toggleGrowth(ram,0);assert(!memcmp(original,ram,sizeof ram));
}
