#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "reference_geometry.h"
struct ReferenceMotion {
 static constexpr float world=10240, height=1280, normalSpeed=285, boostSpeed=1250, gravity=900, pi=3.14159265f;
 struct Point{float x,y;};
 float x=80,feet=962,vx=0,vy=0,clock=0,boost=0,wheelAngle=0,rotation=0,recovery=0;
 float damageTime=0,brakeTime=0,jumpBuffer=0,coyote=0,walkPhase=0;
 int coins=0;static constexpr int requiredCoins=20;
 bool crouch=false,crouchHeld=false,finishing=false;int airPose=9;
 float bodyHeight()const{return crouch?24.f:35.f;}
 int turnFrom=1;
 static constexpr float airAcceleration=340,airCruise=800,airDrag=450;
 void face(int direction){if(direction!=facing){turnFrom=facing;facing=direction;turnTime=.24f;}}
 bool spriteFlip(int frame)const{return (frame<10||frame==14)&&facing<0;}
 float launchLock=0,springCooldown=0,controlLock=0,turnTime=0;
 bool manualJump=false;int heldPose=1,rampId=-1,pathDirection=1;
 float rampDistance=0,rampSpeed=0;
 static constexpr float sideSpringX=3824,sideSpringY=955;
 static float rampStart(int id){return id==0?1824.f:7200.f;}
 static float rampEnd(int id){return id==0?1904.f:7280.f;}
 static float rampBase(int id){return id==0?960.f:1216.f;}
 static float rampLength(int id){float len=0;for(int i=0;i<10;++i){float a=rampStart(id)+i*8;len+=std::hypot(8.f,rampHeight(id,a+8)-rampHeight(id,a));}return len;}
 static float rampHeight(int id,float px){return nearFloor(px,rampBase(id),100);}
 void rampPoint(float distance,float& px,float& py,float& tx,float& ty)const{
  float start=rampStart(rampId);distance=std::max(0.f,distance);
  for(int i=0;i<10;++i){float ax=start+i*8,ay=rampHeight(rampId,ax),by=rampHeight(rampId,ax+8),len=std::hypot(8.f,by-ay);
   if(distance<=len||i==9){tx=8/len;ty=(by-ay)/len;float t=std::min(1.f,distance/len);px=ax+8*t;py=ay+(by-ay)*t;return;}distance-=len;
  }
 }
 void enterRamp(int id,float horizontal,float falling){
  rampId=id;rampDistance=0;float start=rampStart(id);
  for(int i=0;i<10;++i){float ax=start+i*8,ay=rampHeight(id,ax),by=rampHeight(id,ax+8);rampDistance+=std::hypot(8.f,by-ay)*std::clamp((x-ax)/8,0.f,1.f);}
  float px,py,tx,ty;rampPoint(rampDistance,px,py,tx,ty);
  // Only a small bounded part of a landing's downward momentum becomes downhill speed.
  rampSpeed=horizontal+std::clamp(falling*ty*.25f,-110.f,110.f);grounded=true;vy=0;manualJump=false;
 }
 void moveRamp(float dt,float axis,bool jump){
  float px,py,tx,ty;rampPoint(rampDistance,px,py,tx,ty);
  rampSpeed+=(gravity*ty+axis*70)*dt;
  rampDistance+=rampSpeed*dt;
  rampPoint(rampDistance,x,feet,tx,ty);rotation=approach(rotation,std::atan2(ty,tx)*180/pi,720*dt);vx=rampSpeed*tx;vy=0;
  wheelAngle=std::fmod(wheelAngle+rampSpeed*dt*19,360.f);if(std::abs(rampSpeed)>10)facing=rampSpeed<0?-1:1;
  fast=std::abs(rampSpeed)>(fast?430:500);
  if(jump||rampDistance>=rampLength(rampId)){
   grounded=false;jumpBuffer=coyote=0;vy=jump?-420:rampSpeed*ty;manualJump=jump;jumped=true;rampId=-1;launchLock=.10f;controlLock=.12f;
  }else if(rampDistance<=0&&rampSpeed<0){rampId=-1;grounded=true;controlLock=.35f;feet=support(x,feet,20);}
 }
 float checkpointX=80,checkpointY=962,pathOffset=0,pathCooldown=0;
 int cooldownPath=-1;
 bool canEnterPath(int id)const{return id!=cooldownPath||pathCooldown<=0;}
 int facing=1,pathId=-1,pathSegment=0,loopCount=0,curveCount=0;
 bool grounded=true,done=false,fast=false,boosted=false,jumped=false,sprang=false,padReady=true,springReady=true;
 static constexpr float pads[4]={1460,5100,7030,9260};
 // GHZ1 object $41 X positions; Y is anchored to our reviewed collision layer.
 static constexpr int springCount=5;
 static constexpr float springs[springCount]={820,3504,3628,3968,4820};
 static constexpr float springFloorHints[springCount]={970,893,643,962,827};
 float springPulse[springCount]{};
 static float springCap(int i){return nearFloor(springs[i],springFloorHints[i],24)-18;}
 // Two suspended bridges: round logs share their visual/collision displacement.
 static constexpr float bridgeStart[2]={1080,2616},bridgeEnd[2]={1288,2824};
 float bridgeDip[2][27]{},bridgeVelocity[2][27]{};
 float surface(float px,int i)const{
  float y=floorY(px,i);
  for(int b=0;b<2;++b)if(px>=bridgeStart[b]&&px<=bridgeEnd[b]){
   float u=(px-bridgeStart[b])/8;int j=std::clamp(int(u),0,25);
   y+=bridgeDip[b][j]+(bridgeDip[b][j+1]-bridgeDip[b][j])*(u-j);
  }
  return y;
 }
 float support(float px,float py,float tolerance)const{
  float best=tolerance,result=-1;
  for(int i=0;i<referenceFloors[column(px)][0];++i){float y=surface(px,i),d=std::abs(y-py);if(d<=best){best=d;result=y;}}
  return result;
 }
 void animateBridges(float dt){
  for(int b=0;b<2;++b)for(int j=1;j<26;++j){
   float px=bridgeStart[b]+j*8,dist=(x-px)/35;
   float target=grounded&&std::abs(feet-floorY(px,0))<35?10*std::exp(-dist*dist):0;
   float& v=bridgeVelocity[b][j];float& d=bridgeDip[b][j];
   v+=((target-d)*100-v*18)*dt;d=std::clamp(d+v*dt,0.f,12.f);
  }
 }
 struct Rock {float x,y,w,h;};
 static constexpr Rock rocks[2]={{5408,728,48,176},{5568,740,48,160}};
 static bool rampColumn(float px){return (px>=1816&&px<=1920)||(px>=7192&&px<=7296);}
 static float sample(int c,int i){
  float y=referenceFloors[c][i+1],sum=y;int n=1;
  // Filter small texture ripples only; do not round off step edges or switch layers.
  for(int d:{-2,-1,1,2})if(c+d>=0&&c+d<1280){float best=6,target=y;bool found=false;
   for(int k=1;k<=referenceFloors[c+d][0];++k){float v=referenceFloors[c+d][k];if(std::abs(v-y)<best){best=std::abs(v-y);target=v;found=true;}}
   if(found){sum+=target;++n;}
  }
  return sum/n;
 }
 static int column(float px){return std::clamp(int(px/8),0,1279);}
 static float floorY(float px,int i){
  int c=column(px);float y=sample(c,i);
  // Adjacent slope samples include up to 16 px of grass-edge quantization.
  // Interpolate those continuously; taller ledges still remain solid steps.
  if(c<1279){float best=20,target=y;for(int k=0;k<referenceFloors[c+1][0];++k){float yy=sample(c+1,k),d=std::abs(yy-y);if(d<best){best=d;target=(d<=16||rampColumn(px))?yy:y;}}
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
  return id==0?loop:id==1?first:id==2?second:upper;
 }
 void respawn(){x=checkpointX;feet=checkpointY;vx=vy=boost=rotation=0;pathId=-1;grounded=true;fast=false;padReady=springReady=true;recovery=.7f;}
 static float approach(float v,float target,float d){return v<target?std::min(v+d,target):std::max(v-d,target);}
 void tick(float dt,float axis,bool jump,bool held=true,bool duck=false){
  crouchHeld=duck;
  if(dt<=0)return;
  dt=std::min(dt,1.f/30);int count=std::max(1,int(std::ceil(dt*240)));
  bool didBoost=false,didJump=false,didSpring=false;
  for(int i=0;i<count;++i){bool wasGrounded=grounded;float px=x,py=feet;step(dt/count,axis,jump&&i==0,held);if(wasGrounded&&!grounded)airPose=fast?3:9;walkPhase+=std::hypot(x-px,feet-py)/18.f;didBoost|=boosted;didJump|=jumped;didSpring|=sprang;}
  boosted=didBoost;jumped=didJump;sprang=didSpring;
  heldPose=int(clock/0.48f)%2; // Both upright idle poses breathe without changing wheel contact.
  if(std::abs(vx)<16)wheelAngle=std::fmod(wheelAngle+60*dt,360.f);
 }
 void step(float dt,float axis,bool jump,bool held){
  boosted=jumped=sprang=false;if(done||dt<=0)return;dt=std::min(dt,1.f/30);clock+=dt;recovery=std::max(0.f,recovery-dt);pathCooldown=std::max(0.f,pathCooldown-dt);
  if(finishing){vx=430;vy=0;facing=1;grounded=true;boost=0;fast=false;crouch=false;brakeTime=turnTime=damageTime=0;
   x+=vx*dt;float floor=support(std::min(x,world-30),feet,24);if(floor>=0)feet=floor;rotation=approach(rotation,0,100*dt);wheelAngle=std::fmod(wheelAngle+vx*dt*19,360.f);
   if(x>world+70){done=true;vx=0;}return;
  }
  damageTime=std::max(0.f,damageTime-dt);
  controlLock=std::max(0.f,controlLock-dt);turnTime=std::max(0.f,turnTime-dt);
  launchLock=std::max(0.f,launchLock-dt);springCooldown=std::max(0.f,springCooldown-dt);
  for(float& pulse:springPulse)pulse=std::max(0.f,pulse-dt);
  crouch=crouchHeld||pathId>0;
  for(int id=1;id<4;++id){const auto& pts=path(id);
   for(auto entry:{pts.front(),pts.back()})if(std::abs(x-entry.x)<75&&std::abs(feet-entry.y)<24)crouch=true;
  }
  if(jump)jumpBuffer=.12f;else jumpBuffer=std::max(0.f,jumpBuffer-dt);
  coyote=grounded?.09f:std::max(0.f,coyote-dt);
  animateBridges(dt);
  if(rampId>=0){moveRamp(dt,axis,jump);return;}
  if(pathId>=0){
   const auto& forward=path(pathId);
   std::vector<Point> reverse;if(pathDirection<0)reverse.assign(forward.rbegin(),forward.rend());
   const auto& p=pathDirection<0?reverse:forward;float travel=(pathId==0?560.f:430.f)*dt;
   while(travel>0&&pathSegment<int(p.size())-1){auto a=p[pathSegment],b=p[pathSegment+1];float dx=b.x-a.x,dy=b.y-a.y,len=std::hypot(dx,dy);float advance=std::min(travel,len-pathOffset);pathOffset+=advance;travel-=advance;float t=pathOffset/len;x=a.x+dx*t;feet=a.y+dy*t;rotation=std::atan2(dy,dx)*180/pi-(pathDirection<0?180:0);if(rotation<-180)rotation+=360;vx=dx/len*560;vy=dy/len*560;wheelAngle+=advance*19;
    if(pathOffset>=len-.001f){++pathSegment;pathOffset=0;}
   }
   if(pathSegment>=int(p.size())-1){if(pathId==0)++loopCount;else ++curveCount;cooldownPath=pathId;pathId=-1;pathCooldown=.4f;rotation=0;vx=650*pathDirection;vy=0;grounded=true;float y=nearFloor(x,feet,30);if(y>=0)feet=y;else grounded=false;}
   return;
  }
  boost=std::max(0.f,boost-dt);if(std::abs(axis)<.16f)axis=0;
  if(jumpBuffer>0&&(grounded||coyote>0)&&damageTime==0&&launchLock==0){grounded=false;vy=-420;jumped=true;manualJump=true;jumpBuffer=coyote=0;}
  float oldX=x,oldY=feet;float beforeVy=vy;
  bool braking=grounded&&damageTime==0&&controlLock==0&&std::abs(vx)>40&&(axis*vx<0||axis==0);
  brakeTime=braking?brakeTime+dt:0;
  if(grounded){
   if(axis*vx<0&&controlLock==0)boost=0;
   if(axis&&controlLock==0)vx=approach(vx,axis*(boost>0?boostSpeed:normalSpeed),(axis*vx<0?950.f:boost>0?900.f:440.f)*dt);
   else if(controlLock==0)vx=approach(vx,0,330.f*dt);
  }else if(controlLock==0){
   // Air input steers; it cannot reapply the ground boost's engine acceleration.
   // Excess launch speed tapers gradually, preserving the initial momentum.
   if(std::abs(vx)>airCruise)vx=approach(vx,std::copysign(airCruise,vx),airDrag*dt);
   if(axis&&(axis*vx<normalSpeed))vx+=axis*airAcceleration*dt;
  }
  x=std::clamp(x+vx*dt,24.f,world-30);
  // Capture the S opening before a sampled floor edge can stop horizontal motion.
  // Only a low body at the actual opening is admitted; the loop keeps its stricter gate.
  if(std::abs(vx)>20&&crouch){for(int id=1;id<4;++id){
   if(!canEnterPath(id))continue;
   int dir=vx<0?-1:1;const auto& pts=path(id);auto e=dir>0?pts.front():pts.back();
   bool crossed=dir>0?oldX<=e.x&&x>=e.x:oldX>=e.x&&x<=e.x;
   if(crossed&&std::abs(oldY-e.y)<=16&&(grounded||vy>=0)&&bodyHeight()<=24){
    pathId=id;pathDirection=dir;pathSegment=0;pathOffset=0;x=e.x;feet=e.y;grounded=false;facing=dir;manualJump=false;jumpBuffer=coyote=0;return;
   }
  }}
  // Sweep the leading body edge against vertical changes between floor columns.
  // This is independent of jump direction/launch lock: rising beside a ledge is
  // not permission to enter its solid side. Match layers instead of the nearest
  // floor to the airborne feet (which could miss both sides while above them).
  if(x!=oldX){int dir=x>oldX?1:-1;float a=oldX+dir*9,b=x+dir*9;
   int begin=int(std::floor(std::min(a,b)/8))+1,end=int(std::floor(std::max(a,b)/8));
   for(int c=begin;c<=end;++c){float edge=c*8.f;
    if(c<=0||c>=1280||rampColumn(edge)||(edge>=5376&&edge<=5632)||(edge>=6144&&edge<=6400)||(edge>=6656&&edge<=6912))continue;
    int from=dir>0?c-1:c,to=dir>0?c:c-1;
    bool blocked=false;
    for(int k=0;k<referenceFloors[from][0];++k){float bottom=sample(from,k),top=-1,best=300;
     for(int j=0;j<referenceFloors[to][0];++j){float yy=sample(to,j),d=std::abs(yy-bottom);if(d<best){best=d;top=yy;}}
     if(top>=0&&bottom-top>24&&oldY>top+2&&oldY-bodyHeight()<bottom+2){blocked=true;break;}
    }
    if(blocked){x=edge-dir*9.01f;vx=0;break;}
   }
  }
  if(grounded){
   float y=support(x,oldY,38);
   // A continuous slope may rise more per substep during boost.
   // Keep a fixed ledge allowance at low speed, scaled only by actual travel.
   float climbLimit=rampColumn(x)?20.f:std::max(7.f,2.f*std::abs(x-oldX)+.01f);
   if(y>=0&&y<oldY-climbLimit){x=oldX;vx=0;}
   else if(y>=0){feet=y;
    // Orient the board to the same surface used for contact, including quarter pipes.
    float behind=support(x-20,feet,24),ahead=support(x+20,feet,24);
    float target=0;if(behind>=0&&ahead>=0){target=std::atan2(ahead-behind,40.f)*180/pi;if(std::abs(target)<8)target=0;}
    rotation=approach(rotation,std::clamp(target,-40.f,40.f),100*dt);
   }
   else{
    int c=column(x);bool wall=referenceFloors[c][0]>0;
    for(int k=0;k<referenceFloors[c][0];++k)if(floorY(x,k)>oldY)wall=false;
    if(wall){x=oldX;vx=0;}else{grounded=false;vy=0;}
   }
  }
  if(grounded&&launchLock==0){for(int id=0;id<2;++id){if(x>=rampStart(id)&&x<rampEnd(id)&&std::abs(feet-rampHeight(id,x))<8){enterRamp(id,vx,0);return;}}}
  if(!grounded){
   if(manualJump&&!held&&vy<-180)vy=-180;
   if(manualJump||vy>-220)rotation=approach(rotation,0,180*dt);
   float fallGravity=manualJump&&vy>0?1200.f:gravity;
   feet+=vy*dt+.5f*fallGravity*dt*dt;vy+=fallGravity*dt;
   {float landing=1e9;int c=column(x);for(int k=0;k<referenceFloors[c][0];++k){float y=surface(x,k);float prior=support(oldX,y,80);if(launchLock==0&&feet>=y&&((vy>=0&&oldY<=y+3)||(rampColumn(x)&&prior>=0&&oldY<=prior+3)))landing=std::min(landing,y);}
    if(landing<1e8){feet=landing;vy=0;grounded=true;manualJump=false;
     for(int id=0;id<2;++id)if(x>=rampStart(id)&&x<rampEnd(id)&&std::abs(feet-rampHeight(id,x))<8){enterRamp(id,vx,std::max(0.f,beforeVy));return;}
    }
   }
   if(!grounded&&launchLock==0){float prior=support(oldX,oldY,55),next=support(x,oldY,80);
    if(prior>=0&&next>=0&&next<prior-9&&!rampColumn(x)&&feet>next+3&&oldY>next+3){x=oldX;vx=0;}
   }
   // A final safety contact is inside the map; never drop out or restart the stage.
   if(feet>height-24){feet=height-24;vy=0;grounded=true;}
  }
  if(damageTime==0&&std::abs(vx)>20)face(vx<0?-1:1);
  fast=std::abs(vx)>(fast?450:495);wheelAngle=std::fmod(wheelAngle+(x-oldX)*19,360.f);
  bool pad=false;for(float p:pads)pad=pad||std::abs(x-p)<48;
  if(!pad)padReady=true;
  if(pad&&padReady&&grounded&&vx>0){padReady=false;boost=1.35f;vx=boostSpeed;fast=true;boosted=true;}
  if(springCooldown==0&&vy>=0&&launchLock==0)for(int si=0;si<springCount;++si){
   float sx=springs[si],cap=springCap(si);
   if(std::max(oldX,x)<sx-16||std::min(oldX,x)>sx+16)continue;
   if((oldY<=cap+3&&feet>=cap)||(grounded&&std::abs(feet-cap)<21)){
    feet=cap;grounded=false;jumpBuffer=coyote=0;vy=-620;manualJump=false;sprang=true;springPulse[si]=.24f;springCooldown=.32f;launchLock=.08f;break;
   }
  }
  if(springCooldown==0&&vx>0&&oldX+9<=sideSpringX&&x+9>=sideSpringX&&feet>sideSpringY-30&&feet-bodyHeight()<sideSpringY){
   x=sideSpringX-9;vx=-std::max(500.f,std::abs(vx)*.75f);face(-1);controlLock=.40f;springCooldown=.55f;sprang=true;boost=0;
  }
  // External loop sides are walls, not magnetic triggers. Recoil preserves gravity.
  for(auto wall:{Rock{5384,512,32,156},Rock{5584,512,40,156}}){
   if(feet<=wall.y||feet-bodyHeight()>=wall.y+wall.h)continue;
   if(oldX+9<=wall.x&&x+9>=wall.x){x=wall.x-9;vx=-240;controlLock=.25f;boost=0;grounded=false;manualJump=false;}
   else if(oldX-9>=wall.x+wall.w&&x-9<=wall.x+wall.w){x=wall.x+wall.w+9;vx=240;controlLock=.25f;boost=0;grounded=false;manualJump=false;}
  }
  // Visible rock colliders seal the unsafe lower loop corridor, in both directions.
  for(auto rock:rocks){
   if(feet<rock.y||feet-bodyHeight()>rock.y+rock.h)continue;
   if(x+9>rock.x&&x-9<rock.x+rock.w){
    if(oldY<=rock.y&&vy>=0){feet=rock.y;vy=0;grounded=true;}
    else if(oldX<rock.x){x=rock.x-9;vx=0;}
    else if(oldX>rock.x+rock.w){x=rock.x+rock.w+9;vx=0;}
    else{x=oldX;vx=0;}
   }
  }
  if(std::abs(vx)>20){for(int id=0;id<4;++id){if(!canEnterPath(id))continue;int dir=vx<0?-1:1;const auto& pts=path(id);auto entry=dir>0?pts.front():pts.back();
    bool crossing=dir>0?oldX<=entry.x&&x>=entry.x:oldX>=entry.x&&x<=entry.x;
    // Valid opening is at track height; a high early jump is never pulled into the loop.
    if(crossing&&std::abs(feet-entry.y)<=8&&(grounded||vy>=0)){
     pathId=id;pathDirection=dir;pathSegment=0;pathOffset=0;x=entry.x;feet=entry.y;grounded=false;facing=dir;fast=true;manualJump=false;break;
    }
   }
  }
  if(grounded&&x>checkpointX+700){checkpointX=x;checkpointY=feet;}
  if(x>10030&&grounded&&coins>=requiredCoins){finishing=true;boost=0;fast=false;}
 }
 int frame(float axis)const{
  (void)axis;if(damageTime>0)return 5; // 06_freando_02: recoil keeps facing the impact.
  if(crouch)return 14;
  if(!grounded&&pathId<0)return airPose;
  if(turnTime>0){int phase=std::min(3,int((.24f-turnTime)/.06f));return turnFrom>0?10+phase:13-phase;}
  if(brakeTime>0)return brakeTime<.08f?4:5;
  if(std::abs(vx)<16&&rampId<0&&pathId<0)return int(clock/.48f)%2;
  return fast?3:9; // Stable movement poses; wheel rotation supplies motion without rocking.
 }
};
