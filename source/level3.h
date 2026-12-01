#pragma once

struct Level3 {
 static constexpr int roadEnd = 1120, ditch = 1640, ditchEnd = 1890;
 static constexpr int bridge = 2270, deckEnd = 2820, beachEnd = 9100;
 static constexpr int roadY = 590, sandY = 635;
 // Boarding outside the clinic, driving off, arriving and jumping out.
 static constexpr float call=1.1f, turn=4.25f, reach=4.80f, doorOpens=5.10f, duck=5.50f;
 static constexpr float seated=6.15f, leap=6.55f, boarded=7.50f, depart=7.95f;
 static constexpr float cut=9.85f, park=11.55f, exitJump=11.83f, control=12.60f;
 static constexpr int carWidth=360, carHeight=180, arrivalX=190;
 float clock = 0, x = 450, feet = roadY, speedY = 0, camera = 0, stride = 0;
 bool grounded = true, left = false, finished = false, moving = false;

 static constexpr int lagoon=3260, farBank=3870, boarding=4300, shore=7900, steps=8350, grandpa=8820;
 static constexpr float rideDuration=15.f, hopDuration=.82f;
 enum class Ride { Waiting, Surfing, Landed };
 Ride ride=Ride::Waiting;
 float riding=0, hop=0, splash=0;
 bool shell=false;
 static float fraction(float value) { return std::clamp(value, 0.f, 1.f); }
 static float floorAt(float pos) {
  if(pos>=steps) return sandY-12*std::min(4,1+int((pos-steps)/55));
  if(pos>=bridge){
   float depth=std::min(fraction((pos-lagoon)/95),fraction((farBank-pos)/95));
   return sandY+20*depth;
  }
  float depth = std::min(fraction((pos-ditch)/65), fraction((ditchEnd-pos)/65));
  return roadY + 45*depth;
 }
 static float boardAt(float pos) {
  if (pos >= ditch+10 && pos <= ditch+112) return roadY;
  if (pos < bridge || pos >= deckEnd) return 10000;
  int step = std::min(3, int((pos-bridge)/64)+1);
  return roadY - 17*step;
 }
 void update(float dt, float axis, bool jump, bool talk, SDL_AudioDeviceID audio, Mixer& mix) {
  float before=clock;
  clock += dt;
  auto crossed=[&](float cue){ return before<cue && clock>=cue; };
  if(crossed(doorOpens)||crossed(leap))carDoor(audio,mix,false);
  if(crossed(seated)||crossed(boarded)||crossed(park))carDoor(audio,mix,true);
  if (clock < control || finished) return;
  if(ride==Ride::Surfing){
   surf(dt,jump,audio,mix);
   follow(dt);
   return;
  }
  if (std::fabs(axis)<.15f) axis=0;
  moving=axis!=0;
  if (moving) left=axis<0;
  float previousFeet=feet;
  x=std::clamp(x+axis*420*dt,ride==Ride::Landed?float(shore):40.f,float(beachEnd-40));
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
  follow(dt);
  if(!shell && std::fabs(x-(farBank+90))<50 && grounded){
   shell=true;play(audio,mix,sfx_healed1,sfx_healed1_count,.7f);
  }
  if(ride==Ride::Waiting && x>=boarding){
   x=boarding;
   if(grounded && shell){ride=Ride::Surfing;left=false;moving=false;}
  }
  if(ride==Ride::Landed && grounded && std::fabs(x-grandpa)<110 && talk) {
   finished=true;
   play(audio,mix,sfx_complete,sfx_complete_count,.8f);
  }
 }
 void follow(float dt){
  camera+=(std::clamp(x-420,0.f,float(beachEnd-SW))-camera)*std::min(1.f,dt*7);
 }
 static constexpr int waves[]={boarding+920,boarding+1820,boarding+2780};
 static float surface(float pos){
  float height=0;
  for(int crest:waves){
   float d=(pos-crest)/110;
   float bump=std::max(0.f,1-d*d);
   height+=(crest==waves[0]?16:36)*bump*bump;
  }
  return sandY-height;
 }
 void surf(float dt,bool jump,SDL_AudioDeviceID audio,Mixer& mix){
  float oldX=x;
  riding=std::min(rideDuration,riding+dt);
  x=boarding+(shore-boarding)*riding/rideDuration;
  if(jump && hop<=0 && riding<rideDuration-hopDuration){
   hop=hopDuration;play(audio,mix,laura_jump,laura_jump_count,.55f);
  }
  hop=std::max(0.f,hop-dt);splash=std::max(0.f,splash-dt);
  float t=hop/hopDuration, lift=400*t*(1-t);
  feet=surface(x)-lift-5;
  for(int crest:waves)if(oldX<crest && x>=crest && lift<20)splash=.48f;
  if(riding>=rideDuration){ride=Ride::Landed;grounded=false;speedY=-210;}
 }
 static void bodyboard(SDL_Renderer*r,float x,float y,int cam,bool lifted){
  fill(r,x-46,y,90,7,217,84,71,cam);
  fill(r,x-35,y+7,68,3,145,75,62,cam);
  fill(r,x-28,y,53,3,255,209,105,cam);
  fill(r,x+40,y-(lifted?6:2),12,5,238,117,74,cam);
 }
 void beach(SDL_Renderer*r,int cam)const{
  // Clip water strips to the viewport. The sandy bed follows the walkable floor.
  for(int p=std::max(cam,lagoon);p<farBank && p<cam+SW;p+=4){
   int depth=int(floorAt(p)-sandY);
   fill(r,p,sandY,4,depth,133,197,183,cam);
   fill(r,p,sandY+depth,4,3,203,180,133,cam);
  }
  for(int p=lagoon+35;p<farBank-26;p+=54)
   fill(r,p+3*std::sin(clock*2+p),sandY+4,14,2,211,232,205,cam);
  if(!shell){
   int sx=farBank+90, sy=sandY-21+int(2*std::sin(clock*3));
   for(int i=-3;i<=3;++i){
    int h=18-3*std::abs(i);
    fill(r,sx+i*4,sy-h,4,h,234,135+8*(i%2),153,cam);
   }
   fill(r,sx-6,sy,16,4,172,91,119,cam);
  }
  for(int p=std::max(cam,boarding);p<shore && p<cam+SW;p+=5){
   int y=int(surface(p));fill(r,p,y,5,SH-y,66,153,167,cam);
   fill(r,p,y,5,y<sandY-4?5:2,211,238,221,cam);
  }
  if(ride==Ride::Waiting)bodyboard(r,boarding,sandY-5,cam,false);
  if(ride==Ride::Landed)bodyboard(r,shore-45,sandY-5,cam,false);
  if(ride==Ride::Surfing){
   bodyboard(r,x,feet,cam,hop>0||splash>0);
   if(splash>0)for(int i=0;i<5;++i)fill(r,x-40-i*8,feet-6-6*(i%3),5,4,233,247,233,cam);
  }
  // Low sandcastle beside the path.
  fill(r,3060,sandY-21,86,21,193,152,99,cam);
  for(int i=0;i<3;++i)fill(r,3062+32*i,sandY-34,18,22,217,177,117,cam);
  for(int i=0;i<4;++i){
   int px=steps+55*i,y=int(floorAt(px));
   fill(r,px,y,55,SH-y,159,146,123,cam);fill(r,px,y,55,5,209,193,162,cam);
  }
  int curb=steps+220,street=int(floorAt(curb));
  fill(r,curb,street,beachEnd-curb,SH-street,99,98,93,cam);
  fill(r,curb,street,beachEnd-curb,6,193,180,150,cam);
  building(r,curb+345,street-170,210,170,220,181,147,cam);
  fill(r,grandpa-140,street-115,188,115,169,124,86,cam);
  fill(r,grandpa-133,street-109,174,61,88,117,118,cam);
  for(int i=0;i<10;++i)fill(r,grandpa-148+i*21,street-133,21,25,208,105+(i%2)*67,86,cam);
  SDL_Rect npc{grandpa-cam-62,street-136,124,140};
  travelSprite(r,int(clock*2)%7==0?Idle2:Idle1,npc,true);
 }
 static void car(SDL_Renderer*r,int pose,float pos,int ground,int cam,float distance){
  SDL_Rect dst{int(pos)-cam,ground-carHeight+4,carWidth,carHeight};
  travelSprite(r,pose,dst);
  if(distance>0){
   double angle=distance*180/(3.14159*26);
   for(int i=0;i<2;++i){
    int cx=i?307:92;
    SDL_Rect hub{dst.x+(cx-18)*carWidth/400,dst.y+148*carHeight/200,37*carWidth/400,37*carHeight/200};
    travelSprite(r,RearHub+i,hub,false,angle);
   }
  }
 }
 void render(SDL_Renderer*r, SDL_Texture** anim,const FrameData** frames, const Level2& village, SDL_Texture** mom) const {
  int cam=int(camera);
  bool clinic=clock<cut;
  const Rect& landing=village.stairs.back();
  const float jumpTime=fraction((clock-leap)/(boarded-leap));
  // Use the last supported stair when coming from level two, or its top landing for a direct start.
  float launchX=landing.x+8, launchFeet=landing.y;
  if(village.finished){
   for(const Rect& stair:village.stairs){
    if(village.x+26>stair.x && village.x-26<stair.x+stair.w && std::fabs(village.feet-stair.y)<3){
     launchX=village.x; launchFeet=stair.y; break;
    }
   }
  }
  const float parkedX=L2_W-184;
  int carGround=roadY;
  float clinicCamY=0;
  if(clinic) {
   cam=int(parkedX+(carWidth-SW)*.5f);
   clinicCamY=L2_GROUND-630;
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
   beach(r,cam);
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
  float carX=arrivalX, spriteX=x, spriteFeet=feet, distance=0;
  int carPose=Driving;
  bool visible=true;
  int frame=grounded?(moving?1+int(stride)%6:0):(speedY<0?8:10);
  if(clinic) {
   float t=jumpTime;
   float leave=fraction((clock-depart)/(cut-depart));
   carX=parkedX+(cam+SW+32-parkedX)*leave*leave;
   distance=carX-parkedX;
   carPose=clock<doorOpens?Closed:clock<seated?Open:Driving;
   spriteX=launchX+(parkedX+108-launchX)*t;
   spriteFeet=launchFeet+(L2_GROUND-48-launchFeet)*t-4*134*t*(1-t)-clinicCamY;
   visible=clock<boarded;
   frame=t==0?0:(t<.32f?8:10);
  } else if(clock<control) {
   float t=fraction((clock-cut)/(park-cut));
   carX=-carWidth+(arrivalX+carWidth)*(1-(1-t)*(1-t));
   distance=t<1?carX+carWidth:0;
   t=fraction((clock-exitJump)/(control-exitJump));
   spriteX=carX+108+(450-arrivalX-108)*t; spriteFeet=roadY-48*(1-t)-96*4*t*(1-t);
   visible=clock>=exitJump; frame=t<.5f?8:10;
  }
  if(!clinic)car(r,carPose,carX,carGround,cam,distance);
  if(visible) {
   if(ride==Ride::Surfing)frame=hop>0?8:splash>0?11:0;
   constexpr int padding[]={3,2,4,1,7,5,2,27,8,15,11,47};
   const FrameData& f=*frames[frame];
   float h=85, w=h*f.w/f.h;
   SDL_Rect dest{int(spriteX-cam-w/2),int(spriteFeet-h+h*padding[frame]/f.h),int(w),int(h)};
   SDL_RenderCopyEx(r,anim[frame],nullptr,&dest,0,nullptr,left?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
  }
  if(!clinic && x>lagoon && x<farBank && feet>sandY){
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
   SDL_SetRenderDrawColor(r,131,195,178,140);
   SDL_Rect wash{int(x)-cam-22,sandY,44,int(feet-sandY)};
   SDL_RenderFillRect(r,&wash);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
   fill(r,x-22,sandY,44,2,213,234,209,cam);
  }
  if(!finished && x>deckEnd && clock>=control){
   const char* hint=!shell?"PEGUE A CONCHA ROSA":ride==Ride::Waiting?"SUBA NA PRANCHA":
      ride==Ride::Surfing?"B - SALTAR":std::fabs(x-grandpa)<110?"Y - FALAR COM VOVO":"ENCONTRE O VOVO";
   fill(r,22,22,30+int(std::strlen(hint))*18,45,39,76,84);
   label(r,hint,36,33,3,255,241,204,0);
  }
  if(clinic){
   // Laura lands behind the rear door; Grandpa stands in front of the driver's door.
   car(r,carPose,carX,carGround,cam,distance);
   if(clock<seated){
    int pose=Idle1;
    if(clock<call)pose=int(clock*3)%3==1?Idle2:Idle1;
    else if(clock<turn)pose=Call1+int((clock-call)*4)%3;
    else if(clock>=duck)pose=Duck;
    else if(clock>=reach)pose=Reach;
    SDL_Rect person{int(parkedX-cam+132),carGround-140+4,124,140};
    travelSprite(r,pose,person,clock<turn);
    if(clock>=call && clock<turn){
     SDL_Rect bubble{person.x+85,person.y-42,52,58};
     if(mom[4])SDL_RenderCopy(r,mom[4],nullptr,&bubble);
     fill(r,336,36,608,62,35,63,84);
     label(r,"VAMOS, LAURINHA, PRA MARICÁ!",382,55,3,255,234,197,0);
    }
   }
  }
 }
};
