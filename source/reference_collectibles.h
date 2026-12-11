#pragma once
#include "reference_motion.h"
// Gold coins use rows on safe straights and arcs over jumps, never hidden in foliage.
struct ReferenceCollectibles {
 struct Coin{float x,y;bool taken=false;float sparkle=0;};
 std::vector<Coin> coins;bool collected=false;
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
  for(auto& c:coins){c.sparkle=std::max(0.f,c.sparkle-dt);if(c.taken||b.done)continue;
   // Swept body-center contact prevents tunnelling through coins at boost speed.
   float ax=oldX,ay=oldFeet-b.bodyHeight()*.5f,dx=b.x-ax,dy=b.feet-b.bodyHeight()*.5f-ay;
   float length=dx*dx+dy*dy,t=length>0?std::clamp(((c.x-ax)*dx+(c.y-ay)*dy)/length,0.f,1.f):0;
   float xx=c.x-(ax+dx*t),yy=c.y-(ay+dy*t);
   if(xx*xx/(18*18)+yy*yy/(24*24)<=1){c.taken=true;c.sparkle=.32f;++b.coins;collected=true;}
  }
 }
};
