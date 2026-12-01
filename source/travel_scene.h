#pragma once
#include "travel_generated.h"

enum TravelPose { Idle1, Idle2, Call1, Call2, Call3, Reach, Duck, Closed, Open, Driving, RearHub, FrontHub, TravelCount };
static SDL_Texture* travelTextures[TravelCount]{};
static_assert(sizeof(travelAssets)/sizeof(travelAssets[0])==TravelCount);
static bool initTravelTextures(SDL_Renderer* r){
 for(int i=0;i<TravelCount;++i){
  travelTextures[i]=loadPixelTexture(r,*travelAssets[i],SDL_BLENDMODE_BLEND);
  if(!travelTextures[i])return false;
 }
 return true;
}
static void travelSprite(SDL_Renderer*r,int pose,SDL_Rect dst,bool flip=false,double angle=0){
 SDL_RenderCopyEx(r,travelTextures[pose],nullptr,&dst,angle,nullptr,flip?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
}
// The mixer plays signed mono PCM at 48 kHz. Keep buffers alive while voices play.
static void carDoor(SDL_AudioDeviceID audio,Mixer& mix,bool closing){
 using Clip=std::array<int16_t,12480>;
 static const auto clips=[](){
  std::array<Clip,2> sounds{};
  for(int mode=0;mode<2;++mode){
   uint32_t seed=7891;
   for(size_t i=0;i<sounds[mode].size();++i){
    float t=i/48000.f;
    seed=1664525u*seed+1013904223u;
    float noise=float(seed>>16)/32768.f-1.f;
    float latch=noise*(std::exp(-190*t)+(t>.055f?.5f*std::exp(-230*(t-.055f)):0.f));
    float body=mode?std::sin(6.283f*(100*t-95*t*t))*std::exp(-25*t):
                    .45f*std::sin(6.283f*(480*t+420*t*t))*std::sin(3.1416f*t/.26f)*std::exp(-12*t);
    sounds[mode][i]=int16_t(14000*body+7500*latch);
   }
  }
  return sounds;
 }();
 const auto& clip=clips[closing?1:0];
 play(audio,mix,clip.data(),int(clip.size()),.80f);
}
