#pragma once
#include "dance_generated.h"
#include "dance_game.h"
static SDL_Texture* danceTextures[27]{};
static bool initDanceTextures(SDL_Renderer*r){
 for(int i=0;i<27;++i){danceTextures[i]=loadPixelTexture(r,*danceAssets[i],SDL_BLENDMODE_BLEND);if(!danceTextures[i])return false;}
 return true;
}
static void danceOverlay(SDL_Renderer*r,float alpha){
 SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderDrawColor(r,0,0,0,Uint8(255*std::clamp(alpha,0.f,1.f)));
 SDL_Rect dst{0,0,SW,SH};SDL_RenderFillRect(r,&dst);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
}
static void danceArrow(SDL_Renderer*r,int lane,int cx,int cy,int scale,bool muted){
 static const Uint8 colors[4][3]={{228,109,219},{95,185,255},{116,224,140},{255,165,83}};
 const auto& c=colors[lane];
 // Up arrow raster, rotated into left/down/up/right. Dark outline stays legible.
 for(int y=-4;y<=4;++y)for(int x=-4;x<=4;++x){
  bool on=(y<=0 && std::abs(x)<=y+4)||(y>=0&&std::abs(x)<=1);
  if(!on)continue;
  int xx=x,yy=y;
  if(lane==0){xx=y;yy=-x;}else if(lane==1){xx=-x;yy=-y;}else if(lane==3){xx=-y;yy=x;}
  fill(r,cx+xx*scale,cy+yy*scale,scale,scale,muted?65:c[0],muted?70:c[1],muted?95:c[2]);
 }
}
static void renderDance(SDL_Renderer*r,const DanceGame& d,int menuChoice){
 int shake=d.error>0?int(std::sin(d.error*160)*8):0;
 SDL_Rect view{shake,shake,SW,SH};SDL_RenderSetViewport(r,&view);
 fill(r,0,0,SW,SH,22,27,60);fill(r,0,320,SW,270,34,80,107);
 for(int i=0;i<9;++i){int x=i*160;fill(r,x,350,75,3,93,165,183);}
 fill(r,0,550,SW,170,155,94,116);
 for(int y=570;y<SH;y+=32)fill(r,0,y,SW,2,205,137,148);
 for(int x=0;x<SW;x+=128)fill(r,x,550,2,170,205,137,148);
 for(int side:{0,1}){
  int x=side?1060:110;
  fill(r,x,367,110,190,36,32,61);fill(r,x+15,392,80,60,74,59,101);fill(r,x+15,471,80,62,74,59,101);
 }
 label(r,"DANCA EM MARICA",460,24,4,255,226,165,0);
 if(!d.won){
  for(int lane=0;lane<4;++lane){
   int x=(lane<2?380+lane*120:780+(lane-2)*120);
   danceArrow(r,lane,x,126,6,true);
   if(d.flash>0 && d.lastLane==lane)danceArrow(r,lane,x,126,6,false);
  }
  for(int i=d.next;i<d.next+5;++i){
   float due=(8+i*2)*DanceGame::beat;
   float y=126+(due-d.time)*230;
   if(y<90||y>SH+35)continue;
   int lane=DanceGame::pattern[i%16];danceArrow(r,lane,(lane<2?380+lane*120:780+(lane-2)*120),int(y),5,false);
  }
  if(d.time<4*DanceGame::beat){
   int part=std::min(3,int(d.time/DanceGame::beat));
   const char* words[]={"3","2","1","VAI!"};
   float t=std::fmod(d.time,DanceGame::beat)/DanceGame::beat;
   float opacity=std::min(1.f,t*5)*std::min(1.f,(1-t)*5);
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
   SDL_SetRenderDrawColor(r,255,231,151,Uint8(opacity*255));
   int xx=part==3?454:586;
   for(const char* c=words[part];*c;++c,xx+=108){
    const char* g=glyph(*c);
    for(int k=0;k<35&&g[k];++k)if(g[k]=='1'){
     SDL_Rect pixel{xx+(k%5)*18,257+(k/5)*18,18,18};SDL_RenderFillRect(r,&pixel);
    }
   }
   SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
  }
  label(r,d.error>0?"OPA! TENTE DE NOVO":d.streak<2?"ACERTE DUAS PARA COMECAR":"ISSO! CONTINUE!",370,650,3,255,235,214,0);
  for(int i=0;i<DanceGame::sequenceLength+1;++i)fill(r,400+i*21,616,17,8,i<d.streak?255:65,i<d.streak?207:65,i<d.streak?116:85);
 }
 int f=d.frame();float jump=d.won?std::max(0.f,std::sin(d.victory*6))*38:0;
 SDL_Rect dst{565,410-int(jump),149,168};SDL_RenderCopy(r,danceTextures[f],nullptr,&dst);
 if(d.won){
  label(r,"PARABÉNS, VOCÊ CONSEGUIU!",226,220,5,255,231,151,0);
  for(int i=0;i<32;++i){float yy=std::fmod(d.victory*100+i*47,SH);fill(r,(i*197)%SW,yy,7,9,255,Uint8(100+i*4),170);}
  fill(r,394,menuChoice==0?625:670,10,21,255,207,116);
  label(r,menuChoice==0?"> REINICIAR ESTAGIO":"REINICIAR ESTAGIO",420,625,3,255,232,195,0);
  label(r,menuChoice==1?"> MENU PRINCIPAL":"MENU PRINCIPAL",420,670,3,255,232,195,0);
 }
 SDL_RenderSetViewport(r,nullptr);
 if(d.transition<1.1f)danceOverlay(r,1-(d.transition-.55f)/.55f);
}
