#pragma once
#include <algorithm>
#include <cmath>

// Three stacked runs, joined by spring arcs: right, left, right.
struct Hoverboard {
 static constexpr float world=3800, normalSpeed=750, fastPoseSpeed=990, boostSpeed=1740;
 static constexpr float turnDuration=.24f;
 float x=170,feet=1580,vx=0,vy=0,clock=0,boost=0,turn=0,wheelAngle=0;
 float transfer=0,transferX=0,transferY=0,recovery=0;
 int lane=0,facing=1,transferLane=0;
 bool grounded=true,done=false,fromLeft=false,fast=false,boostReady=true;
 bool boosted=false,sprang=false,jumped=false;
 int direction()const{return lane==1?-1:1;}
 static float base(int l){return 1580-500*l;}
 static float ground(float wx,int l){
  float u=std::clamp((wx-2450)/700.f,0.f,1.f);
  if(l==1)u=std::clamp((1250-wx)/700.f,0.f,1.f);
  return base(l)-100*u;
 }
 static bool gap(float wx,int l){return l==0?(wx>1640&&wx<1820):l==1?(wx>1930&&wx<2140):(wx>1660&&wx<1900);}
 static float boostX(int l){return l==1?2900.f:700.f;}
 static float stepToward(float v,float target,float delta){return v<target?std::min(v+delta,target):std::max(v-delta,target);}
 bool speeding()const{return fast;}
 void face(int dir){if(dir!=facing){fromLeft=facing<0;facing=dir;turn=turnDuration;}}
 void respawn(){x=lane==1?3200.f:400.f;feet=ground(x,lane);vx=vy=boost=0;grounded=true;fast=false;boostReady=true;recovery=.7f;face(direction());}
 void tick(float dt,float axis,bool jump){
  boosted=sprang=jumped=false;
  if(done||dt<=0)return;
  dt=std::min(dt,1.f/30.f);clock+=dt;turn=std::max(0.f,turn-dt);recovery=std::max(0.f,recovery-dt);
  if(transfer>0){
   transfer=std::max(0.f,transfer-dt);float t=1-transfer/1.6f;float smooth=t*t*(3-2*t);
   float endX=transferLane==1?3200.f:400.f;
   x=transferX+(endX-transferX)*smooth;
   feet=transferY+(ground(endX,transferLane)-transferY)*smooth-std::sin(t*3.14159265f)*210;
   wheelAngle=std::fmod(wheelAngle+facing*900*dt,360.f);
   if(transfer==0){lane=transferLane;feet=ground(x,lane);grounded=true;vx=direction()*normalSpeed;boostReady=true;}
   return;
  }
  boost=std::max(0.f,boost-dt);if(std::abs(axis)<.16f)axis=0;
  if(jump&&grounded){grounded=false;vy=-650;jumped=true;}
  float oldX=x,oldFeet=feet;
  if(axis!=0)vx=stepToward(vx,axis*(boost>0?boostSpeed:normalSpeed),(axis*vx<0?2600:1600)*dt);
  else if(boost==0)vx=stepToward(vx,0,(grounded?650:140)*dt);
  x=std::clamp(x+vx*dt,65.f,world-65);
  if(x==65||x==world-65)vx=0;
  if(grounded){if(gap(x,lane)){grounded=false;vy=0;}else feet=ground(x,lane);}
  if(!grounded){
   feet+=vy*dt;vy+=1430*dt;
   if(vy>=0&&!gap(x,lane)&&oldFeet<=ground(oldX,lane)+1&&feet>=ground(x,lane)){feet=ground(x,lane);vy=0;grounded=true;}
   if(feet>base(lane)+250){respawn();return;}
  }
  float pad=boostX(lane);if(std::abs(x-pad)>230)boostReady=true;
  if(boostReady&&grounded&&direction()*vx>0&&std::abs(x-pad)<110){boostReady=false;boost=.85f;vx=direction()*boostSpeed;boosted=true;}
  if(std::abs(vx)>45)face(vx<0?-1:1);
  // Hysteresis prevents normal/turbo flicker near the threshold.
  fast=std::abs(vx)>(fast?900.f:fastPoseSpeed);
  wheelAngle=std::fmod(wheelAngle+(x-oldX)/6.f*57.29578f,360.f);
  if(lane<2&&grounded&&((lane==0&&x>=3510&&vx>0)||(lane==1&&x<=190&&vx<0))){
   transferLane=lane+1;transferX=x;transferY=feet;transfer=1.6f;grounded=false;sprang=true;
   face(transferLane==1?-1:1);boost=0;
  }
  if(lane==2&&grounded&&x>=3500){done=true;vx=0;fast=false;}
 }
 int frame(float axis)const{
  if(turn>0){int f=std::clamp(int((turnDuration-turn)/turnDuration*4),0,3);return fromLeft?13-f:10+f;}
  if(grounded&&std::abs(vx)<32)return 1; // last idle pose
  if(axis*vx<-.16f&&transfer==0)return 5; // last brake pose
  return fast?3:9; // hold last acceleration / cruising pose
 }
};
