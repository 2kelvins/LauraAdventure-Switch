#pragma once
#include <cstdio>
#include "hoverboard_scene.h"
#include "reference_motion.h"
#include "reference_enemies.h"
#include "reference_collectibles.h"
#include "reference_map_generated.h"
// Complete numeric HUD glyphs locally; other stages retain their existing font.
static void referenceLabel(SDL_Renderer* r,const char* text,int x,int y,int scale,Uint8 red,Uint8 green,Uint8 blue,int cam){
 for(;*text;++text,x+=6*scale){const char* bits=nullptr;
  switch(*text){
   case '4':bits="00010001100101010010111110001000010";break;
   case '5':bits="11111100001000011110000010000111110";break;
   case '7':bits="11111000010001000100010000100001000";break;
   case '8':bits="01110100011000101110100011000101110";break;
   case ':':bits="00000001000010000000001000010000000";break;
   case '/':bits="00001000010001000100010001000010000";break;
  }
  if(bits){for(int i=0;i<35;++i)if(bits[i]=='1')fill(r,x+(i%5)*scale,y+(i/5)*scale,scale,scale,red,green,blue,cam);}
  else{char one[2]={*text,0};label(r,one,x,y,scale,red,green,blue,cam);}
 }
}
static SDL_Texture* referenceCrab=nullptr;
static SDL_Texture* referenceBees[3]{};
static SDL_Texture* referenceChunks[100]{};
static bool initReferenceTextures(SDL_Renderer* r){
 if(!initHoverTextures(r))return false;
 if(!referenceCrab){
  auto* s=SDL_CreateRGBSurfaceWithFormat(0,64,40,32,SDL_PIXELFORMAT_RGBA8888);if(!s)return false;SDL_FillRect(s,nullptr,0);
  auto rect=[&](int x,int y,int w,int h,int red,int g,int b){SDL_Rect box{x,y,w,h};SDL_FillRect(s,&box,SDL_MapRGBA(s->format,red,g,b,255));};
  for(int side:{0,1}){int xx=side?45:5;rect(xx,24,14,5,73,39,57);rect(xx+(side?8:0),28,6,8,73,39,57);rect(side?48:0,6,16,14,93,40,58);rect(side?50:2,6,12,9,245,98,111);rect(side?52:4,4,4,7,255,172,127);}
  rect(14,14,36,20,73,39,57);rect(17,15,30,15,224,70,94);rect(20,16,24,5,255,136,132);
  for(int x:{22,36}){rect(x,6,7,13,73,39,57);rect(x,7,6,8,255,248,223);rect(x+2,9,3,5,50,35,62);}
  rect(26,25,12,3,83,36,65);referenceCrab=SDL_CreateTextureFromSurface(r,s);SDL_FreeSurface(s);if(!referenceCrab)return false;SDL_SetTextureBlendMode(referenceCrab,SDL_BLENDMODE_BLEND);
 }
 // Three wing poses share a fixed body and pivot; wings flap without sprite jitter.
 for(int frame=0;frame<3;++frame)if(!referenceBees[frame]){
  auto* s=SDL_CreateRGBSurfaceWithFormat(0,64,48,32,SDL_PIXELFORMAT_RGBA8888);if(!s)return false;SDL_FillRect(s,nullptr,0);
  auto rect=[&](int x,int y,int w,int h,int red,int g,int b){SDL_Rect box{x,y,w,h};SDL_FillRect(s,&box,SDL_MapRGBA(s->format,red,g,b,255));};
  auto oval=[&](int x,int y,int rx,int ry,int red,int g,int b){for(int yy=-ry;yy<=ry;++yy){int w=int(rx*std::sqrt(std::max(0.f,1.f-float(yy*yy)/(ry*ry))));rect(x-w,y+yy,w*2+1,1,red,g,b);}};
  int wy=frame==0?10:frame==1?17:22,rx=frame==0?9:frame==1?13:15,ry=frame==0?10:frame==1?7:4;
  for(int x:{23,43}){oval(x,wy,rx,ry,58,51,83);oval(x,wy-1,rx-2,ry-2,176,229,244);rect(x-3,wy-3,5,2,245,252,255);}
  rect(4,29,9,3,53,39,65);rect(8,26,7,9,53,39,65);
  oval(31,31,22,13,53,39,65);oval(31,30,19,10,255,187,48);oval(31,27,16,5,255,224,110);
  rect(20,22,5,19,65,45,65);rect(31,21,5,21,65,45,65);
  oval(49,28,10,12,53,39,65);oval(49,27,8,9,255,207,76);
  rect(46,20,5,7,255,253,235);rect(49,22,2,4,43,34,65);rect(51,33,5,2,109,49,65);
  rect(46,12,3,8,53,39,65);rect(44,10,5,3,53,39,65);rect(54,13,3,6,53,39,65);
  rect(23,42,4,5,53,39,65);rect(36,42,4,5,53,39,65);
  referenceBees[frame]=SDL_CreateTextureFromSurface(r,s);SDL_FreeSurface(s);if(!referenceBees[frame])return false;SDL_SetTextureBlendMode(referenceBees[frame],SDL_BLENDMODE_BLEND);
 }
 for(int cy=0;cy<5;++cy)for(int cx=0;cx<20;++cx){
  int id=cy*20+cx;if(referenceChunks[id])continue;
  auto* s=SDL_CreateRGBSurfaceWithFormat(0,512,256,32,SDL_PIXELFORMAT_RGBA8888);if(!s)return false;
  Uint32 colors[256]{};for(unsigned i=0;i<sizeof(referencePalette)/sizeof(referencePalette[0]);++i)colors[i]=SDL_MapRGBA(s->format,referencePalette[i][0],referencePalette[i][1],referencePalette[i][2],(referencePalette[i][0]==0&&referencePalette[i][1]==146&&referencePalette[i][2]==255)?0:255);
  for(int y=0;y<256;++y){auto* out=(Uint32*)((Uint8*)s->pixels+y*s->pitch);for(int x=0;x<512;++x){int mx=cx*512+x,my=cy*256+y,tile=referenceGrid[(my/16)*640+mx/16];out[x]=colors[referenceTiles[tile][(my%16)*16+mx%16]];}}
  referenceChunks[id]=SDL_CreateTextureFromSurface(r,s);SDL_FreeSurface(s);if(!referenceChunks[id])return false;SDL_SetTextureBlendMode(referenceChunks[id],SDL_BLENDMODE_BLEND);
 }
 return true;
}
struct ReferenceScene {
 ReferenceMotion board;ReferenceEnemies enemies;ReferenceCollectibles collectibles;HoverTrail trail;float camera=0,cameraY=700,boostAmount=0,cameraLead=0;
 void update(float dt,float axis,bool jump,bool held=true,bool duck=false){
  float previous=board.recovery,oldX=board.x,oldFeet=board.feet;board.tick(dt,axis,jump,held,duck);collectibles.update(dt,board,oldX,oldFeet);enemies.update(dt,board,oldX,oldFeet);if(enemies.hit)collectibles.scatter(board);if(board.recovery>previous)trail.clear();
  int f=board.frame(axis);trail.add(board.x,board.feet,board.rotation,board.clock,f,board.spriteFlip(f));
  boostAmount+=(float(board.fast)-boostAmount)*std::min(1.f,dt*14);
  if(board.finishing){camera=ReferenceMotion::world-640;return;}
  cameraLead+=(std::clamp(board.vx*.16f,-190.f,190.f)-cameraLead)*std::min(1.f,dt*3);
  float target=std::clamp(board.x-320.f+(board.pathId>=0?0:cameraLead),0.f,ReferenceMotion::world-640);
  camera+=(target-camera)*std::min(1.f,dt*8);
  camera=std::clamp(camera,std::clamp(board.x-530.f,0.f,ReferenceMotion::world-640),std::clamp(board.x-110.f,0.f,ReferenceMotion::world-640));
  float relative=board.feet-cameraY;
  float ty=cameraY;if(relative<180)ty=board.feet-200;else if(relative>290)ty=board.feet-290;
  else if(board.grounded)ty=board.feet-250;
  ty=std::clamp(ty,0.f,ReferenceMotion::height-360);
  cameraY+=(ty-cameraY)*std::min(1.f,dt*(board.grounded?3:8));
  cameraY=std::clamp(cameraY,std::clamp(board.feet-310.f,0.f,920.f),std::clamp(board.feet-110.f,0.f,920.f));
 }
 void render(SDL_Renderer* r,float axis)const{
  // Low-cost layered tropical landscape, independent of collision geometry.
  for(int y=0;y<SH;y+=12){float t=float(y)/SH;fill(r,0,y,SW,12,int(85+94*t),int(175+51*t),int(238-8*t));}
  auto disk=[&](int x,int y,int radius,int red,int green,int blue){for(int dy=-radius;dy<=radius;dy+=2){int w=int(std::sqrt(float(radius*radius-dy*dy)));fill(r,x-w,y+dy,w*2+1,2,red,green,blue);}};
  disk(1050-int(camera*.015f),115,42,255,236,174);
  for(int i=0;i<7;++i){int x=int(i*280-camera*.10f-board.clock*3)%1900;if(x<0)x+=1900;x-=250;int y=80+(i*47)%180-int(cameraY*.025f);disk(x,y,22,239,249,250);disk(x+28,y-9,32,239,249,250);disk(x+62,y,23,239,249,250);}
  for(int layer=0;layer<3;++layer)for(int x=0;x<SW;x+=12){
   float wx=x+camera*(.12f+layer*.10f);int top=int(340+layer*90+60*std::sin(wx*.005f+layer)+30*std::sin(wx*.011f)-cameraY*.035f);
   fill(r,x,top,12,SH-top,95-layer*17,178-layer*12,173-layer*19);
  }
  int x0=std::clamp(int(camera/512),0,19),x1=std::clamp(int((camera+640)/512),0,19);
  int y0=std::clamp(int(cameraY/256),0,4),y1=std::clamp(int((cameraY+360)/256),0,4);
  for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){SDL_Rect dst{int((x*512-camera)*2),int((y*256-cameraY)*2),1024,512};SDL_RenderCopy(r,referenceChunks[y*20+x],nullptr,&dst);}
  // Round wooden segments and rope links follow the exact spring displacement used by physics.
  for(int b=0;b<2;++b){float start=ReferenceMotion::bridgeStart[b];if(start>camera+670||ReferenceMotion::bridgeEnd[b]<camera-30)continue;
   for(int j=0;j<27;++j){float wx=start+j*8;int sx=int((wx-camera)*2),sy=int((board.surface(wx,0)-cameraY)*2);
    if(j<26){int ny=int((board.surface(wx+8,0)-cameraY)*2);line(r,sx,sy+12,sx+16,ny+12,92,53,35);line(r,sx,sy+5,sx+16,ny+5,210,165,91);}
    disk(sx,sy+9,10,96,53,32);disk(sx,sy+8,8,182,116,55);disk(sx-1,sy+7,4,223,166,88);
   }
  }
  for(float x:ReferenceMotion::pads){if(x<camera-70||x>camera+710)continue;int c=ReferenceMotion::column(x);for(int k=0;k<referenceFloors[c][0];++k){float y=ReferenceMotion::floorY(x,k);int sx=int((x-camera)*2),sy=int((y-cameraY)*2);fill(r,sx-45,sy-5,90,6,255,190,70);for(int j=-1;j<=1;++j){line(r,sx+j*27-8,sy-22,sx+j*27+4,sy-14,255,220,110);line(r,sx+j*27+4,sy-14,sx+j*27-8,sy-6,255,220,110);}}}
  for(int si=0;si<ReferenceMotion::springCount;++si){float x=ReferenceMotion::springs[si];if(x<camera-50||x>camera+690)continue;
   int sx=int((x-camera)*2),sy=int((ReferenceMotion::springCap(si)+18-cameraY)*2);
   float pulse=board.springPulse[si];int offset=pulse>.17f?10:pulse>0?-int(8*pulse/.17f):0;
   int cap=sy-36+offset;
   fill(r,sx-27,sy-9,54,9,49,43,62);fill(r,sx-22,sy-7,44,5,167,176,181);
   for(int j=0;j<3;++j){int yy=cap+12+(sy-12-cap-12)*j/3;
    line(r,sx-17,yy,sx+17,yy+4,49,43,62);line(r,sx+17,yy+4,sx-17,yy+8,49,43,62);
    line(r,sx-15,yy+1,sx+15,yy+4,255,239,164);}
   fill(r,sx-34,cap,68,14,49,43,62);fill(r,sx-30,cap+2,60,9,255,199,48);fill(r,sx-27,cap+2,54,3,255,245,173);
   if(pulse>0){line(r,sx-43,cap-7,sx-49,cap-14,255,230,105);line(r,sx+43,cap-7,sx+49,cap-14,255,230,105);}
  }
  for(auto rock:ReferenceMotion::rocks){int sx=int((rock.x-camera)*2),sy=int((rock.y-cameraY)*2),w=int(rock.w*2),h=int(rock.h*2);if(sx+w<0||sx>SW)continue;
   for(int layer=0;layer<3;++layer){int yy=sy+layer*h/3,hh=h/3+4;
    fill(r,sx+8,yy,w-16,hh,76,70,88);fill(r,sx,yy+14,w,hh-28,76,70,88);
    fill(r,sx+13,yy+5,w-26,hh-12,117+layer*7,105+layer*6,121+layer*5);
    fill(r,sx+17,yy+8,w-40,9,172,155,161);line(r,sx+20,yy+35,sx+w-20,yy+54,79,70,87);
   }
  }
  {int sx=int((ReferenceMotion::sideSpringX-camera)*2),sy=int((ReferenceMotion::sideSpringY-cameraY)*2);
   fill(r,sx-4,sy-64,17,64,49,43,62);fill(r,sx+22,sy-66,12,66,75,62,90);fill(r,sx,sy-60,9,56,255,199,48);fill(r,sx,sy-60,3,56,255,245,173);
   for(int k=0;k<4;++k){line(r,sx+9,sy-53+k*12,sx+25,sy-47+k*12,255,222,100);line(r,sx+25,sy-47+k*12,sx+9,sy-41+k*12,255,222,100);}
  }
  auto drawEnemies=[&](bool front){auto draw=[&](const ReferenceEnemies::Crab& e){if(e.state==3){if(front||e.age>.45f)return;
   int sx=int((e.x-camera)*2),sy=int((e.y-cameraY)*2)-20;
   for(int j=0;j<7;++j){float a=j*2*ReferenceMotion::pi/7;int rad=int(10+e.age*65),size=std::max(1,int(10*(1-e.age/.45f)));
    disk(sx+int(std::cos(a)*rad),sy+int(std::sin(a)*rad),size,255,219+j%2*20,234);
    if(j%2==0){int xx=sx+int(std::cos(a)*(rad+12)),yy=sy+int(std::sin(a)*(rad+12));fill(r,xx-4,yy,9,2,255,236,150);fill(r,xx,yy-4,2,9,255,236,150);}
   }return;
  }bool inFront=e.state==2&&e.front;if(front!=inFront||(e.age>1.7f&&e.state==2))return;
   float scale=ReferenceEnemies::scale(e);int w=int(64*scale),h=int((e.state==1?10:e.bee?48:40)*scale);int sx=int((e.x-camera)*2),sy=int((e.y-cameraY)*2);
   if(sx+w<0||sx-w>SW)return;
   SDL_Rect dst{sx-w/2,sy-h,w,h};
   auto* texture=e.bee?referenceBees[int(board.clock*18)%3]:referenceCrab;
   SDL_SetTextureAlphaMod(texture,e.state==2?Uint8(255*std::max(0.f,1-e.age/1.8f)):255);
   SDL_RenderCopyEx(r,texture,nullptr,&dst,e.state==2?e.age*900:0,nullptr,e.bee&&e.direction<0?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
   SDL_SetTextureAlphaMod(texture,255);
   if(e.state&&e.age<.28f)for(int j=0;j<8;++j){float a=j*ReferenceMotion::pi/4;int rad=int(15+e.age*130);fill(r,sx+int(std::cos(a)*rad),sy-15+int(std::sin(a)*rad),5,5,255,235,145);}
  };for(const auto& e:enemies.crabs)draw(e);for(const auto& e:enemies.bees)draw(e);};
  for(const auto& coin:collectibles.coins){int sx=int((coin.x-camera)*2),sy=int((coin.y-cameraY)*2);if(sx<-30||sx>SW+30)continue;
   if(!coin.taken){int rx=std::max(3,int(10*std::abs(std::cos(board.clock*5+coin.x))));
    for(int yy=-13;yy<=13;++yy){int w=int(rx*std::sqrt(std::max(0.f,1-float(yy*yy)/169)));fill(r,sx-w,sy+yy,w*2+1,1,118,68,32);}
    for(int yy=-10;yy<=10;++yy){int w=int(std::max(1,rx-2)*std::sqrt(std::max(0.f,1-float(yy*yy)/100)));fill(r,sx-w,sy+yy,w*2+1,1,255,200,51);}
    fill(r,sx-1,sy-7,2,13,255,245,158);
   }else if(coin.sparkle>0){for(int j=0;j<4;++j){float a=j*ReferenceMotion::pi/2;int radius=int(12+(1-coin.sparkle/.32f)*20);fill(r,sx+std::cos(a)*radius,sy+std::sin(a)*radius,4,4,255,238,135);}}
  }
  for(const auto& coin:collectibles.loose){if(coin.age>3.3f&&int(coin.age*15)%2)continue;
   int sx=int((coin.x-camera)*2),sy=int((coin.y-cameraY)*2);if(sx<-20||sx>SW+20)continue;
   disk(sx,sy,9,136,82,36);disk(sx,sy,7,255,204,57);fill(r,sx-1,sy-5,2,10,255,247,167);
  }
  drawEnemies(false);
  auto rider=[&](int f,float x,float feet,float rotation,bool flip,int alpha,bool ghost){
   constexpr float scale=.57f;int px=flip?190-hoverPivot[f][0]:hoverPivot[f][0];SDL_Point pivot{int(px*scale),int(hoverPivot[f][1]*scale)};
   SDL_Rect dst{int((x-camera)*2)-pivot.x,int((feet-cameraY)*2)-pivot.y,int(190*scale),int(200*scale)};
   SDL_SetTextureColorMod(hoverTextures[f],ghost?235:255,ghost?110:enemies.flash>0?120:255,ghost?245:enemies.flash>0?120:255);SDL_SetTextureAlphaMod(hoverTextures[f],Uint8(alpha));
   SDL_RenderCopyEx(r,hoverTextures[f],nullptr,&dst,rotation,&pivot,flip?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
   SDL_SetTextureColorMod(hoverTextures[f],255,255,255);SDL_SetTextureAlphaMod(hoverTextures[f],255);
   if(!ghost&&(f<10||f==14)){float hx=(flip?190-hoverHub[f][0]:hoverHub[f][0])-px,hy=hoverHub[f][1]-hoverPivot[f][1],a=rotation*ReferenceMotion::pi/180;
    float xx=(x-camera)*2+(hx*std::cos(a)-hy*std::sin(a))*scale,yy=(feet-cameraY)*2+(hx*std::sin(a)+hy*std::cos(a))*scale;
    SDL_Rect wheel{int(xx-5),int(yy-5),11,11};SDL_RenderCopyEx(r,hoverWheels[f],nullptr,&wheel,board.wheelAngle+rotation,nullptr,SDL_FLIP_NONE);
   }
  };
  for(int i=4;i>=1;--i){auto* h=trail.atAge(board.clock,i*.04f);if(h&&boostAmount>.02f)rider(h->frame,h->x,h->y,h->rotation,h->flip,int(boostAmount*(78-i*13)),true);}
  int f=board.frame(axis);rider(f,board.x,board.feet,board.rotation,board.spriteFlip(f),255,false);
  drawEnemies(true);
  int goalX=int((10050-camera)*2),goalY=int((ReferenceMotion::nearFloor(10050,1230,40)-cameraY)*2);
  if(goalX>-100&&goalX<SW+100){fill(r,goalX,goalY-160,7,160,80,55,100);fill(r,goalX+7,goalY-160,95,50,235,110,170);referenceLabel(r,"FIM",goalX+15,goalY-148,3,255,255,255,0);}
  fill(r,20,18,590,86,65,55,91);referenceLabel(r,"FASE 4 - VENTO A FAVOR",35,30,3,255,235,215,0);referenceLabel(r,"B: PULAR   BAIXO: AGACHAR",35,72,2,255,220,160,0);
  fill(r,800,28,400,9,65,55,91);fill(r,800,28,400*std::min(1.f,board.x/ReferenceMotion::world),9,245,135,200);
  fill(r,790,45,420,42,65,55,91);
  char coinText[48];std::snprintf(coinText,sizeof(coinText),"MOEDAS: %d / %d",board.coins,ReferenceMotion::requiredCoins);referenceLabel(r,coinText,820,53,3,255,230,120,0);
  if(board.x>9860&&!board.done&&board.coins<ReferenceMotion::requiredCoins){char goal[64];std::snprintf(goal,sizeof(goal),"PEGUE %d MOEDAS PARA CONCLUIR",ReferenceMotion::requiredCoins);referenceLabel(r,goal,220,150,3,85,50,110,0);}
  if(board.recovery>0)referenceLabel(r,"RETORNO AO ULTIMO PONTO",390,140,3,85,50,110,0);
  if(board.done){fill(r,270,220,740,220,65,55,91);referenceLabel(r,"PARABENS!",470,250,5,255,220,130,0);referenceLabel(r,"PERCURSO CONCLUIDO",390,315,3,255,255,255,0);referenceLabel(r,"A: REINICIAR   B: MENU",370,380,3,255,220,220,0);}
 }
};
