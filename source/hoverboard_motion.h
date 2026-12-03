#pragma once
#include <algorithm>
#include <cmath>

struct Hoverboard {
 static constexpr float world=12000, normalSpeed=750, fastPoseSpeed=990, boostSpeed=2500;
 static constexpr float turnDuration=.24f, gravity=1430, loopX=6000, loopRadius=190, pi=3.14159265f;
 float x=170,feet=1580,vx=0,vy=0,clock=0,boost=0,turn=0,wheelAngle=0,recovery=0;
 float springHold=0,loopPhase=0,rotation=0;
 int lane=0,facing=1,blockedAxis=0;
 bool grounded=true,done=false,fromLeft=false,fast=false,boostReady=true,returning=false;
 bool looping=false,loopDone=false,floorReady=true;
 bool boosted=false,sprang=false,jumped=false;
 int direction()const{return lane==1?-1:1;}
 int travelDirection()const{return returning?-direction():direction();}
 static float base(int l){return 1580-500*l;}
 static float progress(float wx,int l){return l==1?world-wx:wx;}
 static float boostProgress(int l,int pad){return pad==1?7800.f:l>0?2300.f:900.f;}
 static float boostX(int l,int pad=0){float p=boostProgress(l,pad);return l==1?world-p:p;}
 static float gapStart(int l){return l==1?world-4580.f:4300.f;}
 static float gapEnd(int l){return l==1?world-4300.f:4580.f;}
 static float springX(int l){return l==1?250.f:world-250.f;}
 static float floorSpringX(int l){return l==1?world-3400.f:3400.f;}
 static float jumpMarker(int l){return l==1?650.f:world-650.f;}
 static float finishX(){return world-300.f;}
 static bool onTrack(float wx,int l){return wx>=(l==2?750.f:0.f)&&wx<=(l==1?world-750.f:world);}
 static float ground(float wx,int l){
  float p=progress(wx,l),height=0;
  for(int pad=0;pad<2;++pad){float lip=boostProgress(l,pad)+650;
   height=std::max(height,85.f*std::max(0.f,1-std::abs(p-lip)/350.f));
  }
  // Final climb ends in a wide plateau 100 px below the next floor.
  if(l<2)height=std::max(height,400.f*std::clamp((p-(world-2500))/1100.f,0.f,1.f));
  return base(l)-height;
 }
 static bool gap(float wx,int l){return wx>gapStart(l)&&wx<gapEnd(l);}
 static float stepToward(float v,float target,float delta){return v<target?std::min(v+delta,target):std::max(v-delta,target);}
 bool speeding()const{return fast;}
 void face(int dir){if(dir!=facing){fromLeft=facing<0;facing=dir;turn=turnDuration;}}
 void respawn(){x=lane==1?world-1500.f:lane==2?1500.f:400.f;feet=ground(x,lane);vx=vy=boost=springHold=rotation=0;grounded=true;fast=false;boostReady=floorReady=true;returning=looping=false;blockedAxis=0;recovery=.7f;if(lane==1)loopDone=false;face(direction());}
 void tick(float dt,float axis,bool jump){
  boosted=sprang=jumped=false;
  if(done||dt<=0)return;
  dt=std::min(dt,1.f/30.f);clock+=dt;turn=std::max(0.f,turn-dt);recovery=std::max(0.f,recovery-dt);
  if(looping){
   loopPhase=std::min(2*pi,loopPhase+1100.f/loopRadius*dt);
   x=loopX-loopRadius*std::sin(loopPhase);feet=base(1)-loopRadius+loopRadius*std::cos(loopPhase);
   vx=-1100*std::cos(loopPhase);vy=-1100*std::sin(loopPhase);rotation=loopPhase*180/pi;
   wheelAngle=std::fmod(wheelAngle-1100*dt/6*180/pi,360.f);fast=true;
   if(loopPhase>=2*pi){looping=false;loopDone=true;rotation=0;grounded=true;vy=0;vx=-1600;boost=.35f;x=loopX;feet=base(1);}
   return;
  }
  boost=std::max(0.f,boost-dt);springHold=std::max(0.f,springHold-dt);
  if(std::abs(axis)<.16f)axis=0;
  if(blockedAxis){if(axis*blockedAxis<=0)blockedAxis=0;else axis=0;}
  if(jump&&grounded){grounded=false;vy=-650;jumped=true;}
  float oldX=x,oldFeet=feet;
  if(springHold>0)vx=travelDirection()*1050.f;
  else if(axis!=0)vx=stepToward(vx,axis*(boost>0?boostSpeed:normalSpeed),(axis*vx<0?2600:1600)*dt);
  else if(boost==0)vx=stepToward(vx,0,(grounded?650:140)*dt);
  x=std::clamp(x+vx*dt,65.f,world-65);
  if(x==65||x==world-65)vx=0;
  if(grounded){if(gap(x,lane)||!onTrack(x,lane)){grounded=false;vy=0;}else feet=ground(x,lane);}
  if(grounded&&!returning&&direction()*vx>1100){
   for(int pad=0;pad<2;++pad){float lip=boostProgress(lane,pad)+650;
    if(progress(oldX,lane)<lip&&progress(x,lane)>=lip){grounded=false;vy=-440;jumped=true;break;}
   }
  }
  if(!grounded){
   feet+=vy*dt+.5f*gravity*dt*dt;vy+=gravity*dt;
   // A return jump lands on the next platform only on the descending arc.
   if(returning&&lane<2&&vy>=0&&onTrack(x,lane+1)&&!gap(x,lane+1)&&oldFeet<=ground(oldX,lane+1)+1&&feet>=ground(x,lane+1)){
    ++lane;feet=ground(x,lane);vy=0;grounded=true;returning=false;springHold=0;boostReady=floorReady=true;
   }else if(vy>=0&&onTrack(x,lane)&&!gap(x,lane)&&oldFeet<=ground(oldX,lane)+1&&feet>=ground(x,lane)){
    feet=ground(x,lane);vy=0;grounded=true;
   }
   if(feet>base(lane)+250){respawn();return;}
  }
  bool onBoost=false;
  for(int pad=0;pad<2;++pad)onBoost=onBoost||std::abs(x-boostX(lane,pad))<130;
  // Flat approach to the loop: no launch ramp here.
  if(lane==1)onBoost=onBoost||std::abs(x-(loopX+850))<130;
  if(!onBoost)boostReady=true;
  if(boostReady&&grounded&&!returning&&direction()*vx>0&&onBoost){boostReady=false;boost=1.6f;vx=direction()*boostSpeed;boosted=true;}
  float floorX=floorSpringX(lane);
  if(std::abs(x-floorX)>100)floorReady=true;
  if(floorReady&&grounded&&!returning&&std::abs(x-floorX)<42){floorReady=false;grounded=false;vy=-520;sprang=true;}
  if(lane==1&&!loopDone&&!returning&&grounded&&vx<0&&oldX>=loopX&&x<=loopX){
   looping=true;loopPhase=0;rotation=0;x=loopX;feet=base(1);grounded=false;turn=0;facing=-1;fast=true;
  }
  if(std::abs(vx)>45&&!looping)face(vx<0?-1:1);
  fast=std::abs(vx)>(fast?900.f:fastPoseSpeed)||looping;
  wheelAngle=std::fmod(wheelAngle+(x-oldX)/6.f*180/pi,360.f);
  // Small horizontal spring: rebound on the SAME floor, with no upward impulse.
  float wall=springX(lane),wallFeet=ground(wall,lane);
  if(lane<2&&feet>=wallFeet-60&&feet<=wallFeet+15&&
     ((lane==0&&x>=wall&&vx>0)||(lane==1&&x<=wall&&vx<0))){
   x=wall;feet=wallFeet;grounded=true;vy=0;returning=true;sprang=true;
   blockedAxis=direction();face(-direction());vx=-direction()*1050;springHold=.9f;boost=0;fast=true;
  }
  if(lane==2&&grounded&&x>=finishX()){done=true;vx=0;fast=false;}
 }
 int frame(float axis)const{
  if(looping)return 3;
  if(turn>0){int f=std::clamp(int((turnDuration-turn)/turnDuration*4),0,3);return fromLeft?13-f:10+f;}
  if(grounded&&std::abs(vx)<32)return 1;
  if(axis*vx<-.16f&&springHold==0&&!blockedAxis)return 5;
  return fast?3:9;
 }
};
