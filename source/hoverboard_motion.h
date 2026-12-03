#pragma once
#include <algorithm>
#include <cmath>

// Three stacked runs, joined by spring arcs: right, left, right.
struct Hoverboard {
 static constexpr float world=7600, normalSpeed=750, fastPoseSpeed=990, boostSpeed=2500;
 static constexpr float turnDuration=.24f;
 float x=170,feet=1580,vx=0,vy=0,clock=0,boost=0,turn=0,wheelAngle=0;
 float transfer=0,transferX=0,transferY=0,recovery=0;
 int lane=0,facing=1,transferLane=0,blockedAxis=0;
 bool grounded=true,done=false,fromLeft=false,fast=false,boostReady=true;
 bool boosted=false,sprang=false,jumped=false;
 int direction()const{return lane==1?-1:1;}
 static float base(int l){return 1580-500*l;}
 static float progress(float wx,int l){return l==1?world-wx:wx;}
 static float boostProgress(int l,int pad){return pad==1?5000.f:l>0?2200.f:900.f;}
 static float boostX(int l,int pad=0){float p=boostProgress(l,pad);return l==1?world-p:p;}
 static float gapStart(int l){return l==1?world-4080.f:3800.f;}
 static float gapEnd(int l){return l==1?world-3800.f:4080.f;}
 static float springX(int l){return l==1?190.f:world-290.f;}
 static float finishX(){return world-300.f;}
 static float ground(float wx,int l){
  float p=progress(wx,l),height=0;
  for(int pad=0;pad<2;++pad){float lip=boostProgress(l,pad)+650;
   height=std::max(height,85.f*std::max(0.f,1-std::abs(p-lip)/350.f));
  }
  return base(l)-height;
 }
 static bool gap(float wx,int l){return wx>gapStart(l)&&wx<gapEnd(l);}
 static float stepToward(float v,float target,float delta){return v<target?std::min(v+delta,target):std::max(v-delta,target);}
 bool speeding()const{return fast;}
 void face(int dir){if(dir!=facing){fromLeft=facing<0;facing=dir;turn=turnDuration;}}
 void respawn(){x=lane==1?world-1900.f:400.f;feet=ground(x,lane);vx=vy=boost=0;grounded=true;fast=false;boostReady=true;recovery=.7f;face(direction());}
 void tick(float dt,float axis,bool jump){
  boosted=sprang=jumped=false;
  if(done||dt<=0)return;
  dt=std::min(dt,1.f/30.f);clock+=dt;turn=std::max(0.f,turn-dt);recovery=std::max(0.f,recovery-dt);
  if(transfer>0){
   transfer=std::max(0.f,transfer-dt);
   float oldFeet=feet;
   x+=vx*dt;feet+=vy*dt+.5f*1430.f*dt*dt;vy+=1430.f*dt;
   wheelAngle=std::fmod(wheelAngle+facing*900*dt,360.f);
   float platform=ground(x,transferLane);
   if(vy>0 && oldFeet<=platform && feet>=platform && !gap(x,transferLane)){
    lane=transferLane;feet=platform;grounded=true;vy=0;transfer=0;boostReady=true;
   }else if(transfer==0){lane=transferLane;respawn();}
   return;
  }
  boost=std::max(0.f,boost-dt);if(std::abs(axis)<.16f)axis=0;
  if(blockedAxis){if(axis*blockedAxis<=0)blockedAxis=0;else axis=0;}
  if(jump&&grounded){grounded=false;vy=-650;jumped=true;}
  float oldX=x,oldFeet=feet;
  if(axis!=0)vx=stepToward(vx,axis*(boost>0?boostSpeed:normalSpeed),(axis*vx<0?2600:1600)*dt);
  else if(boost==0)vx=stepToward(vx,0,(grounded?650:140)*dt);
  x=std::clamp(x+vx*dt,65.f,world-65);
  if(x==65||x==world-65)vx=0;
  if(grounded){if(gap(x,lane)){grounded=false;vy=0;}else feet=ground(x,lane);}
  if(grounded && direction()*vx>1100){
   for(int pad=0;pad<2;++pad){float lip=boostProgress(lane,pad)+650;
    if(progress(oldX,lane)<lip && progress(x,lane)>=lip){grounded=false;vy=-440;jumped=true;break;}
   }
  }
  if(!grounded){
   feet+=vy*dt;vy+=1430*dt;
   if(vy>=0&&!gap(x,lane)&&oldFeet<=ground(oldX,lane)+1&&feet>=ground(x,lane)){feet=ground(x,lane);vy=0;grounded=true;}
   if(feet>base(lane)+250){respawn();return;}
  }
  bool onBoost=false;
  for(int pad=0;pad<2;++pad){float bx=boostX(lane,pad);onBoost=onBoost||std::abs(x-bx)<130;}
  if(!onBoost)boostReady=true;
  if(boostReady&&grounded&&direction()*vx>0&&onBoost){boostReady=false;boost=1.6f;vx=direction()*boostSpeed;boosted=true;}
  if(std::abs(vx)>45)face(vx<0?-1:1);
  // Hysteresis prevents normal/turbo flicker near the threshold.
  fast=std::abs(vx)>(fast?900.f:fastPoseSpeed);
  wheelAngle=std::fmod(wheelAngle+(x-oldX)/6.f*57.29578f,360.f);
  // A side spring intercepts the rider at wheel/chest height and launches
  // a ballistic return arc onto the next platform, rather than moving her on rails.
  if(lane<2 && feet>=base(lane)-300 && feet<=base(lane)+15 &&
     ((lane==0&&x>=springX(lane)&&vx>0)||(lane==1&&x<=springX(lane)&&vx<0))){
   x=springX(lane);transferLane=lane+1;transferX=x;transferY=feet;
   blockedAxis=direction();transfer=3.f;grounded=false;sprang=true;face(transferLane==1?-1:1);
   vx=facing*1050.f;vy=-1400.f;fast=true;boost=0;
  }
  if(lane==2&&grounded&&x>=finishX()){done=true;vx=0;fast=false;}

 }
 int frame(float axis)const{
  if(turn>0){int f=std::clamp(int((turnDuration-turn)/turnDuration*4),0,3);return fromLeft?13-f:10+f;}
  if(grounded&&std::abs(vx)<32)return 1; // last idle pose
  if(axis*vx<-.16f&&transfer==0)return 5; // last brake pose
  return fast?3:9; // hold last acceleration / cruising pose
 }
};
