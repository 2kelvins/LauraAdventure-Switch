#include "../source/reference_motion.h"
#include <cassert>
#include <cstdio>
bool jumpFor(const ReferenceMotion& b){
 float ahead=b.x+std::max(70.f,std::abs(b.vx)*.16f),f=ReferenceMotion::nearFloor(ahead,b.feet,300);
 bool jump=b.grounded&&(f<0||ReferenceMotion::nearFloor(b.x+12,b.feet,300)<b.feet-14||(std::abs(b.vx)<10&&b.clock>1));
 for(int p=0;p<5;++p){auto n=ReferenceMotion::path(p).front();if(n.x-b.x>0&&n.x-b.x<180&&std::abs(b.feet-n.y)<50)jump=false;}
 return jump;
}
int main(){for(float dt:{1.f/30,1.f/60,1.f/120}){
 ReferenceMotion b;int resets=0;
 for(int i=0;i<int(90/dt)&&!b.done;++i){float before=b.recovery;b.tick(dt,1,jumpFor(b));if(b.recovery>before)++resets;assert(std::isfinite(b.x)&&std::isfinite(b.feet));}
 printf("%d FPS done=%d curves=%d resets=%d x=%.0f\n",int(1/dt+.5f),b.done,b.curveCount,resets,b.x);assert(b.done&&resets<=3);
 for(int id=0;id<5;++id){ReferenceMotion ride;auto start=ReferenceMotion::path(id).front();ride.x=start.x-4;ride.feet=start.y;ride.vx=500;ride.grounded=false;ride.vy=0;
  bool entered=false;for(int i=0;i<int(5/dt);++i){ride.tick(dt,1,false);entered|=ride.pathId==id;if(entered&&ride.pathId<0)break;}
  assert(entered&&ride.pathId<0);auto end=ReferenceMotion::path(id).back();assert(std::abs(ride.x-end.x)<20&&std::abs(ride.feet-end.y)<40);
 }
 ReferenceMotion fall;fall.checkpointX=1500;fall.checkpointY=ReferenceMotion::nearFloor(1500,900,80);fall.x=2650;fall.feet=1400;fall.grounded=false;fall.tick(dt,0,false);assert(fall.recovery>0&&fall.x>=1490&&fall.x<=1510);
 }
 puts("Reference map route, loop, three curved passages and checkpoint recovery OK");}
