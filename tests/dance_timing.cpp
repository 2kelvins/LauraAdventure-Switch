#include <algorithm>
#include <cmath>
#include <cassert>
#include <cstdio>
#include "../source/dance_game.h"
int main(){
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  DanceGame d;d.active=true;d.transition=1.1f;
  d.update(dt,1u<<d.lane(),d.due());assert(d.hits==1&&!d.dancing);
  d.update(dt,1u<<d.lane(),d.due());assert(d.dancing&&d.frame()==3);
  for(int i=0;i<int(.35f/dt);++i)d.update(dt,0,d.time+dt);
  assert(d.frame()>3&&d.hits==2); // Animation advances without any input.
  d.update(dt,15,d.time);assert(d.frame()==2&&!d.dancing&&d.hits==2);
  d.update(.5f,0,d.time);assert(d.frame()<2);
  d.update(dt,1u<<d.lane(),d.due());assert(!d.dancing);
  d.update(dt,1u<<d.lane(),d.due());assert(d.dancing&&d.frame()==3);
  while(!d.won)d.update(dt,1u<<d.lane(),d.due());
  assert(d.hits==DanceGame::targetHits);
  for(int i=0;i<400;++i){d.update(dt,0,d.time);assert(d.frame()==(d.celebrationLift()>0?26:25));}
 }
 puts("Dance: independent animation, cumulative hits, two-hit restart, victory sprite held throughout jump: OK");
}
