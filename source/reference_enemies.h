#pragma once
#include "reference_motion.h"
struct ReferenceEnemies {
 struct Crab{float x=0,y=0,home=0,direction=1,age=0,dx=0,dy=0;int state=0;bool front=false;bool bee=false;float baseY=0;};
 inline static bool throwFront=true;
 Crab crabs[11],bees[4];float hurt=0,flash=0;bool pop=false,scream=false,hit=false;float clock=0;int throws=0;
 ReferenceEnemies(){int i=0;// Explicit floor hints keep each patrol on its intended route/layer.
  for(auto spawn:{ReferenceMotion::Point{1510,900},{3230,707},{4630,579},{5920,635},{6480,891},{8050,1219},{9550,1219},{420,963},{2460,787},{3560,643},{8670,1147}}){
   auto& c=crabs[i++];c.x=c.home=spawn.x;c.y=ReferenceMotion::nearFloor(spawn.x,spawn.y,20);
  }
  i=0;for(auto spawn:{ReferenceMotion::Point{2990,786},{4390,645},{7950,1219},{8820,1154}}){
   auto& c=bees[i++];c.bee=true;c.x=c.home=spawn.x;c.y=c.baseY=ReferenceMotion::nearFloor(spawn.x,spawn.y,60)-(i==3?20:43);
  }}
 void update(float dt,ReferenceMotion& b,float oldX,float oldFeet){
  pop=scream=hit=false;clock+=dt;hurt=std::max(0.f,hurt-dt);flash=std::max(0.f,flash-dt);
  auto advance=[&](Crab& c){
   if(c.state==2){c.age+=dt;c.x+=c.dx*dt;c.y+=c.dy*dt;c.dy+=180*dt;return;}
   if(c.state==1||c.state==3){c.age+=dt;return;}
   float next=c.x+c.direction*(c.bee?40:28)*dt,y=c.bee?c.baseY+5*std::sin(clock*3+c.home):b.support(next,c.y,10);
   if(std::abs(next-c.home)>(c.bee?65:45)||y<0||(!c.bee&&std::abs(y-c.y)>4))c.direction=-c.direction;else{c.x=next;c.y=y;}
   if(b.pathId>=0||b.done||b.finishing)return;
   bool across=std::min(oldX,b.x)<=c.x+25&&std::max(oldX,b.x)>=c.x-25;
   bool vertical=b.feet>=c.y-23&&b.feet-b.bodyHeight()<c.y+3;
   if(!across||!vertical)return;
   if(b.boost>0&&std::abs(b.vx)>500){if(c.bee){c.state=3;c.age=0;pop=true;return;}c.state=2;c.age=0;c.front=throwFront;throwFront=!throwFront;++throws;c.dx=b.vx*(c.front?.75f:.50f);c.dy=c.front?-290:-220;scream=true;}
   else if(b.vy>=0&&oldFeet<=c.y-16&&b.feet>=c.y-23){c.state=c.bee?3:1;c.age=0;b.feet=c.y-23;b.vy=-300;b.grounded=false;b.launchLock=.10f;b.manualJump=false;pop=true;}
   else if(hurt==0){hit=true;hurt=.85f;flash=.16f;b.damageTime=.32f;b.controlLock=.32f;b.boost=0;b.facing=b.x<c.x?1:-1;b.vx=-b.facing*280;b.vy=-220;b.grounded=false;b.launchLock=.12f;b.manualJump=false;}
  };
  for(auto& c:crabs)advance(c);
  for(auto& c:bees)advance(c);
 }
 static float scale(const Crab& c){return c.state!=2?1:c.front?std::min(3.5f,1+c.age*1.8f):std::max(.08f,1-c.age*.65f);}
};
