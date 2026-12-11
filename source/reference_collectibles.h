#pragma once
#include "reference_motion.h"
// Gold coins use rows on safe straights and arcs over jumps, never hidden in foliage.
struct ReferenceCollectibles {
 struct Coin{float x,y;bool taken=false;float sparkle=0;};
 struct Loose{float x,y,vx,vy,age=0;int origin=-1;bool active=true;};
 std::vector<Coin> coins;std::vector<int> held;std::vector<Loose> loose;bool collected=false;
 void scatter(ReferenceMotion& b){
  int count=b.coins;b.coins=0;
  for(int i=0;i<count;++i){float a=2*ReferenceMotion::pi*i/std::max(1,count),speed=180+(i%2)*75;
   loose.push_back({b.x,b.feet-18,std::cos(a)*speed,std::sin(a)*speed-100,0,i<int(held.size())?held[i]:-1,true});
  }held.clear();
 }
 ReferenceCollectibles(){
  for(auto row:{ReferenceMotion::Point{220,965},{560,970},{1370,900},{2090,890},
                {2880,707},{3250,707},{4070,962},{4480,640},{4920,704},
                {5740,640},{6410,896},{7410,1216},{7780,1216},{8340,1216},
                {8970,1216},{9660,1216}}){
   for(int i=0;i<5;++i){float x=row.x+i*30,y=ReferenceMotion::nearFloor(x,row.y,90);
    if(y>=0)coins.push_back({x,y-24,false,0});}
  }
  for(auto arc:{ReferenceMotion::Point{2280,790},{3700,880},{4700,640}})
   for(int i=0;i<7;++i){float x=arc.x+i*27,floor=ReferenceMotion::nearFloor(x,arc.y,180);
    if(floor>=0)coins.push_back({x,floor-25-48*std::sin(i*ReferenceMotion::pi/6),false,0});}
 }
 void update(float dt,ReferenceMotion& b,float oldX,float oldFeet){
  collected=false;
  for(size_t index=0;index<coins.size();++index){auto& c=coins[index];c.sparkle=std::max(0.f,c.sparkle-dt);if(c.taken||b.done||b.finishing)continue;
   // Swept body-center contact prevents tunnelling through coins at boost speed.
   float ax=oldX,ay=oldFeet-b.bodyHeight()*.5f,dx=b.x-ax,dy=b.feet-b.bodyHeight()*.5f-ay;
   float length=dx*dx+dy*dy,t=length>0?std::clamp(((c.x-ax)*dx+(c.y-ay)*dy)/length,0.f,1.f):0;
   float xx=c.x-(ax+dx*t),yy=c.y-(ay+dy*t);
   if(xx*xx/(18*18)+yy*yy/(24*24)<=1){c.taken=true;c.sparkle=.32f;++b.coins;held.push_back(int(index));collected=true;}
  }
  for(auto& c:loose){if(!c.active)continue;c.age+=dt;
   if(c.age>=4.5f){c.active=false;
    // Return unrecovered coins to their original positions, keeping the goal reachable.
    if(c.origin>=0){coins[c.origin].taken=false;coins[c.origin].sparkle=0;}continue;
   }
   int steps=std::max(1,int(std::ceil(dt*120)));float step=dt/steps;
   for(int i=0;i<steps;++i){float oldY=c.y;c.x=std::clamp(c.x+c.vx*step,24.f,ReferenceMotion::world-24);c.y+=c.vy*step;c.vy+=650*step;
    if(c.vy>0){for(int k=0;k<referenceFloors[ReferenceMotion::column(c.x)][0];++k){float floor=b.surface(c.x,k)-5;if(oldY<=floor&&c.y>=floor){c.y=floor;c.vy=-std::abs(c.vy)*.48f;c.vx*=.76f;break;}}}
   }
   if(c.age>.4f&&!b.finishing&&!b.done&&std::abs(c.x-b.x)<19&&std::abs(c.y-(b.feet-b.bodyHeight()*.5f))<25){c.active=false;++b.coins;held.push_back(c.origin);collected=true;}
  }
  loose.erase(std::remove_if(loose.begin(),loose.end(),[](const Loose& c){return !c.active;}),loose.end());

 }
};
