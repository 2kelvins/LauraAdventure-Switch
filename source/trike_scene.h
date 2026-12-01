#pragma once
#include "trike_generated.h"
static SDL_Texture* trikeTextures[10]{};
static bool initTrikeTextures(SDL_Renderer*r){
 for(int i=0;i<10;++i){trikeTextures[i]=loadPixelTexture(r,*trikeAssets[i],SDL_BLENDMODE_BLEND);if(!trikeTextures[i])return false;}
 return true;
}
static void renderTrike(SDL_Renderer*r,float t){
 if(t<0||t>=8)return;
 float x,y;int frame;
 if(t<2.8f){float u=t/2.8f;x=-200+710*u;y=30+110*u;frame=6+int(t*8)%2;}
 else if(t<3.5f){float u=(t-2.8f)/.7f;x=510+35*u;y=140-5*u;frame=int(t*10)%4;}
 else if(t<5.3f){x=545+20*std::sin((t-3.5f)*1.7f);y=135+3*std::sin(t*3);frame=8+int(t*5)%2;}
 else {float u=(t-5.3f)/2.7f;x=547+930*u*u;y=135-420*u*u;frame=4+int(t*10)%2;}
 SDL_Rect dest{int(x),int(y),192,136};SDL_RenderCopy(r,trikeTextures[frame],nullptr,&dest);
}
