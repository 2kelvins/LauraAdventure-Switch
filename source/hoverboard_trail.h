#pragma once
#include <cmath>
struct HoverTrail {
 struct Sample {float x=0,y=0,rotation=0,time=0;int frame=0;bool flip=false;};
 Sample samples[32]{};int head=0,count=0;float last=-1;
 void clear(){head=count=0;last=-1;}
 void add(float x,float y,float rotation,float time,int frame,bool flip){
  if(last>=0&&time-last<.024f)return;
  samples[head]={x,y,rotation,time,frame,flip};head=(head+1)%32;count=count<32?count+1:32;last=time;
 }
 const Sample* atAge(float now,float age)const{
  for(int i=0;i<count;++i){auto& s=samples[(head+31-i)%32];if(now-s.time>=age)return now-s.time<.24f?&s:nullptr;}
  return nullptr;
 }
};
