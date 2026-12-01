#pragma once
// Music transport drives notes; animation advances independently after two hits.
struct DanceGame {
 static constexpr float beat=60.f/128, window=.18f;
 static constexpr int sequenceLength=22, targetHits=23;
 bool active=false, won=false, dancing=false;
 float transition=0,time=0,error=0,flash=0,victory=0,danceTime=0;
 int next=0,streak=0,hits=0,lastLane=-1;
 static constexpr int pattern[]={0,1,2,3,0,2,1,3,2,0,3,1,0,3,2,1};
 float due()const{return (8+next*2)*beat;}
 int lane()const{return pattern[next%16];}
 void miss(){streak=0;dancing=false;danceTime=0;error=.42f;flash=0;}
 void update(float dt,unsigned pressed,float transport){
  if(!active)return;
  transition+=dt;error=std::max(0.f,error-dt);flash=std::max(0.f,flash-dt);
  if(won){victory+=dt;return;}
  if(transition<1.1f)return;
  time=transport;
  if(dancing)danceTime+=dt;
  if(time<4*beat)return;
  while(time>due()+window){miss();++next;}
  if(!pressed)return;
  if(pressed==(1u<<lane()) && std::fabs(time-due())<=window){
   lastLane=lane();++next;++streak;++hits;flash=.2f;error=0;
   if(streak==2){dancing=true;danceTime=0;}
   if(hits>=targetHits){won=true;victory=0;}
  }else miss();
 }
 float celebrationLift()const{
  float phase=std::fmod(victory,1.1f);
  if(phase<.25f)return 0;
  float t=(phase-.25f)/.85f;
  return 4*42*t*(1-t);
 }
 int frame()const{
  if(won)return celebrationLift()>0?26:25;
  if(error>0)return 2;
  if(!dancing)return int(time/beat)%2;
  return 3+int(danceTime/(beat*.5f))%sequenceLength;
 }
};
