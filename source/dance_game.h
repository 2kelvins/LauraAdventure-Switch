#pragma once
// Times are seconds on the music transport, including when BGM is muted.
struct DanceGame {
 static constexpr float beat=60.f/128, window=.18f;
 static constexpr int sequenceLength=22;
 bool active=false, won=false;
 float transition=0,time=0,error=0,flash=0,victory=0,hold=0;
 int next=0,streak=0,lastLane=-1;
 static constexpr int pattern[]={0,1,2,3,0,2,1,3,2,0,3,1,0,3,2,1};
 float due()const{return (8+next*2)*beat;}
 int lane()const{return pattern[next%16];}
 void miss(){streak=0;error=.42f;flash=0;}
 void update(float dt,unsigned pressed,float transport){
  if(!active)return;
  transition+=dt;error=std::max(0.f,error-dt);flash=std::max(0.f,flash-dt);
  if(won){victory+=dt;return;}
  if(transition<1.1f)return;
  time=transport;
  if(streak>=sequenceLength+1){hold+=dt;if(hold>=.65f)won=true;return;}
  if(time<4*beat)return;
  while(time>due()+window){miss();++next;}
  if(!pressed)return;
  if(pressed==(1u<<lane()) && std::fabs(time-due())<=window){
   lastLane=lane();++next;++streak;flash=.2f;error=0;

  }else miss();
 }
 int frame()const{
  if(won)return 25+int(victory*3)%2;
  if(error>0)return 2;
  if(streak<2)return int(time*128/60)%2;
  return 3+std::min(sequenceLength-1,streak-2);
 }
};
