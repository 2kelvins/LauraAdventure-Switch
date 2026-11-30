#pragma once

struct Level3 {
 static constexpr int roadEnd = 1120, ditch = 1640, ditchEnd = 1890;
 static constexpr int bridge = 2270, deckEnd = 2820, beachEnd = 4050;
 static constexpr int roadY = 590, sandY = 635;
 // Boarding outside the clinic, driving off, arriving and jumping out.
 static constexpr float depart = 1.35f, cut = 2.65f, park = 4.25f, control = 5.f;
 float clock = 0, x = 450, feet = roadY, speedY = 0, camera = 0, stride = 0;
 bool grounded = true, left = false, finished = false, moving = false;

 static float fraction(float value) { return std::clamp(value, 0.f, 1.f); }
 static float floorAt(float pos) {
  if (pos >= bridge) return sandY;
  float depth = std::min(fraction((pos-ditch)/65), fraction((ditchEnd-pos)/65));
  return roadY + 45*depth;
 }
 static float boardAt(float pos) {
  if (pos >= ditch+10 && pos <= ditch+112) return roadY;
  if (pos < bridge || pos >= deckEnd) return 10000;
  int step = std::min(3, int((pos-bridge)/64)+1);
  return roadY - 17*step;
 }
 void update(float dt, float axis, bool jump, SDL_AudioDeviceID audio, Mixer& mix) {
  clock += dt;
  if (clock < control || finished) return;
  if (std::fabs(axis)<.15f) axis=0;
  moving=axis!=0;
  if (moving) left=axis<0;
  float previousFeet=feet;
  x=std::clamp(x+axis*420*dt,40.f,float(beachEnd-40));
  float floor=floorAt(x), board=boardAt(x);
  if (jump && grounded) {
   grounded=false; speedY=-650;
   play(audio,mix,laura_jump,laura_jump_count,.65f);
  }
  if (grounded && board >= feet-18) floor=std::min(floor,board);
  if (grounded && floor<=feet+18) feet=floor;
  else {
   grounded=false;
   speedY += (speedY>0?1770.f:1500.f)*dt;
   feet += speedY*dt;
   if (previousFeet<=board+1 && speedY>=0) floor=std::min(floor,board);
   if (speedY>=0 && feet>=floor) { feet=floor; speedY=0; grounded=true; }
  }
  if (grounded) stride+=std::fabs(axis)*dt*14;
  camera+=(std::clamp(x-420,0.f,float(beachEnd-SW))-camera)*std::min(1.f,dt*7);
  if (grounded && x>deckEnd+190) {
   finished=true;
   play(audio,mix,sfx_complete,sfx_complete_count,.8f);
  }
 }
 static void car(SDL_Renderer*r,float pos,int ground,int cam) {
  int x=int(pos);
  fill(r,x+37,ground-85,100,36,177,76,55,cam);
  fill(r,x+44,ground-79,39,28,157,199,201,cam);
  fill(r,x+90,ground-79,39,28,157,199,201,cam);
  // Vovo at the wheel.
  fill(r,x+108,ground-75,13,7,218,215,199,cam);
  fill(r,x+109,ground-69,12,12,184,128,91,cam);
  fill(r,x+98,ground-57,27,8,67,100,115,cam);
  fill(r,x,ground-51,182,36,187,77,52,cam);
  fill(r,x+3,ground-24,177,6,135,56,44,cam);
  fill(r,x+166,ground-45,14,8,255,220,143,cam);
  for(int offset : {24,132}) {
   fill(r,x+offset,ground-27,26,27,45,49,54,cam);
   fill(r,x+offset+7,ground-21,12,14,161,162,151,cam);
  }
 }
 void render(SDL_Renderer*r, SDL_Texture** anim,const FrameData** frames, const Level2& village, SDL_Texture** mom) const {
  int cam=int(camera);
  bool clinic=clock<cut;
  const Rect& landing=village.stairs.back();
  const float jumpTime=fraction((clock-.30f)/(depart-.30f));
  // Use the last supported stair when coming from level two, or its top landing for a direct start.
  float launchX=landing.x+8, launchFeet=landing.y;
  if(village.finished){
   for(const Rect& stair:village.stairs){
    if(village.x+26>stair.x && village.x-26<stair.x+stair.w && std::fabs(village.feet-stair.y)<3){
     launchX=village.x; launchFeet=stair.y; break;
    }
   }
  }
  int carGround=roadY;
  float clinicCamY=0;
  if(clinic) {
   cam=int(L2_W-SW);
   float initialY=village.finished?village.camY:landing.y-510;
   clinicCamY=initialY+(L2_GROUND-630-initialY)*jumpTime;
   village.drawScenery(r,mom,cam,clinicCamY,village.clock+clock,0);
   carGround=int(L2_GROUND-clinicCamY);
  } else {
   fill(r,0,0,SW,SH,171,215,225);
   fill(r,0,260,SW,135,202,229,227);
   fill(r,0,379,SW,SH-379,81,160,168);
   for(int row=0;row<4;row++) {
    int offset=(int(clock*(8+row)+camera*.14f)+row*39)%143;
    for(int wave=-offset;wave<SW;wave+=143)
     fill(r,wave,391+row*37,41+row*7,3,183,223,211);
   }
   fill(r,0,552,SW,SH-552,231,207,158);
   // Low houses frame narrow views of the sea, then give way to restinga.
   for(int house : {-120,280,690,1140,1640}) {
    int width=house<1100?350:210;
    building(r,house,348+(house>1100?48:0),width,244,222,192,157,cam);
    fill(r,house-10,338+(house>1100?48:0),width+20,16,151,91,68,cam);
   }
   for(int shrub=1960;shrub<deckEnd;shrub+=39) {
    int h=20+(shrub%27);
    fill(r,shrub,roadY-h,44,h+58,105,139,88,cam);
    fill(r,shrub+6,roadY-h-6,23,10,138,160,98,cam);
   }
   fill(r,0,roadY,roadEnd,SH-roadY,88,88,86,cam);
   fill(r,0,roadY,roadEnd,7,182,177,154,cam);
   for(int i=roadEnd;i<bridge;i+=4) {
    int y=int(floorAt(i));
    fill(r,i,y,4,SH-y,169,119,79,cam);
    fill(r,i,y,4,5,201,151,103,cam);
   }
   for(int i=roadEnd+10;i<bridge;i+=33)
    fill(r,i,floorAt(i)+13+i%17,9,3,145,97,69,cam);
   fill(r,bridge,sandY,beachEnd-bridge,SH-sandY,228,198,140,cam);
   for(int i=bridge;i<beachEnd;i+=47)
    fill(r,i,sandY+9+i%27,11,2,203,173,120,cam);
   fill(r,ditch+10,roadY,103,8,126,87,58,cam);
   fill(r,bridge-132,roadY-101,9,101,112,81,53,cam);
   fill(r,bridge-174,roadY-115,140,45,67,108,106,cam);
   label(r,"RUA 62",bridge-160,roadY-109,2,252,234,192,cam);
   label(r,"PRAIA",bridge-160,roadY-88,2,252,234,192,cam);
   for(int i=bridge;i<deckEnd;i+=16) {
    int y=int(boardAt(i));
    if((i-bridge)%64==0)fill(r,i,y,9,sandY-y,120,87,56,cam);
    int w=std::min(16,deckEnd-i);
    fill(r,i,y,w,12,130,88,54,cam);
    fill(r,i,y,w-1,4,211,166,110,cam);
   }
  }
  float carX=269, spriteX=x, spriteFeet=feet;
  bool visible=true;
  int frame=grounded?(moving?1+int(stride)%6:0):(speedY<0?8:10);
  if(clinic) {
   float t=jumpTime;
   const float parkedX=L2_W-184;
   carX=parkedX+240*fraction((clock-depart)/(cut-depart));
   spriteX=launchX+(parkedX+72-launchX)*t;
   spriteFeet=launchFeet+(L2_GROUND-48-launchFeet)*t-4*134*t*(1-t)-clinicCamY;
   visible=clock<depart;
   frame=t==0?0:(t<.32f?8:10);
  } else if(clock<control) {
   float t=fraction((clock-cut)/(park-cut));
   carX=-204+473*(1-(1-t)*(1-t));
   t=fraction((clock-park)/(control-park));
   spriteX=carX+74+107*t; spriteFeet=roadY-48*(1-t)-96*4*t*(1-t);
   visible=clock>=park; frame=t<.5f?8:10;
  }
  car(r,carX,carGround,cam);
  if(visible) {
   constexpr int padding[]={3,2,4,1,7,5,2,27,8,15,11};
   const FrameData& f=*frames[frame];
   float h=85, w=h*f.w/f.h;
   SDL_Rect dest{int(spriteX-cam-w/2),int(spriteFeet-h+h*padding[frame]/f.h),int(w),int(h)};
   SDL_RenderCopyEx(r,anim[frame],nullptr,&dest,0,nullptr,left?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
  }
 }
};
