#include "../source/reference_enemies.h"
#include "../source/reference_collectibles.h"
#include <cassert>
#include <cstdio>
bool jumpFor(const ReferenceMotion& b,float direction=1){
 float ahead=b.x+direction*std::max(70.f,std::abs(b.vx)*.16f),f=ReferenceMotion::nearFloor(ahead,b.feet,300);
 bool jump=b.grounded&&(f<0||ReferenceMotion::nearFloor(b.x+direction*12,b.feet,300)<b.feet-14||(std::abs(b.vx)<10&&b.clock>1));
 for(int p=0;p<4;++p){const auto& pts=ReferenceMotion::path(p);auto n=direction>0?pts.front():pts.back();if((n.x-b.x)*direction>0&&(n.x-b.x)*direction<180&&std::abs(b.feet-n.y)<50)jump=false;}
 return jump;
}
int main(){
 // Palm canopy, trunk and flower in the reported screenshots must not support Laura.
 assert(ReferenceMotion::nearFloor(1576,740,80)<0);
 assert(ReferenceMotion::nearFloor(1808,930,20)<0);
 for(float spring:ReferenceMotion::springs)assert(spring<5200||spring>5700);
 for(int c=0;c<1280;++c)assert(referenceFloors[c][0]>0);
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  ReferenceMotion b;ReferenceEnemies enemies;ReferenceCollectibles coins;int resets=0;bool returningForCoins=false;
  for(int i=0;i<int(150/dt)&&!b.done;++i){float before=b.recovery,oldX=b.x,oldFeet=b.feet;if(b.x>9900&&b.coins<ReferenceMotion::requiredCoins)returningForCoins=true;
   if(b.coins>=ReferenceMotion::requiredCoins)returningForCoins=false;
   float axis=returningForCoins?-1.f:1.f;bool jump=jumpFor(b,axis);
   for(const auto& crab:enemies.crabs)if(crab.state==0&&b.grounded&&b.boost==0&&(crab.x-b.x)*axis>0&&(crab.x-b.x)*axis<100&&std::abs(crab.y-b.feet)<30)jump=true;
   b.tick(dt,axis,jump);coins.update(dt,b,oldX,oldFeet);enemies.update(dt,b,oldX,oldFeet);if(enemies.hit)coins.scatter(b);if(b.recovery>before)++resets;assert(std::isfinite(b.x)&&std::isfinite(b.feet)&&b.feet<=ReferenceMotion::height);}
  printf("%d FPS route done=%d resets=%d x=%.0f coins=%d time=%.1fs\n",int(1/dt+.5f),b.done,resets,b.x,b.coins,b.clock);assert(b.done&&resets==0);
  for(int id=0;id<4;++id){ReferenceMotion ride;auto start=ReferenceMotion::path(id).front();ride.x=start.x-4;ride.feet=start.y;ride.vx=500;ride.grounded=false;ride.vy=0;
   bool entered=false;for(int i=0;i<int(5/dt);++i){ride.tick(dt,1,false);entered|=ride.pathId==id;if(entered&&ride.pathId<0)break;}
   assert(entered&&ride.pathId<0);auto end=ReferenceMotion::path(id).back();assert(std::abs(ride.x-end.x)<20&&std::abs(ride.feet-end.y)<40);
  }
  // Quarter pipe at x1824..1912 must support a boost and a jump into its rising face.
  for(bool jump:{false,true}){ReferenceMotion ramp;ramp.x=1730;ramp.feet=ramp.support(ramp.x,960,100);ramp.vx=1250;ramp.boost=2;
   for(int i=0;i<int(1/dt)&&ramp.x<2000;++i){ramp.tick(dt,1,jump&&i==1);float y=ramp.support(ramp.x,930,150);assert(y<0||ramp.feet<=y+4);}
   assert(ramp.x>=2000);
  }
  for(int bridge=0;bridge<2;++bridge){ReferenceMotion walk;walk.x=ReferenceMotion::bridgeStart[bridge]-30;walk.feet=walk.support(walk.x,900,200);walk.vx=1000;walk.boost=1;
   for(int i=0;i<int(1/dt)&&walk.x<ReferenceMotion::bridgeEnd[bridge]+30;++i){walk.tick(dt,1,false);assert(walk.grounded&&walk.recovery==0);}
   assert(walk.x>ReferenceMotion::bridgeEnd[bridge]);
  }
 }
 ReferenceMotion bridge;bridge.x=1184;bridge.feet=bridge.support(1184,900,100);
 for(int i=0;i<120;++i)bridge.tick(1.f/120,0,false);
 assert(bridge.bridgeDip[0][13]>5&&bridge.bridgeDip[0][0]==0&&bridge.bridgeDip[0][26]==0);
 bridge.x=1400;bridge.feet=bridge.support(1400,900,100);
 for(int i=0;i<480;++i)bridge.tick(1.f/120,0,false);
 assert(bridge.bridgeDip[0][13]<.1f);
 puts("Foliage, ramps, loop contact, curved passages, bridge contact/sag/recovery and no-fall route OK");
}
