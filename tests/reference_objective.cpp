#include "../source/reference_collectibles.h"
#include "../source/reference_enemies.h"
#include <cassert>
#include <cstdio>
#include <set>
int main(){for(float dt:{1.f/30,1.f/60,1.f/120}){
 ReferenceMotion start;start.x=8000;start.feet=start.support(start.x,1219,30);
 float firstSpeed=0;
 for(int i=0;i<int(1/dt);++i){start.tick(dt,1,false);if(i==int(.1f/dt))firstSpeed=start.vx;assert(start.vx<=285.01f);}
 assert(firstSpeed>20&&firstSpeed<65&&start.vx==285);
 std::set<int> idle;start.vx=0;for(int i=0;i<int(1.1f/dt);++i){start.tick(dt,0,false);idle.insert(start.frame(0));}assert(idle==std::set<int>({0,1}));
 start.tick(dt,0,false,true,true);assert(start.crouch&&start.bodyHeight()==24&&start.frame(0)==14);
 // All S openings must accept a slow approach from either side before sampled terrain blocks it.
 for(int id=1;id<4;++id)for(int direction:{-1,1}){
  ReferenceMotion b;const auto& p=b.path(id);auto entry=direction>0?p.front():p.back();b.x=entry.x-direction*60;b.feet=b.support(b.x,entry.y,40);if(b.feet<0){b.x=entry.x-direction*4;b.feet=entry.y;b.grounded=false;}b.vx=direction*40;b.facing=direction;
  bool entered=false;for(int i=0;i<int(5/dt);++i){b.tick(dt,direction,false);if(b.pathId==id){entered=true;assert(b.crouch&&b.frame(direction)==14&&b.bodyHeight()==24);}if(entered&&b.pathId<0)break;}
  if(!entered)printf("STUCK S %d dir %d x %.1f y %.1f\n",id,direction,b.x,b.feet);
  assert(entered&&b.pathId<0);auto exit=direction>0?p.back():p.front();assert(std::abs(b.x-exit.x)<20);
 }
 ReferenceEnemies patrol;ReferenceMotion far;far.x=50;
 for(int i=0;i<int(5/dt);++i){patrol.update(dt,far,far.x,far.feet);for(const auto& bee:patrol.bees)assert(bee.y>0&&std::abs(bee.x-bee.home)<66&&std::abs(bee.y-bee.baseY)<=5.1f);}
 ReferenceCollectibles items;assert(items.coins.size()>60);
 for(auto& coin:items.coins){assert(coin.x>0&&coin.y>0&&coin.x<ReferenceMotion::world);}
 ReferenceMotion collector;auto c=items.coins.front();collector.x=c.x+25;collector.feet=c.y+17;
 items.update(dt,collector,c.x-25,collector.feet);assert(collector.coins>=1&&items.collected);int amount=collector.coins;items.update(dt,collector,collector.x,collector.feet);assert(collector.coins==amount);
 for(int count:{0,10,19,20,25}){ReferenceMotion finish;finish.x=10040;finish.feet=finish.support(finish.x,1219,60);finish.coins=count;finish.tick(dt,0,false);assert(finish.finishing==(count>=ReferenceMotion::requiredCoins)&&!finish.done);for(int i=0;i<int(2/dt);++i)finish.tick(dt,-1,true);assert(finish.done==(count>=ReferenceMotion::requiredCoins));}
 // Airborne enemies share stomp, non-boost knockback, invulnerability and alternating throw depth.
 for(int mode=0;mode<3;++mode){ReferenceEnemies e;auto& bee=e.bees[0];ReferenceMotion b;b.x=bee.x-2;b.feet=bee.y-(mode==0?10:5);b.grounded=false;b.vy=mode==0?150:0;b.vx=mode==2?1250:50;b.boost=mode==2?2:0;
  e.update(dt,b,b.x-2,mode==0?bee.y-27:b.feet);
  assert(mode==0?(bee.state==3&&b.vy<0&&e.pop):mode==1?(e.hit&&e.flash>0&&b.frame(1)==5&&b.vx<0):(bee.state==3&&b.vx==1250&&e.pop));
  if(mode==1){e.update(dt,b,b.x,b.feet);assert(!e.hit);}
 }
 // Input buffered just before landing launches on contact, and ledge grace is manual-only.
 ReferenceMotion buffered;buffered.x=8000;float ground=buffered.support(8000,1219,30);buffered.feet=ground-5;buffered.grounded=false;buffered.vy=150;
 bool launched=false;for(int i=0;i<int(.2f/dt);++i){buffered.tick(dt,0,i==0,true);launched|=buffered.jumped;}assert(launched&&buffered.manualJump);
 ReferenceMotion grace;grace.x=8000;grace.feet=900;grace.grounded=false;grace.coyote=.06f;grace.tick(dt,1,true,true);assert(grace.jumped&&grace.manualJump&&grace.vy<0);
 ReferenceMotion external=grace;external.manualJump=false;external.vy=-620;external.launchLock=.12f;external.coyote=0;external.tick(dt,1,true,false);assert(!external.manualJump&&external.vy<-500);
 printf("%.0f FPS acceleration, idle, crouch, bidirectional S tunnels, coins/goal, bees, jump buffer OK\n",1/dt);
}}
