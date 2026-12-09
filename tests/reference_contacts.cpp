#include "../source/reference_enemies.h"
#include <cassert>
#include <cstdio>
float jumpHeight(float dt,bool hold){ReferenceMotion b;b.x=1300;b.feet=b.support(b.x,900,30);float start=b.feet,top=start;for(int i=0;i<int(1.6f/dt);++i){b.tick(dt,0,i==0,hold||i*dt<.06f);top=std::min(top,b.feet);}return start-top;}
int main(){for(float dt:{1.f/30,1.f/60,1.f/120}){
 // IMG_1312: both grassy approaches used to stop at x5712 / x5024.
 for(int dir:{-1,1})for(bool boosting:{false,true}){
  ReferenceMotion climb;climb.x=dir>0?5660:5040;climb.feet=climb.support(climb.x,dir>0?707:690,25);
  climb.vx=dir*(boosting?1250:375);climb.boost=boosting?2:0;
  const float goal=dir>0?5820:4860;
  for(int i=0;i<int(1.5f/dt)&&dir*(goal-climb.x)>0;++i){climb.tick(dt,dir,false);assert(climb.grounded);assert(dir*climb.vx>100);}
  assert(dir*(climb.x-goal)>=0);
 }
 ReferenceMotion slow;slow.x=1825;slow.feet=slow.support(1825,960,20);slow.vx=70;slow.enterRamp(0,70,0);bool returned=false;
 for(int i=0;i<int(3/dt);++i){slow.tick(dt,0,false);if(slow.rampId<0&&slow.vx<0&&slow.x<=1824){returned=true;break;}}assert(returned);
 for(bool held:{false,true}){ReferenceMotion fast;fast.x=1730;fast.feet=fast.support(1730,960,100);fast.vx=1250;fast.boost=2;bool launch=false;float top=960;
  for(int i=0;i<int(1/dt);++i){fast.tick(dt,1,false,held);top=std::min(top,fast.feet);if(fast.x>=1904&&!fast.grounded&&fast.vy<-700){launch=true;assert(fast.rotation<-40&&fast.rotation>-85);}}
  assert(launch&&top<750);
 }
 ReferenceMotion fall;fall.x=1880;fall.feet=880;fall.vy=300;fall.grounded=false;bool landed=false;
 for(int i=0;i<int(.5f/dt);++i){fall.tick(dt,0,false);if(fall.rampId>=0){landed=true;assert(fall.rampSpeed<0&&fall.rampSpeed>-140);break;}}assert(landed);
 ReferenceMotion step;step.x=2200;step.feet=step.support(step.x,868,10);step.vx=375;
 for(int i=0;i<int(.3f/dt);++i)step.tick(dt,1,false);
 assert(step.x<2240&&step.feet>855);
 for(int i=0;i<int(.7f/dt);++i)step.tick(dt,1,i==0,true);
 assert(step.x>2240);
 for(int si=0;si<ReferenceMotion::springCount;++si)for(bool held:{false,true}){ReferenceMotion spring;spring.x=ReferenceMotion::springs[si];float cap=ReferenceMotion::springCap(si);spring.feet=cap-30;spring.grounded=false;spring.vy=200;bool fired=false;
  for(int i=0;i<int(.2f/dt);++i){spring.tick(dt,0,false,held);if(spring.sprang){fired=true;assert(spring.vy<-500);break;}}assert(fired);
 }
 ReferenceMotion side;side.x=3770;side.feet=side.support(side.x,960,30);side.vx=700;bool turned=false;
 for(int i=0;i<int(.4f/dt);++i){side.tick(dt,1,false);if(side.turnTime>0){turned=true;assert(side.vx<0&&side.grounded&&side.vy==0&&side.feet>940);assert(side.frame(1)>=10&&side.frame(1)<=13);break;}}assert(turned);
 for(int dir:{-1,1}){ReferenceMotion loop;loop.x=dir>0?5320:5670;loop.feet=704;loop.vx=dir*700;loop.grounded=true;bool entered=false;
  for(int i=0;i<int(3/dt);++i){loop.tick(dt,dir,false);entered|=loop.pathId==0;if(loop.loopCount)break;}assert(entered&&loop.loopCount==1);
 }
 ReferenceMotion early;early.x=5290;early.feet=704;early.vx=1250;early.boost=2;bool earlyRecoil=false;
 for(int i=0;i<int(.4f/dt);++i){early.tick(dt,1,i==0,true);if(early.controlLock>0){earlyRecoil=true;assert(early.pathId<0&&early.vx<0);break;}}assert(earlyRecoil);
 ReferenceMotion wall;wall.x=5320;wall.feet=610;wall.vx=1250;wall.boost=2;wall.grounded=false;bool recoil=false;
 for(int i=0;i<int(.3f/dt);++i){wall.tick(dt,1,false);if(wall.controlLock>0){recoil=true;assert(wall.vx<0&&wall.pathId<0&&wall.x<5384);break;}}assert(recoil);
 ReferenceMotion rock;rock.x=5370;rock.feet=rock.support(5370,827,20);rock.vx=1250;rock.boost=2;
 for(int i=0;i<int(.4f/dt);++i)rock.tick(dt,1,false);
 assert(rock.x<=ReferenceMotion::rocks[0].x-8&&rock.feet<900);
 float shortJump=jumpHeight(dt,false),highJump=jumpHeight(dt,true);printf("%.0f FPS jump short %.1f / held %.1f\n",1/dt,shortJump,highJump);assert(highJump>shortJump+45);
 ReferenceMotion stable;stable.x=1300;stable.feet=stable.support(1300,900,20);float prior=stable.rotation;
 for(int i=0;i<int(.6f/dt);++i){stable.tick(dt,1,false);assert(std::abs(stable.rotation-prior)<=100*dt+.01f);prior=stable.rotation;}
 stable.vx=0;stable.heldPose=9;float wheel=stable.wheelAngle;stable.tick(dt,0,false);assert(stable.frame(0)==1&&stable.wheelAngle!=wheel);
}
 ReferenceEnemies patrols;ReferenceMotion distant;distant.x=24;
 for(int i=0;i<600;++i){patrols.update(1.f/60,distant,24,965);for(auto& c:patrols.crabs){assert(c.y>=0);assert(std::abs(c.x-c.home)<=46);assert(std::abs(distant.support(c.x,c.y,10)-c.y)<.1f);}}
 assert(sizeof(patrols.crabs)/sizeof(patrols.crabs[0])==11);
 ReferenceEnemies::throwFront=true;ReferenceEnemies e;auto& c=e.crabs[0];ReferenceMotion b;b.x=c.x;b.feet=c.y-18;b.vy=150;b.grounded=false;e.update(.016f,b,c.x,c.y-30);assert(c.state==1&&b.vy<0&&e.pop);
 for(int i=0;i<2;++i){c.state=0;c.x=c.home=1510;c.y=b.support(1510,900,100);b.x=1530;b.feet=c.y;b.vx=1250;b.boost=1;b.pathId=-1;e.update(.016f,b,1480,c.y);assert(c.state==2&&e.scream&&b.vx==1250);assert(c.front==(i==0));c.age=.5f;assert(i==0?e.scale(c)>1:e.scale(c)<1);}
 ReferenceEnemies hit;auto& enemy=hit.crabs[0];b.x=enemy.x-10;b.feet=enemy.y;b.vy=0;b.boost=0;b.vx=200;hit.update(.016,b,b.x-5,enemy.y);assert(hit.hurt>0&&b.vx<0&&enemy.state==0);
 // Damage uses the brake pose while recoil wins over input in either direction.
 for(float dt:{1.f/30,1.f/60,1.f/120})for(int facing:{-1,1}){
  ReferenceEnemies damage;auto& crab=damage.crabs[0];ReferenceMotion rider;
  rider.x=crab.x-facing*10;rider.feet=crab.y;rider.facing=facing;rider.vx=facing*200;
  damage.update(dt,rider,rider.x-facing*5,rider.feet);
  assert(rider.frame(facing)==5&&rider.facing==facing&&rider.vx*facing<0&&damage.flash>0);
  float start=rider.x;
  for(int i=0;i<int(.20f/dt);++i){float ox=rider.x,oy=rider.feet;rider.tick(dt,facing,false);damage.update(dt,rider,ox,oy);assert(rider.frame(facing)==5&&rider.facing==facing);}
  assert((rider.x-start)*facing<-35&&damage.flash==0&&damage.hurt>0);
  for(int i=0;i<int(.25f/dt);++i)rider.tick(dt,facing,false);
  assert(rider.damageTime==0&&rider.frame(facing)!=5);
 }
 puts("Ramp momentum/rollback/landing; steps; springs; loop opening/recoil/reverse; rock; variable jump; stable pose; crab interactions OK");
}
