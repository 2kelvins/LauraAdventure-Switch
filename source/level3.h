#pragma once

struct Level3 {
 static constexpr int roadEnd = 1120, ditch = 1640, ditchEnd = 1890;
 static constexpr int bridge = 2270, deckEnd = 2820, beachEnd = 12100;
 static constexpr int roadY = 590, sandY = 635;
 // Boarding outside the clinic, driving off, arriving and jumping out.
 static constexpr float call=1.1f, turn=4.25f, reach=4.80f, doorOpens=5.10f, duck=5.50f;
 static constexpr float seated=6.15f, leap=6.55f, boarded=7.50f, depart=7.95f;
 static constexpr float cut=9.85f, park=11.55f, exitJump=11.83f, control=12.60f;
 static constexpr int carWidth=360, carHeight=180, arrivalX=190;
 float clock = 0, x = 450, feet = roadY, speedY = 0, camera = 0, stride = 0;
 bool grounded = true, left = false, finished = false, moving = false;

 static constexpr int lagoon=3260, farBank=3870, boarding=6200, shore=10100, steps=10500;
 static constexpr int lastKiosk=steps+220+910, kiosk=lastKiosk+90;
 static constexpr float rideDuration=12.f, hopDuration=.82f;
 enum class Ride { Waiting, Surfing, AutoJump, BigWave, Landed };
 Ride ride=Ride::Waiting;
 float riding=0, hop=0, splash=0;
 bool shell=false;
 DanceGame dance;
 struct Crab {float lo,hi;bool alive=true;float flatX=0,burst=0;};
 std::array<Crab,4> crabs{{{3000,3200},{3990,4320},{4720,5000},{5440,5770}}};
 // Climb right, then double back above the lower platforms toward the lagoon.
 static constexpr Rect platforms[]={{4160,555,160,12},{4380,465,160,12},{4600,375,180,12},
                                    {4380,285,160,12},{4160,195,160,12},{3940,195,160,12}};
 static constexpr float fallDamageHeight=300;
 float fallPeak=roadY;
 static constexpr int lagoon2=4900, bank2=5480, shellX=4020, shellY=195;
 static constexpr int shovel=10300, tunnelExit=2690;
 float hurt=0, knock=0, dig=-1, finale=0, fishDelay=0;
 float damageFlash=0, airOffset=0, sandBurst=0, jetski=-1;
 float finalFishJump=-1, finalFishBurst=0, waveStart=0, waveStartFeet=0;
 bool finalFishGone=false;
 float trike=-1, autoTime=0, autoStartX=0, autoStartFeet=0;
 static constexpr int finalFish=shore-800;
 static void pop(SDL_AudioDeviceID audio,Mixer& mix){
  static const auto clip=[](){
   std::array<int16_t,7200> a{};
   for(size_t i=0;i<a.size();++i){
    float t=i/48000.f;
    a[i]=int16_t(18000*std::sin(6.283185f*(490*t-1200*t*t))*std::exp(-38*t));
   }
   return a;
  }();
  play(audio,mix,clip.data(),int(clip.size()),.7f);
 }
 void startWave(SDL_AudioDeviceID audio,Mixer& mix){
  ride=Ride::BigWave;finale=0;hop=0;waveStart=x;waveStartFeet=feet;
  play(audio,mix,laura_jump,laura_jump_count,.6f);
 }

 float crabX(const Crab& c)const{
  float span=c.hi-c.lo, t=std::fmod(clock*65,2*span);
  return c.lo+(t<span?t:2*span-t);
 }
 bool shallow(float pos)const{return (pos>lagoon&&pos<farBank)||(pos>lagoon2&&pos<bank2);}

