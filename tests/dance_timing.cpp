#include <algorithm>
#include <cmath>
#include <cassert>
#include <cstdio>
#include "../source/dance_game.h"
int main(){
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  DanceGame d;d.active=true;d.transition=1.1f;
  d.update(dt,1,0);assert(d.streak==0);
  d.update(dt,1u<<d.lane(),d.due());assert(d.streak==1&&d.frame()<2);
  d.update(dt,1u<<d.lane(),d.due()+.1f);assert(d.streak==2&&d.frame()==3);
  d.update(dt,15,d.time+.01f);assert(d.streak==0&&d.frame()==2);
  d.update(.5f,0,d.time+.01f);assert(d.frame()<2);
  for(int i=0;i<23;++i)d.update(dt,1u<<d.lane(),d.due());
  assert(!d.won&&d.frame()==24);
  for(int i=0;i<90;++i)d.update(dt,0,d.time+dt);
  assert(d.won&&d.frame()>=25&&d.frame()<=26);
  DanceGame late;late.active=true;late.transition=2;
  late.update(dt,1u<<late.lane(),late.due()+.19f);assert(late.streak==0&&!late.won);
  late.update(dt,0,120);assert(!late.won&&late.next>100);
 }
 puts("Dance timing: 30/60/120 FPS, countdown, second hit, wrong/multi key, late notes, recovery, final pose and victory OK");
}
