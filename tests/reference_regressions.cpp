#include "../source/reference_collectibles.h"
#include "../source/reference_enemies.h"
#include "../source/dev_stage_menu.h"
#include <cassert>
#include <cstdio>
#include <set>
int main(){
 DevStageMenu menu;assert(menu.update(false,false,false,false,true)==-1&&menu.open);
 assert(menu.update(false,true,false,false,false)==-1&&menu.choice==1);
 assert(menu.update(false,false,true,false,false)==1&&!menu.open);
 menu.update(false,false,false,false,true);menu.update(false,false,false,true,false);assert(!menu.open);
 for(int selected=0;selected<4;++selected){menu.choice=selected;menu.open=true;assert(menu.update(false,false,true,false,false)==selected);}
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  // Traverse adjacent S paths on the FIRST approach, carrying the real exit cooldown.
  for(int direction:{-1,1})for(bool boosted:{false,true}){
   ReferenceMotion chain;int first=direction>0?1:2,second=direction>0?2:1;
   auto opening=direction>0?chain.path(first).front():chain.path(first).back();
   chain.x=opening.x-direction*24;chain.feet=chain.support(chain.x,opening.y,20);assert(chain.feet>=0);
   chain.vx=direction*(boosted?1250:285);chain.boost=boosted?2:0;bool enteredFirst=false,enteredSecond=false,scopedCooldown=false;
   for(int i=0;i<int(5/dt)&&chain.curveCount<2;++i){chain.tick(dt,direction,false);enteredFirst|=chain.pathId==first;
    if(chain.cooldownPath==first&&chain.pathCooldown>0){assert(!chain.canEnterPath(first)&&chain.canEnterPath(second));scopedCooldown=true;}
    enteredSecond|=chain.pathId==second;
   }
   assert(enteredFirst&&enteredSecond&&scopedCooldown&&chain.curveCount==2);
  }
  // Exact reported failure: a short jump beside the x3072 ledge fell to y1256.
  for(int start:{3020,3040,3050}){ReferenceMotion b;b.x=start;b.feet=b.support(start,786,30);b.vx=285;
   for(int i=0;i<int(1.5f/dt);++i){b.tick(dt,1,i==0,i*dt<.08f);assert(b.feet<790&&b.x<3072);}
   assert(b.grounded&&b.x<=3063.1f);
   // A held jump clears the same wall; ordinary walls are not auto-climbed.
   bool cleared=false;for(int i=0;i<int(1/dt);++i){b.tick(dt,1,i==0,true);cleared|=b.x>3080&&b.feet<712;}assert(cleared);
  }
  ReferenceMotion flight;flight.x=8000;flight.feet=900;flight.vx=285;std::set<int> airFrames;
  for(int i=0;i<int(.7f/dt);++i){flight.tick(dt,1,i==0,true);if(!flight.grounded)airFrames.insert(flight.frame(1));}assert(airFrames.size()==1);
  ReferenceMotion rider;ReferenceCollectibles coins;rider.x=coins.coins[0].x;rider.feet=coins.coins[0].y+17;coins.update(dt,rider,rider.x,rider.feet);assert(rider.coins==1);
  int origin=coins.held[0];coins.scatter(rider);assert(rider.coins==0&&coins.loose.size()==1);
  // Cannot instantly recollect the burst; expiration restores its source coin.
  coins.update(dt,rider,rider.x,rider.feet);assert(rider.coins==0);
  rider.x=100;for(int i=0;i<int(5/dt);++i)coins.update(dt,rider,rider.x,rider.feet);
  assert(coins.loose.empty()&&!coins.coins[origin].taken);
  rider.coins=16;coins.scatter(rider);assert(rider.coins==0&&coins.loose.size()==16);
  bool left=false,right=false,up=false,down=false;for(auto c:coins.loose){left|=c.vx<0;right|=c.vx>0;up|=c.vy<0;down|=c.vy>0;}assert(left&&right&&up&&down);
  auto& recovered=coins.loose[0];recovered.age=.5f;recovered.x=rider.x;recovered.y=rider.feet-17;recovered.vx=recovered.vy=0;
  coins.update(dt,rider,rider.x,rider.feet);assert(rider.coins==1);
  ReferenceEnemies enemies;auto& bee=enemies.bees[0];ReferenceMotion b;b.x=bee.x;b.feet=bee.y-10;b.vx=1250;b.boost=2;
  enemies.update(dt,b,b.x-3,b.feet);assert(bee.state==3&&enemies.pop&&!enemies.scream&&b.vx==1250);
  float bx=bee.x,by=bee.y;for(int i=0;i<int(1/dt);++i)enemies.update(dt,b,b.x,b.feet);assert(bee.x==bx&&bee.y==by&&bee.age>.45f);
  ReferenceMotion end;end.x=10040;end.feet=end.support(end.x,1219,30);end.coins=ReferenceMotion::requiredCoins;end.tick(dt,0,false);assert(end.finishing&&!end.done);
  for(int i=0;i<int(2/dt)&&!end.done;++i){float x=end.x;end.tick(dt,-1,true);assert(end.x>x);if(end.x<=ReferenceMotion::world+70)assert(!end.done);}
  assert(end.done&&end.x>ReferenceMotion::world+70);
  printf("%.0f FPS ledge regression, stable air pose, coin loss/recovery/expiry, bee pop and finish exit OK\n",1/dt);
 }
 puts("Dev stage selection: four stages, open/confirm/cancel OK");
}
