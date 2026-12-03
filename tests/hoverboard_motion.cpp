#include "../source/hoverboard_motion.h"
#include <cassert>
#include <cstdio>
int main(){
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  Hoverboard b;bool visited[3]={true,false,false};int springs=0;
  for(int i=0;i<int(90/dt)&&!b.done;++i){
   int dir=b.direction();float edge=b.lane==0?1640:b.lane==1?2140:1660;
   float distance=dir*(edge-b.x);
   bool jump=b.grounded&&distance>0&&distance<320;
   b.tick(dt,float(dir),jump);visited[b.lane]=true;if(b.sprang)++springs;
   assert(std::isfinite(b.x)&&std::isfinite(b.feet));
  }
  std::printf("%d FPS: done=%d lane=%d springs=%d x=%.1f\n",int(1/dt+.5f),b.done,b.lane,springs,b.x);
  assert(b.done&&visited[1]&&visited[2]&&springs==2);
  for(int l=0;l<3;++l){Hoverboard fall;fall.lane=l;fall.x=l==1?2030:1740;fall.feet=Hoverboard::base(l)+260;fall.grounded=false;fall.tick(dt,0,false);assert(fall.grounded&&fall.lane==l&&fall.recovery>0);}
 }
 Hoverboard b;b.vx=750;for(int i=0;i<100;++i){b.clock=i*.17f;assert(b.frame(1)==9);}b.fast=true;assert(b.frame(1)==3);assert(b.frame(-1)==5);b.vx=0;assert(b.frame(0)==1);
 puts("S route, recovery, held poses: OK");
}
