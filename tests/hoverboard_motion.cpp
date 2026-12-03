#include "../source/hoverboard_motion.h"
#include <cassert>
#include <cstdio>
int main(){
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  Hoverboard b;bool visited[3]={true,false,false};int springs=0, boosts=0, recoveries=0;
  for(int i=0;i<int(90/dt)&&!b.done;++i){
   int dir=b.direction();float edge=b.lane==1?Hoverboard::gapEnd(b.lane):Hoverboard::gapStart(b.lane);
   float distance=dir*(edge-b.x);
   bool jump=b.grounded&&distance>0&&distance<std::max(320.f,std::abs(b.vx)*.2f);
   float recovery=b.recovery;
   b.tick(dt,float(dir),jump);if(b.boosted)++boosts;if(b.recovery>recovery)++recoveries;visited[b.lane]=true;if(b.sprang)++springs;
   assert(std::isfinite(b.x)&&std::isfinite(b.feet));
  }
  std::printf("%d FPS: done=%d lane=%d springs=%d x=%.1f\n",int(1/dt+.5f),b.done,b.lane,springs,b.x);
  assert(b.done&&visited[1]&&visited[2]&&springs==2&&boosts>=3&&recoveries==0);
  for(int l=0;l<3;++l){Hoverboard fall;fall.lane=l;fall.x=(Hoverboard::gapStart(l)+Hoverboard::gapEnd(l))*.5f;fall.feet=Hoverboard::base(l)+260;fall.grounded=false;fall.tick(dt,0,false);assert(fall.grounded&&fall.lane==l&&fall.recovery>0);}
 }
 Hoverboard b;b.vx=750;for(int i=0;i<100;++i){b.clock=i*.17f;assert(b.frame(1)==9);}b.fast=true;assert(b.frame(1)==3);assert(b.frame(-1)==5);b.vx=0;assert(b.frame(0)==1);
 // Wall spring must reverse direction immediately and land on the next lane.
 for(int l=0;l<2;++l){Hoverboard wall;wall.lane=l;wall.x=Hoverboard::springX(l)-wall.direction()*10;wall.feet=Hoverboard::base(l);wall.vx=wall.direction()*2500;
  int oldDir=wall.direction();wall.tick(1.f/60,oldDir,false);
  assert(wall.sprang&&wall.vx*oldDir<0&&wall.vy<0&&!wall.grounded);
  for(int i=0;i<180&&wall.transfer>0;++i)wall.tick(1.f/60,oldDir,false);
  assert(wall.lane==l+1&&wall.grounded&&wall.recovery==0);
  wall.tick(1.f/60,oldDir,false);assert(wall.vx*oldDir<0); // held input cannot undo bounce
 }
 assert(Hoverboard::boostSpeed>3*Hoverboard::normalSpeed);
 puts("S route, wall bounces, recovery, held poses: OK");
}