 static float fraction(float value) { return std::clamp(value, 0.f, 1.f); }
 static float floorAt(float pos) {
  if(pos>=steps) return sandY-12*std::min(4,1+int((pos-steps)/55));
  if(pos>=bridge){
   float depth=std::min(fraction((pos-lagoon)/95),fraction((farBank-pos)/95));
   float second=std::min(fraction((pos-lagoon2)/95),fraction((bank2-pos)/95));
   return sandY+20*std::max(depth,second);
  }
  float depth = std::min(fraction((pos-ditch)/65), fraction((ditchEnd-pos)/65));
  return roadY + 45*depth;
 }
 static float boardAt(float pos,float minY=-10000) {
  float top=10000;
  auto consider=[&](float y){if(y>=minY)top=std::min(top,y);};
  if(pos>=ditch+10 && pos<=ditch+112)consider(roadY);
  for(const auto& p:platforms)if(pos>=p.x && pos<=p.x+p.w)consider(p.y);
  if(pos>=bridge && pos<deckEnd){
   int step=std::min(3,int((pos-bridge)/64)+1);consider(roadY-17*step);
  }
  return top;
 }
 bool atDanceKiosk()const{return ride==Ride::Landed && grounded && std::fabs(x-kiosk)<=102;}
 void update(float dt, float axis, bool jump, bool talk, SDL_AudioDeviceID audio, Mixer& mix) {
  float before=clock;
  clock += dt;
  auto crossed=[&](float cue){ return before<cue && clock>=cue; };
  if(crossed(doorOpens)||crossed(leap))carDoor(audio,mix,false);
  if(crossed(seated)||crossed(boarded)||crossed(park))carDoor(audio,mix,true);
  if (clock < control || finished) return;
  hurt=std::max(0.f,hurt-dt);
  damageFlash=std::max(0.f,damageFlash-dt);
  sandBurst=std::max(0.f,sandBurst-dt);
  finalFishBurst=std::max(0.f,finalFishBurst-dt);
  for(auto& crab:crabs)crab.burst=std::max(0.f,crab.burst-dt);
  if(jetski<0 && x>boarding-300)jetski=0;
  if(jetski>=0)jetski+=dt;
  if(trike<0 && ride==Ride::Surfing)trike=0;
  if(trike>=0)trike+=dt;
  if(dig>=0){
   float old=dig;dig+=dt;
   if(old<.55f && dig>=.55f){
    x=tunnelExit;feet=sandY+55;speedY=-300;grounded=false;
    ride=Ride::Waiting;riding=hop=splash=fishDelay=finale=0;
    knock=0;hurt=0;damageFlash=0;airOffset=0;
    finalFishGone=false;finalFishJump=-1;finalFishBurst=0;
    for(auto& crab:crabs){crab.alive=true;crab.burst=0;}
    sandBurst=1.2f;camera=std::clamp(x-420,0.f,float(beachEnd-SW));
   }
   if(dig>=.55f)feet=sandY+55*(1-fraction((dig-.55f)/.55f));
   if(dig>=1.1f){dig=-1;feet=sandY;fallPeak=feet;speedY=-300;grounded=false;}
   return;
  }
  if(ride==Ride::Landed && grounded && std::fabs(x-shovel)<85 && talk){dig=0;return;}
  if(ride==Ride::AutoJump){
   autoTime=std::min(1.7f,autoTime+dt);
   if(autoTime<.45f){
    float u=autoTime/.45f;x=autoStartX+(finalFish-130-autoStartX)*u;
    feet=autoStartFeet+(surface(x)-5-autoStartFeet)*u;
   }else{
    float u=fraction((autoTime-.45f)/1.25f);
    x=finalFish-130+270*u;
    feet=(sandY-40)*(1-u)+(sandY-170)*u-4*155*u*(1-u);
    finalFishJump=(autoTime-.45f)/1.25f;
   }
   if(autoTime>=1.7f){
    finalFishGone=true;ride=Ride::BigWave;finale=0;hop=0;waveStart=x;waveStartFeet=feet;
   }
   follow(dt);return;
  }
  if(ride==Ride::BigWave){
   finale=std::min(4.f,finale+dt);
   float t=finale/4;
   x=waveStart+(shore-waveStart)*t;
   float settle=fraction(finale/.6f);
   settle=settle*settle*(3-2*settle);
   feet=waveStartFeet*(1-settle)+(surface(x)-5)*settle;
   if(finale>=4){ride=Ride::Landed;feet=sandY;grounded=true;speedY=0;}
   follow(dt);return;
  }
  if(ride==Ride::Surfing){
   surf(dt,axis,jump,audio,mix);
   follow(dt);
   return;
  }
  if (std::fabs(axis)<.15f) axis=0;
  if(hurt>.55f)axis=0;
  moving=axis!=0;
  if (moving) left=axis<0;
  float previousFeet=feet;
  if(grounded)fallPeak=feet;
  x=std::clamp(x+(axis*420+knock)*dt,ride==Ride::Landed?float(shore):40.f,float(beachEnd-40));
  knock*=std::max(0.f,1-6*dt);
  float floor=floorAt(x), board=boardAt(x,previousFeet-(grounded?18.f:1.f));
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
   fallPeak=std::min(fallPeak,feet);
   // Resolve a downward crossing of a live crab before the ground impact.
   bool stomped=false;
   if(speedY>=0)for(auto& crab:crabs){
    if(!crab.alive)continue;
    float cx=crabX(crab),top=floorAt(cx)-22;
    if(std::fabs(x-cx)<=40 && previousFeet<=top+8 && feet>=top && top<=floor){
     crab.alive=false;crab.flatX=cx;crab.burst=.5f;feet=top;speedY=-440;
     fallPeak=top;stomped=true;pop(audio,mix);break;
    }
   }
   if(!stomped && speedY>=0 && feet>=floor){
    feet=floor;speedY=0;grounded=true;
    bool waterLanding=shallow(x)&&std::fabs(feet-floorAt(x))<1;
    if(feet-fallPeak>fallDamageHeight && !waterLanding && hurt==0){
     hurt=.7f;damageFlash=.13f;
     play(audio,mix,sfx_damaged1,sfx_damaged1_count,.55f);
    }
    fallPeak=feet;
   }
  }
  if(grounded)stride+=std::fabs(axis)*dt*14;
  for(auto& crab:crabs){
   if(!crab.alive)continue;
   float cx=crabX(crab),top=floorAt(cx)-22;
   if(std::fabs(x-cx)>40 || feet<top || feet-70>top+26)continue;
   if(hurt==0){
    hurt=1.1f;damageFlash=.13f;knock=x<cx?-330:330;speedY=-260;grounded=false;
    fallPeak=feet;
    play(audio,mix,sfx_damaged1,sfx_damaged1_count,.55f);
   }
  }
  follow(dt);
  if(!shell && std::fabs(x-shellX)<40 && std::fabs(feet-shellY)<28){
   shell=true;play(audio,mix,sfx_healed1,sfx_healed1_count,.7f);
  }
  if(ride==Ride::Waiting && x>=boarding){
   x=boarding;
   if(grounded && shell){ride=Ride::Surfing;left=false;moving=false;}
  }
  if(atDanceKiosk() && talk) {
   dance.active=true;
  }
 }
 void follow(float dt){
  camera+=(std::clamp(x-420,0.f,float(beachEnd-SW))-camera)*std::min(1.f,dt*7);
 }
 static constexpr int waves[]={boarding+920,boarding+1820,boarding+2780};
 float surface(float pos)const{
  float height=0;
  for(int crest:waves){
   float age=std::fmod(clock+(crest-waves[0])*.003f,6.f)/6.f;
   float movingCrest=crest-280+560*age;
   float d=(pos-movingCrest)/110;
   float bump=std::max(0.f,1-d*d);
   height+=(crest==waves[0]?24:46)*bump*bump*std::pow(std::sin(3.14159265f*age),2);
  }
  if(ride==Ride::Surfing || ride==Ride::AutoJump){
   float d=(pos-(finalFish-130))/100;
   height=std::max(height,35*std::max(0.f,1-d*d));
  }
  if(ride==Ride::AutoJump){
   float d=(pos-(finalFish+140))/210;
   height=std::max(height,165*fraction((autoTime-.45f)/1.25f)*std::max(0.f,1-d*d));
  }
  if(ride==Ride::BigWave){
   float t=finale/4;
   float crest=waveStart+(shore-waveStart)*t;
   float d=(pos-crest)/210;
   height=std::max(height,165*(1-t)*std::max(0.f,1-d*d));
  }
  if(pos>shore-160)height*=fraction((shore-pos)/160);
  return sandY-height;
 }
 void surf(float dt,float axis,bool jump,SDL_AudioDeviceID audio,Mixer& mix){
  float oldX=x;
  fishDelay=std::max(0.f,fishDelay-dt);
  riding=std::min(rideDuration,riding+dt*(fishDelay>0?.4f:1.f));
  if(hop>0)airOffset=std::clamp(airOffset+axis*125*dt,-90.f,90.f);
  else airOffset*=std::max(0.f,1-3*dt);
  x=boarding+(shore-720-boarding)*riding/rideDuration+airOffset;
  if(jump && hop<=0 && riding<rideDuration-hopDuration){
   hop=hopDuration;play(audio,mix,laura_jump,laura_jump_count,.55f);
  }
  hop=std::max(0.f,hop-dt);splash=std::max(0.f,splash-dt);
  float t=hop/hopDuration, lift=400*t*(1-t);
  feet=surface(x)-lift-5;
  for(int fish: {boarding+600,boarding+1450,boarding+2310}){
   if(oldX<fish && x>=fish && lift<28 && fishDelay==0){
    riding=std::max(0.f,riding-.32f);x=boarding+(shore-720-boarding)*riding/rideDuration;
    fishDelay=.9f;splash=.5f;
    play(audio,mix,sfx_damaged1,sfx_damaged1_count,.5f);
   }
  }
  if(x>=finalFish-260){
   ride=Ride::AutoJump;autoTime=0;autoStartX=x;autoStartFeet=feet;hop=0;airOffset=0;
   play(audio,mix,laura_jump,laura_jump_count,.55f);
  }
 }
 static void particles(SDL_Renderer*r,float px,float py,float life,int cam,bool sand){
  if(life<=0)return;
  float t=1-life;
  for(int i=0;i<10;++i){
   float dir=i%2?1.f:-1.f;
   float xx=px+dir*(12+t*(35+i*6));
   float yy=py-t*(85+i*8)+120*t*t;
   fill(r,xx,yy,sand?5:7,sand?4:5,sand?225:255,sand?190:227,sand?130:186,cam);
  }
 }
 static void bodyboard(SDL_Renderer*r,float x,float y,int cam,bool lifted){
  fill(r,x-46,y,90,7,217,84,71,cam);
  fill(r,x-35,y+7,68,3,145,75,62,cam);
  fill(r,x-28,y,53,3,255,209,105,cam);
  fill(r,x+40,y-(lifted?6:2),12,5,238,117,74,cam);
 }
 static void drawFish(SDL_Renderer*r,float x,float y,int cam){
  // Compact oval body and an unmistakable forked tail, facing left.
  fill(r,x-14,y+4,28,12,222,153,79,cam);
  fill(r,x-9,y,18,20,239,179,97,cam);
  for(int i=0;i<10;++i)fill(r,x+10+i,y+9-i,2,2+2*i,202,112,64,cam);
  fill(r,x-9,y+4,6,6,255,244,210,cam);fill(r,x-9,y+5,3,3,32,47,58,cam);
  fill(r,x-1,y+10,7,3,179,102,58,cam);
  fill(r,x-2,y-4,6,5,202,112,64,cam);
 }
 void beach(SDL_Renderer*r,int cam)const{
  // Clip water strips to the viewport. The sandy bed follows the walkable floor.
  for(int p=std::max(cam,lagoon);p<bank2 && p<cam+SW;p+=4){
   if(!shallow(p))continue;
   int depth=int(floorAt(p)-sandY);
   fill(r,p,sandY,4,depth,133,197,183,cam);
   fill(r,p,sandY+depth,4,3,203,180,133,cam);
  }
  for(int p=lagoon+35;p<farBank-26;p+=54)
   fill(r,p+3*std::sin(clock*2+p),sandY+4,14,2,211,232,205,cam);
  if(!shell){
   int sx=shellX, sy=shellY-21+int(2*std::sin(clock*3));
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
  if(ride==Ride::Surfing || ride==Ride::AutoJump || ride==Ride::BigWave){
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

  for(int px:{curb+220,curb+680,lastKiosk}){
   fill(r,px,street-120,180,120,172,127,87,cam);
   fill(r,px+12,street-104,156,61,78,116,113,cam);
   for(int i=0;i<10;++i)fill(r,px-10+i*20,street-140,20,24,211,110+(i%2)*60,85,cam);
  }
  // The final kiosk is the dance venue. Equipment is decorative, not an obstacle.
  fill(r,lastKiosk-4,street-174,188,29,43,43,78,cam);
  label(r,"KARAOKE",lastKiosk+28,street-168,3,255,226,139,cam);
  for(int sx:{lastKiosk-46,lastKiosk+190}){
   fill(r,sx,street-76,36,76,32,35,53,cam);
   fill(r,sx+4,street-71,28,67,65,60,91,cam);
   for(int yy:{street-57,street-24}){
    fill(r,sx+7,yy-10,22,22,25,28,43,cam);
    fill(r,sx+12,yy-5,12,12,111,114,146,cam);
    fill(r,sx+15,yy-2,6,6,45,49,70,cam);
   }
  }
  fill(r,lastKiosk+51,street-105,78,46,32,35,53,cam);
  fill(r,lastKiosk+57,street-99,66,34,111,207,216,cam);
  fill(r,lastKiosk+68,street-89,39,3,247,246,214,cam);
  fill(r,lastKiosk+68,street-81,26,3,249,199,111,cam);
  fill(r,lastKiosk+85,street-59,10,48,47,52,68,cam);
  fill(r,lastKiosk+68,street-11,44,7,47,52,68,cam);
  // Microphone and stand beside the karaoke screen.
  fill(r,lastKiosk+145,street-65,4,58,51,58,71,cam);
  fill(r,lastKiosk+135,street-7,24,5,51,58,71,cam);
  fill(r,lastKiosk+138,street-72,17,8,52,55,72,cam);
  fill(r,lastKiosk+134,street-75,10,13,197,207,209,cam);
  for(int px:{curb+60,curb+440}){
   for(int row=0;row<3;++row)fill(r,px,street-57+row*10,125,7,144,92,53,cam);
   fill(r,px-5,street-27,135,9,180,124,70,cam);
   fill(r,px+9,street-18,8,18,62,67,65,cam);fill(r,px+108,street-18,8,18,62,67,65,cam);
  }
  for(const auto& p:platforms){
   for(int px=int(p.x);px<p.x+p.w;px+=16)fill(r,px,p.y,15,12,183,135,82,cam);
   fill(r,p.x+12,p.y+12,9,sandY-p.y,119,86,55,cam);
   fill(r,p.x+p.w-21,p.y+12,9,sandY-p.y,119,86,55,cam);
  }
  for(const auto& crab:crabs)if(!crab.alive){
   float y=floorAt(crab.flatX);
   fill(r,crab.flatX-29,y-6,58,6,194,88,63,cam);
   fill(r,crab.flatX-17,y-9,34,4,222,117,80,cam);
   for(int side:{-1,1}){
    fill(r,crab.flatX+side*11,y-12,7,2,44,44,49,cam);
   }
   particles(r,crab.flatX,y-12,crab.burst/.5f,cam,false);
  }else{
   float cx=crabX(crab), y=floorAt(cx);
   fill(r,cx-21,y-20,42,16,196,81,54,cam);
   for(int side:{-1,1}){
    fill(r,cx+side*30-5,y-31,12,14,216,98,62,cam);
    for(int leg=0;leg<3;++leg)fill(r,cx+side*(18+leg*4),y-9+leg*3,9,3,127,65,49,cam);
    fill(r,cx+side*9,y-26,5,8,255,222,169,cam);fill(r,cx+side*9,y-26,3,3,39,45,48,cam);
   }
  }
  for(int fish:{boarding+600,boarding+1450,boarding+2310})
   drawFish(r,fish,surface(fish)-17,cam);
  if(!finalFishGone && finalFishJump>=0)
   drawFish(r,finalFish,sandY-17-70*std::sin(3.14159f*fraction(finalFishJump)),cam);
  particles(r,finalFish,surface(finalFish)-40,finalFishBurst/.65f,cam,false);
  int moundY=int(floorAt(shovel));
  fill(r,shovel-37,moundY-12,75,12,199,167,113,cam);
  fill(r,shovel-22,moundY-22,44,13,219,190,137,cam);
  fill(r,shovel+18,moundY-65,6,52,133,93,58,cam);
  fill(r,shovel+11,moundY-24,21,19,121,151,151,cam);
  fill(r,shovel+11,moundY-73,21,8,133,93,58,cam);
  fill(r,tunnelExit-28,sandY-2,56,7,104,81,56,cam);
  for(int side:{-1,1}){
   fill(r,tunnelExit+side*37-17,sandY-10,34,15,205,170,114,cam);
   fill(r,tunnelExit+side*37-10,sandY-17,20,9,229,195,137,cam);
  }
  particles(r,tunnelExit,sandY-14,sandBurst/1.2f,cam,true);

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
   renderJetski(r,jetski);
   renderTrike(r,trike);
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
   fill(r,bridge-174,roadY-115,195,55,67,108,106,cam);
   label(r,"RUA 62",bridge-136,roadY-109,2,252,234,192,cam);
   label(r,"PRAIA",bridge-136,roadY-88,2,252,234,192,cam);
   for(int row=0;row<2;++row){
    int ax=row?bridge-6:bridge-162,ay=roadY-103+row*21,dir=row?1:-1;
    fill(r,ax-8,ay,17,3,252,234,192,cam);
    for(int k=0;k<6;++k)fill(r,ax+dir*(8-k),ay-k,3,3+2*k,252,234,192,cam);
   }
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
   if(ride==Ride::AutoJump)frame=autoTime<.45f?11:8;
   if(ride==Ride::BigWave)frame=11;
   constexpr int padding[]={3,2,4,1,7,5,2,27,8,15,11,47};
   const FrameData& f=*frames[frame];
   float h=85, w=h*f.w/f.h;
   SDL_Rect dest{int(spriteX-cam-w/2),int(spriteFeet-h+h*padding[frame]/f.h),int(w),int(h)};
   if(damageFlash>0)SDL_SetTextureColorMod(anim[frame],255,155,155);
   SDL_RenderCopyEx(r,anim[frame],nullptr,&dest,0,nullptr,left?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
   if(damageFlash>0)SDL_SetTextureColorMod(anim[frame],255,255,255);
  }
  if(!clinic && shallow(x) && feet>sandY){
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
   SDL_SetRenderDrawColor(r,131,195,178,140);
   SDL_Rect wash{int(x)-cam-22,sandY,44,int(feet-sandY)};
   SDL_RenderFillRect(r,&wash);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
   fill(r,x-22,sandY,44,2,213,234,209,cam);
  }
  if(!finished && x>deckEnd && clock>=control){
   const char* hint=!shell?"PEGUE A CONCHA ROSA":ride==Ride::Waiting?"SUBA NA PRANCHA":
      ride==Ride::Surfing?"B - SALTAR OS PEIXES":(ride==Ride::AutoJump||ride==Ride::BigWave)?"SEGURA FIRME!":
      std::fabs(x-shovel)<85?"Y - CAVAR DE VOLTA":atDanceKiosk()?"Y - DANCAR NO KARAOKE":"SIGA ATE O QUIOSQUE";
   fill(r,22,22,30+int(std::strlen(hint))*18,45,39,76,84);
   label(r,hint,36,33,3,255,241,204,0);
  }
  if(dig>=.55f)fill(r,tunnelExit-45,sandY+5,90,75,228,198,140,cam);
  if(dig>=0){
   float opacity=dig<.55f?fraction(dig/.55f):1-fraction((dig-.55f)/.55f);
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
   SDL_SetRenderDrawColor(r,0,0,0,Uint8(opacity*255));
   SDL_Rect overlay{0,0,SW,SH};SDL_RenderFillRect(r,&overlay);
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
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



