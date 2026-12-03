#include "../source/hoverboard_motion.h"
#include "../source/hoverboard_trail.h"
#include <cassert>
#include <cstdio>
int main(){
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  Hoverboard b;int walls=0,returns=0,recoveries=0;bool loop=false;
  for(int i=0;i<int(150/dt)&&!b.done;++i){
   int dir=b.travelDirection();float edge=b.lane==1?Hoverboard::gapEnd(b.lane):Hoverboard::gapStart(b.lane);
   float distance=dir*(edge-b.x);
   bool jump=b.returning?std::abs(b.x-Hoverboard::jumpMarker(b.lane))<90:distance>0&&distance<std::max(320.f,std::abs(b.vx)*.2f);
   float recovery=b.recovery;bool ret=b.returning;int lane=b.lane;
   b.tick(dt,dir,jump&&b.grounded);if(!ret&&b.returning)++walls;if(lane!=b.lane)++returns;if(b.recovery>recovery)++recoveries;loop=loop||b.looping;
   assert(std::isfinite(b.x)&&std::isfinite(b.feet));
  }
  printf("%d FPS done=%d lane=%d walls=%d returns=%d recoveries=%d loop=%d x=%.0f\n",int(1/dt+.5f),b.done,b.lane,walls,returns,recoveries,loop,b.x);
  assert(b.done&&returns==2&&walls==2&&recoveries==0&&loop);
  for(int l=0;l<2;++l){Hoverboard wall;wall.lane=l;wall.x=Hoverboard::springX(l)-wall.direction()*10;wall.feet=Hoverboard::ground(wall.x,l);wall.vx=wall.direction()*750;wall.tick(dt,wall.direction(),false);
   if(!wall.returning)wall.tick(dt,wall.direction(),false);
   assert(wall.returning&&wall.grounded&&wall.vy==0&&wall.lane==l);
   for(int i=0;i<int(1.3/dt);++i)wall.tick(dt,-wall.direction(),false);
   assert(wall.lane==l); // No jump: no automatic floor change.
  }
 }
 HoverTrail trail;
 for(int i=0;i<20;++i)trail.add(i*30,500-i*4,i*9,i*.03f,3,false);
 auto* sample=trail.atAge(.57f,.12f);assert(sample&&sample->x<570&&sample->y>424&&sample->rotation<171);
 trail.clear();assert(!trail.atAge(.57f,.04f));
 Hoverboard b;b.vx=750;for(int i=0;i<100;++i){b.clock=i*.17f;assert(b.frame(1)==9);}
 puts("Route, manual return jumps, loop, held poses and historical trail OK");
}
