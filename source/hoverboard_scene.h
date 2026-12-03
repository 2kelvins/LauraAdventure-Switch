#pragma once
#include "hoverboard_motion.h"
#include "hoverboard_generated.h"
#include "hoverboard_trail.h"
static SDL_Texture* hoverTextures[14]{};
static SDL_Texture* hoverWheels[14]{};
static SDL_Texture* hoverLoopTexture=nullptr;
static bool initHoverTextures(SDL_Renderer* r){
 for(int i=0;i<14;++i){
  if(!hoverTextures[i])hoverTextures[i]=loadPixelTexture(r,*hoverAssets[i],SDL_BLENDMODE_BLEND);
  if(!hoverWheels[i])hoverWheels[i]=loadPixelTexture(r,*hoverWheelAssets[i],SDL_BLENDMODE_BLEND);
  if(!hoverTextures[i]||!hoverWheels[i])return false;
 }
 if(!hoverLoopTexture){
  auto* surface=SDL_CreateRGBSurfaceWithFormat(0,426,426,32,SDL_PIXELFORMAT_RGBA8888);
  if(!surface)return false;
  SDL_FillRect(surface,nullptr,0);
  for(int y=0;y<426;++y){float dy=y-213.f;
   for(int x=0;x<426;++x){float dx=x-213.f,d=std::sqrt(dx*dx+dy*dy);
    if(d<190||d>212)continue;
    SDL_Rect pixel{x,y,1,1};Uint32 color=d<195?SDL_MapRGBA(surface->format,242,181,153,255):SDL_MapRGBA(surface->format,66,67,92,255);
    SDL_FillRect(surface,&pixel,color);
   }
  }
  hoverLoopTexture=SDL_CreateTextureFromSurface(r,surface);SDL_FreeSurface(surface);
  if(!hoverLoopTexture)return false;
  SDL_SetTextureBlendMode(hoverLoopTexture,SDL_BLENDMODE_BLEND);
 }
 return true;
}
struct HoverboardScene {
 Hoverboard board;
 HoverTrail trail;
 float camera=0,cameraY=1000, boostGlow=0, boostAmount=0;
 void update(float dt,float axis,bool jump){
  float oldRecovery=board.recovery;
  board.tick(dt,axis,jump);
  if(board.recovery>oldRecovery)trail.clear();
  int f=board.frame(axis);
  trail.add(board.x,board.feet,board.rotation,board.clock,f,f<10&&board.facing<0);
  boostGlow=board.boosted?.28f:std::max(0.f,boostGlow-dt);
  boostAmount+=(float(board.fast)-boostAmount)*std::min(1.f,dt*14);
  float target=std::clamp((board.looping?Hoverboard::loopX:board.x)-640.f+(board.looping?0.f:board.vx*.18f),0.f,Hoverboard::world-SW);
  camera+=(target-camera)*std::min(1.f,dt*6.f);
  float targetY=std::clamp((board.looping?Hoverboard::base(1):board.feet)-510.f,0.f,1080.f);
  cameraY+=(targetY-cameraY)*std::min(1.f,dt*6.f);
 }
 void render(SDL_Renderer* r,float axis)const{
  int c=int(camera),cy=int(cameraY);
  fill(r,0,0,SW,SH,158,217,234);
  fill(r,0,430,SW,290,190,232,221);
  for(int i=0;i<32;++i){int wx=80+i*235,h=100+i*29%150,y=350-h;fill(r,wx,y,137,h+370,131,180,183,int(camera*.3f));
   for(int j=0;j<4;++j)fill(r,wx+14+j*31,y+20,15,24,206,234,228,int(camera*.3f));}
  for(int l=0;l<3;++l){
   // Small cached-independent segments avoid a per-pixel draw loop.
   for(int wx=0;wx<int(Hoverboard::world);wx+=10){
    if(wx<c-10||wx>c+SW||(Hoverboard::gap(wx+5,l)||!Hoverboard::onTrack(wx+5,l)))continue;
    int y=int(Hoverboard::ground(wx+5,l))-cy;
    if(y>SH||y+55<0)continue;
    fill(r,wx,y,10,55,66,67,92,c);fill(r,wx,y,10,6,242,181,153,c);
    if((wx/70)%2==0)fill(r,wx,y+30,10,3,186,170,164,c);
   }
   for(int pad=0;pad<2;++pad){
   int bx=int(Hoverboard::boostX(l,pad)),by=int(Hoverboard::ground(bx,l))-cy;
   fill(r,bx-110,by-7,220,10,246,181,62,c);
   int dir=l==1?-1:1;
   for(int k=-1;k<=1;++k){int px=bx+k*60;line(r,px-dir*12,by-30,px,by-20,220,110,45,c);line(r,px,by-20,px-dir*12,by-10,220,110,45,c);}
   }
   int sign=int(l==1?Hoverboard::gapEnd(l)+550:Hoverboard::gapStart(l)-550),sy=int(Hoverboard::ground(sign,l))-cy;
   fill(r,sign,sy-100,5,100,80,62,110,c);fill(r,sign-60,sy-120,125,35,90,62,120,c);label(r,"B - PULE",sign-50,sy-110,2,255,230,165,c);
   int fx=int(Hoverboard::floorSpringX(l)),fy=int(Hoverboard::ground(fx,l))-cy;
   fill(r,fx-22,fy-7,44,7,95,70,120,c);
   for(int k=0;k<3;++k){line(r,fx-15,fy-9-k*5,fx+15,fy-12-k*5,255,205,70,c);}
   fill(r,fx-24,fy-26,48,7,235,100,160,c);
   if(l<2){int sx=int(Hoverboard::springX(l)),sy=int(Hoverboard::ground(sx,l))-cy,dir=l==0?1:-1;
    fill(r,sx+(dir>0?32:-52),sy-85,20,105,85,63,116,c);
    fill(r,sx-6,sy-66,12,60,232,108,171,c);
    for(int k=0;k<3;++k){int y=sy-59+k*17;line(r,sx,y,sx+dir*32,y+8,255,210,75,c);line(r,sx+dir*32,y+8,sx,y+16,255,210,75,c);}
    label(r,"MOLA",sx-32,sy-115,2,76,62,94,c);
    int jx=int(Hoverboard::jumpMarker(l)),jy=int(Hoverboard::ground(jx,l))-cy;
    fill(r,jx,jy-90,5,90,85,63,116,c);fill(r,jx-70,jy-119,145,32,85,63,116,c);
    label(r,"VOLTE E PULE",jx-63,jy-108,2,255,230,165,c);
   }
  }
  // Circular track on the middle floor, with the same radius as its physics.
  if(Hoverboard::loopX+220>c&&Hoverboard::loopX-220<c+SW){
   float cx=Hoverboard::loopX,yy=Hoverboard::base(1)-Hoverboard::loopRadius-cy;
   SDL_Rect loopRect{int(cx)-213-c,int(yy)-213,426,426};
   SDL_RenderCopy(r,hoverLoopTexture,nullptr,&loopRect);
   label(r,"LOOP",int(cx)-45,int(yy)-225,3,76,62,94,c);
  }

  int fy=int(Hoverboard::ground(Hoverboard::finishX()+40,2))-cy;
  fill(r,Hoverboard::finishX()+40,fy-150,7,150,85,60,100,c);
  fill(r,Hoverboard::finishX()+47,fy-150,95,50,235,92,165,c);label(r,"FIM",int(Hoverboard::finishX()+55),fy-138,3,255,255,255,c);
  // Reproject historical WORLD positions through today's camera. Never offset
  // copies of the current sprite: each ghost retains its own pose and rotation.
  auto rider=[&](int frame,float wx,float feet,float rotation,bool flipped,int alpha,bool ghost){
   constexpr float scale=.57f;
   int pivotX=flipped?190-hoverPivot[frame][0]:hoverPivot[frame][0];
   SDL_Rect dst{int(wx-camera-pivotX*scale),int(feet-cameraY-hoverPivot[frame][1]*scale),int(190*scale),int(200*scale)};
   SDL_Point pivot{int(pivotX*scale),int(hoverPivot[frame][1]*scale)};
   SDL_SetTextureColorMod(hoverTextures[frame],ghost?235:255,ghost?110:255,ghost?245:255);
   SDL_SetTextureAlphaMod(hoverTextures[frame],Uint8(alpha));
   SDL_RenderCopyEx(r,hoverTextures[frame],nullptr,&dst,rotation,&pivot,flipped?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
   SDL_SetTextureColorMod(hoverTextures[frame],255,255,255);SDL_SetTextureAlphaMod(hoverTextures[frame],255);
   if(!ghost&&frame<10){
    float hx=(flipped?190-hoverHub[frame][0]:hoverHub[frame][0])-pivotX,hy=hoverHub[frame][1]-hoverPivot[frame][1];
    float a=rotation*Hoverboard::pi/180,xx=wx-camera+(hx*std::cos(a)-hy*std::sin(a))*scale,yy=feet-cameraY+(hx*std::sin(a)+hy*std::cos(a))*scale;
    SDL_Rect wheel{int(xx-5),int(yy-5),11,11};
    SDL_RenderCopyEx(r,hoverWheels[frame],nullptr,&wheel,board.wheelAngle+rotation,nullptr,SDL_FLIP_NONE);
   }
  };
  if(boostAmount>.01f){
   for(int i=4;i>=1;--i){auto* h=trail.atAge(board.clock,i*.04f);if(h)rider(h->frame,h->x,h->y,h->rotation,h->flip,int(boostAmount*(78-i*13)),true);}
  }
  int f=board.frame(axis);rider(f,board.x,board.feet,board.rotation,f<10&&board.facing<0,255,false);
  if(boostGlow>0){
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);float t=1-boostGlow/.28f,rad=45+t*65;
   SDL_SetRenderDrawColor(r,255,235,255,Uint8(180*(1-t)));
   for(int j=0;j<64;++j){float a=j*.09817477f,b=(j+1)*.09817477f;SDL_RenderDrawLine(r,int(board.x-camera+rad*std::cos(a)),int(board.feet-cameraY-53+rad*.7f*std::sin(a)),int(board.x-camera+rad*std::cos(b)),int(board.feet-cameraY-53+rad*.7f*std::sin(b)));}
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
  }
  fill(r,22,20,580,94,65,55,91);label(r,"FASE 4 - CIRCUITO EM S",38,32,3,255,235,216,0);
  const char* route=board.lane==0?"1/3  SIGA PARA A DIREITA":board.lane==1?"2/3  VOLTE PARA A ESQUERDA":"3/3  SIGA ATE A BANDEIRA";
  label(r,route,38,65,2,255,220,175,0);label(r,"B: PULAR",38,88,2,255,235,216,0);
  if(board.returning)label(r,"B - SALTE PARA O PROXIMO ANDAR",330,145,3,85,50,110,0);
  else if(board.recovery>0)label(r,"TENTE OUTRA VEZ!",450,145,3,85,50,110,0);
  else if(board.fast)label(r,"TURBO!",680,40,3,90,50,110,0);
  if(board.done){fill(r,270,220,740,220,65,55,91);label(r,"PARABENS!",470,250,5,255,220,130,0);label(r,"CIRCUITO CONCLUIDO",390,315,3,255,255,255,0);label(r,"A: REINICIAR   B: MENU",370,380,3,255,220,220,0);}
 }
};
