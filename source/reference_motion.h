#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "reference_geometry.h"
struct ReferenceMotion {
 static constexpr float world=10240, height=1280, normalSpeed=375, boostSpeed=1250, gravity=715, pi=3.14159265f;
 struct Point{float x,y;};
 float x=80,feet=962,vx=0,vy=0,clock=0,boost=0,wheelAngle=0,rotation=0,recovery=0;
 float checkpointX=80,checkpointY=962,pathOffset=0,pathCooldown=0;
 int facing=1,pathId=-1,pathSegment=0,loopCount=0,curveCount=0;
 bool grounded=true,done=false,fast=false,boosted=false,jumped=false,sprang=false,padReady=true,springReady=true;
 static constexpr float pads[9]={720,1460,2090,2890,4110,5100,5730,7030,9260};
 static constexpr float springs[8]={2160,3000,4240,4820,5280,5370,7350,7640};
 static int column(float px){return std::clamp(int(px/8),0,1279);}
 static float floorY(float px,int i){
  int c=column(px);float y=referenceFloors[c][i+1];
  if(c<1279){float best=20,target=y;for(int k=0;k<referenceFloors[c+1][0];++k){float yy=referenceFloors[c+1][k+1],d=std::abs(yy-y);if(d<best){best=d;target=yy;}}
   y+=(target-y)*(px/8-c);
  }
  return y;
 }
 static float nearFloor(float px,float py,float tolerance){
  float best=tolerance,result=-1;int c=column(px);
  for(int i=0;i<referenceFloors[c][0];++i){float y=floorY(px,i),d=std::abs(y-py);if(d<=best){best=d;result=y;}}
  return result;
 }
 static const std::vector<Point>& path(int id){
  static const std::vector<Point> loop=[](){std::vector<Point> p={{5420,704},{5460,704},{5504,704}};for(int i=1;i<=96;++i){float a=2*pi*i/96;p.push_back({5504+80*std::sin(a),615+89*std::cos(a)});}p.push_back({5576,704});return p;}();
  static const std::vector<Point> first={{6144,640},{6180,642},{6216,660},{6240,688},{6240,720},{6220,748},{6200,780},{6200,815},{6210,850},{6235,877},{6270,894},{6320,896},{6400,896}};
  static const std::vector<Point> second=[](){auto p=first;for(auto& n:p){n.x+=512;n.y+=256;}return p;}();
  static const std::vector<Point> upper=[](){auto p=first;for(auto& n:p){n.x+=512;n.y-=256;}return p;}();
  static const std::vector<Point> approachLoop=[](){std::vector<Point> p={{5350,832},{5358,790},{5374,750},{5392,721},{5420,704}};p.insert(p.end(),loop.begin()+1,loop.end());return p;}();
  return id==0?loop:id==1?first:id==2?second:id==3?upper:approachLoop;
 }
 void respawn(){x=checkpointX;feet=checkpointY;vx=vy=boost=rotation=0;pathId=-1;grounded=true;fast=false;padReady=springReady=true;recovery=.7f;}
 static float approach(float v,float target,float d){return v<target?std::min(v+d,target):std::max(v-d,target);}
 void tick(float dt,float axis,bool jump){
  if(dt<=0)return;
  dt=std::min(dt,1.f/30);int count=std::max(1,int(std::ceil(dt*240)));
  bool didBoost=false,didJump=false,didSpring=false;
  for(int i=0;i<count;++i){step(dt/count,axis,jump&&i==0);didBoost|=boosted;didJump|=jumped;didSpring|=sprang;}
  boosted=didBoost;jumped=didJump;sprang=didSpring;
 }
 void step(float dt,float axis,bool jump){
  boosted=jumped=sprang=false;if(done||dt<=0)return;dt=std::min(dt,1.f/30);clock+=dt;recovery=std::max(0.f,recovery-dt);pathCooldown=std::max(0.f,pathCooldown-dt);
  if(pathId>=0){
   const auto& p=path(pathId);float travel=(pathId==0?560.f:430.f)*dt;
   while(travel>0&&pathSegment<int(p.size())-1){auto a=p[pathSegment],b=p[pathSegment+1];float dx=b.x-a.x,dy=b.y-a.y,len=std::hypot(dx,dy);float advance=std::min(travel,len-pathOffset);pathOffset+=advance;travel-=advance;float t=pathOffset/len;x=a.x+dx*t;feet=a.y+dy*t;rotation=std::atan2(dy,dx)*180/pi;vx=dx/len*560;vy=dy/len*560;wheelAngle+=advance*19;
    if(pathOffset>=len-.001f){++pathSegment;pathOffset=0;}
   }
   if(pathSegment>=int(p.size())-1){if(pathId==0||pathId==4)++loopCount;else ++curveCount;pathId=-1;pathCooldown=.4f;rotation=0;vx=650;vy=0;grounded=true;float y=nearFloor(x,feet,30);if(y>=0)feet=y;else grounded=false;}
   return;
  }
  boost=std::max(0.f,boost-dt);if(std::abs(axis)<.16f)axis=0;
  if(jump&&grounded){grounded=false;vy=-420;jumped=true;}
  float oldX=x,oldY=feet;
  if(axis)vx=approach(vx,axis*(boost>0?boostSpeed:normalSpeed),(axis*vx<0?1400.f:900.f)*dt);
  else if(boost==0)vx=approach(vx,0,(grounded?330.f:70.f)*dt);
  x=std::clamp(x+vx*dt,24.f,world-30);
  if(grounded){
   float y=nearFloor(x,oldY,38);
   if(y>=0&&y<oldY-13){x=oldX;vx=0;}
   else if(y>=0){feet=y;}
   else{
    int c=column(x);bool wall=referenceFloors[c][0]>0;
    for(int k=0;k<referenceFloors[c][0];++k)if(floorY(x,k)>oldY)wall=false;
    if(wall){x=oldX;vx=0;}else{grounded=false;vy=0;}
   }
  }
  if(!grounded){
   feet+=vy*dt+.5f*gravity*dt*dt;vy+=gravity*dt;
   if(vy>=0){float landing=1e9;int c=column(x);for(int k=0;k<referenceFloors[c][0];++k){float y=floorY(x,k);float prior=nearFloor(oldX,y,24);if(oldY<=std::max(y,prior)+3&&feet>=y)landing=std::min(landing,y);}
    if(landing<1e8){feet=landing;vy=0;grounded=true;}
   }
   if(feet>height+80){respawn();return;}
  }
  if(std::abs(vx)>20)facing=vx<0?-1:1;
  fast=std::abs(vx)>(fast?450:495);wheelAngle=std::fmod(wheelAngle+(x-oldX)*19,360.f);
  bool pad=false;for(float p:pads)pad=pad||std::abs(x-p)<48;
  if(!pad)padReady=true;
  if(pad&&padReady&&grounded&&vx>0){padReady=false;boost=1.35f;vx=boostSpeed;fast=true;boosted=true;}
  bool spring=false;for(float p:springs)spring=spring||std::abs(x-p)<25;
  if(!spring)springReady=true;
  if(spring&&springReady&&grounded){springReady=false;sprang=true;grounded=false;vy=-620;}
  if(vx>0&&pathCooldown==0){for(int id=0;id<5;++id){auto entry=path(id).front();
    if(oldX<=entry.x&&x>=entry.x&&std::abs(feet-entry.y)<38){pathId=id;pathSegment=0;pathOffset=0;x=entry.x;feet=entry.y;grounded=false;facing=1;fast=true;break;}
   }
  }
  if(grounded&&x>checkpointX+700){checkpointX=x;checkpointY=feet;}
  if(x>10030&&grounded){done=true;vx=0;fast=false;}
 }
 int frame(float axis)const{if(pathId>=0)return 3;if(grounded&&std::abs(vx)<16)return 1;if(axis*vx<-.1f)return 5;return fast?3:9;}
};
