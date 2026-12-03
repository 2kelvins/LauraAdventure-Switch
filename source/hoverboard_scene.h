#pragma once
#include "hoverboard_motion.h"
#include "hoverboard_generated.h"
static SDL_Texture* hoverTextures[14]{};
static SDL_Texture* hoverWheels[14]{};
static bool initHoverTextures(SDL_Renderer* r){
 for(int i=0;i<14;++i){
  if(!hoverTextures[i])hoverTextures[i]=loadPixelTexture(r,*hoverAssets[i],SDL_BLENDMODE_BLEND);
  if(!hoverWheels[i])hoverWheels[i]=loadPixelTexture(r,*hoverWheelAssets[i],SDL_BLENDMODE_BLEND);
  if(!hoverTextures[i]||!hoverWheels[i])return false;
 }
 return true;
}
struct HoverboardScene {
 Hoverboard board;
 float camera=0,cameraY=1000;
 void update(float dt,float axis,bool jump){
  board.tick(dt,axis,jump);
  float target=std::clamp(board.x-640.f+board.vx*.18f,0.f,Hoverboard::world-SW);
  camera+=(target-camera)*std::min(1.f,dt*6.f);
  float targetY=std::clamp(board.feet-510.f,0.f,1080.f);
  cameraY+=(targetY-cameraY)*std::min(1.f,dt*6.f);
 }
 void render(SDL_Renderer* r,float axis)const{
  int c=int(camera),cy=int(cameraY);
  fill(r,0,0,SW,SH,158,217,234);
  fill(r,0,430,SW,290,190,232,221);
  for(int i=0;i<16;++i){int wx=80+i*235,h=100+i*29%150,y=350-h;fill(r,wx,y,137,h+370,131,180,183,int(camera*.3f));
   for(int j=0;j<4;++j)fill(r,wx+14+j*31,y+20,15,24,206,234,228,int(camera*.3f));}
  for(int l=0;l<3;++l){
   // Small cached-independent segments avoid a per-pixel draw loop.
   for(int wx=0;wx<int(Hoverboard::world);wx+=10){
    if(wx<c-10||wx>c+SW||Hoverboard::gap(wx+5,l))continue;
    int y=int(Hoverboard::ground(wx+5,l))-cy;
    if(y>SH||y+55<0)continue;
    fill(r,wx,y,10,55,66,67,92,c);fill(r,wx,y,10,6,242,181,153,c);
    if((wx/70)%2==0)fill(r,wx,y+30,10,3,186,170,164,c);
   }
   int bx=int(Hoverboard::boostX(l)),by=int(Hoverboard::ground(bx,l))-cy;
   fill(r,bx-110,by-7,220,10,246,181,62,c);
   int dir=l==1?-1:1;
   for(int k=-1;k<=1;++k){int px=bx+k*60;line(r,px-dir*12,by-30,px,by-20,220,110,45,c);line(r,px,by-20,px-dir*12,by-10,220,110,45,c);}
   int sign=l==1?2400:1400,sy=int(Hoverboard::ground(sign,l))-cy;
   fill(r,sign,sy-100,5,100,80,62,110,c);fill(r,sign-60,sy-120,125,35,90,62,120,c);label(r,"B - PULE",sign-50,sy-110,2,255,230,165,c);
   if(l<2){int sx=l==0?3510:190,sy=int(Hoverboard::ground(sx,l))-cy;
    fill(r,sx-24,sy-18,48,18,232,108,171,c);
    for(int k=0;k<3;++k){line(r,sx-20,sy-20-k*9,sx+20,sy-25-k*9,255,210,75,c);}
    label(r,"MOLA",sx-35,sy-80,2,76,62,94,c);
   }
  }
  int fy=int(Hoverboard::ground(3540,2))-cy;
  fill(r,3540,fy-150,7,150,85,60,100,c);
  fill(r,3547,fy-150,95,50,235,92,165,c);label(r,"FIM",3555,fy-138,3,255,255,255,c);
  int f=board.frame(axis);bool flip=f<10&&board.facing<0;constexpr float scale=.57f;
  int pivotX=flip?190-hoverPivot[f][0]:hoverPivot[f][0];
  SDL_Rect dst{int(board.x-camera-pivotX*scale),int(board.feet-cameraY-hoverPivot[f][1]*scale),int(190*scale),int(200*scale)};
  SDL_RenderCopyEx(r,hoverTextures[f],nullptr,&dst,0,nullptr,flip?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
  // Only the circular hub rotates; the character and outer tire stay fixed.
  int hx=hoverHub[f][0],hy=hoverHub[f][1];if(flip)hx=190-hx;
  SDL_Rect wheel{dst.x+int((hx-10)*scale),dst.y+int((hy-10)*scale),int(20*scale),int(20*scale)};
  if(f<10){
   SDL_RenderCopyEx(r,hoverWheels[f],nullptr,&wheel,board.wheelAngle,nullptr,SDL_FLIP_NONE);
   float angle=board.wheelAngle*.017453293f;
   int cx=wheel.x+wheel.w/2, yy=wheel.y+wheel.h/2;
   line(r,cx,yy,cx+int(3*std::cos(angle)),yy+int(3*std::sin(angle)),155,150,160,0);
  }
  fill(r,22,20,580,94,65,55,91);label(r,"FASE 4 - CIRCUITO EM S",38,32,3,255,235,216,0);
  const char* route=board.lane==0?"1/3  SIGA PARA A DIREITA":board.lane==1?"2/3  VOLTE PARA A ESQUERDA":"3/3  SIGA ATE A BANDEIRA";
  label(r,route,38,65,2,255,220,175,0);label(r,"B: PULAR",38,88,2,255,235,216,0);
  if(board.transfer>0)label(r,"PROXIMO ANDAR!",500,145,3,85,50,110,0);
  else if(board.recovery>0)label(r,"TENTE OUTRA VEZ!",450,145,3,85,50,110,0);
  else if(board.fast)label(r,"TURBO!",680,40,3,90,50,110,0);
  if(board.done){fill(r,270,220,740,220,65,55,91);label(r,"PARABENS!",470,250,5,255,220,130,0);label(r,"CIRCUITO CONCLUIDO",390,315,3,255,255,255,0);label(r,"A: REINICIAR   B: MENU",370,380,3,255,220,220,0);}
 }
};
