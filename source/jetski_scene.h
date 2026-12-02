#pragma once
#include "jetski_generated.h"
static SDL_Texture* jetskiTextures[10]{};
static bool initJetskiTextures(SDL_Renderer*r){
 for(int i=0;i<10;++i){jetskiTextures[i]=loadPixelTexture(r,*jetskiAssets[i],SDL_BLENDMODE_BLEND);if(!jetskiTextures[i])return false;}
 return true;
}
static void renderJetski(SDL_Renderer*r,float t){
 if(t<0||t>=7)return;
 float x=SW+100-t*(SW+300)/7;
 int frame=int(t*8)%4;
 if(t>=2.6f&&t<4.2f)frame=8+int(t*5)%2;
 else if(t>=4.2f&&t<4.7f)frame=6+int(t*8)%2;
 else if(t>=4.7f)frame=4+int(t*8)%2;
 SDL_Rect dst{int(x),int(390+2*std::sin(t*4)),144,90};
 // Supplied art faces right; the established background route goes left.
 SDL_RenderCopyEx(r,jetskiTextures[frame],nullptr,&dst,0,nullptr,SDL_FLIP_HORIZONTAL);
}
