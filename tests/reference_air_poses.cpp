#include "../source/reference_motion.h"
#include <cassert>
#include <cstdio>
#include <set>
int main(){for(float dt:{1.f/30,1.f/60,1.f/120}){
 ReferenceMotion flight;flight.x=8000;flight.feet=400;flight.vx=1250;flight.boost=2;
 float top=400,elapsed=0;bool returned=false;
 for(int i=0;i<int(2/dt);++i){float prior=flight.vx;flight.tick(dt,1,i==0,true);elapsed+=dt;top=std::min(top,flight.feet);assert(flight.vx<=prior+.01f);
  if(flight.feet>=400&&flight.vy>0){returned=true;break;}}
 assert(returned&&400-top>90&&400-top<105&&flight.x-8000<1000&&flight.x-8000>850);
 printf("%.0f FPS: boosted jump %.1f distance, %.1f height, %.3f seconds\n",1/dt,flight.x-8000,400-top,elapsed);
 for(int direction:{-1,1}){
  ReferenceMotion b;b.x=8000;b.feet=b.support(b.x,1219,20);b.vx=direction*375;b.facing=direction;
  bool braked=false;std::set<int> turnFrames;
  for(int i=0;i<int(1/dt);++i){b.tick(dt,-direction,false);int f=b.frame(-direction);braked|=f==4||f==5;if(f>=10){turnFrames.insert(f);assert(!b.spriteFlip(f));}}
  assert(braked&&turnFrames.size()==4&&b.facing==-direction&&b.vx*direction<0);
  for(int i=0;i<int(2/dt);++i)b.tick(dt,0,false);
  assert(b.vx==0&&b.frame(0)==1);float wheels=b.wheelAngle;b.tick(dt,0,false);assert(b.frame(0)==1&&b.wheelAngle!=wheels);
 }
 // A spring belongs to one floor, not every surface at the same map X.
 ReferenceMotion upper;upper.x=3504;upper.feet=upper.support(3504,672,12);upper.tick(dt,0,false);assert(!upper.sprang&&upper.grounded);
 ReferenceMotion ground;ground.x=1460;ground.feet=ground.support(1460,900,20);ground.vx=100;ground.tick(dt,1,false);assert(ground.boost>0&&ground.vx>=1249);
}
 puts("Air momentum, upright idle, braking, bidirectional unmirrored turns, spring layer and ground boost OK");}
