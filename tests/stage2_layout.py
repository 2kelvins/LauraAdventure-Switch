"""Check the crate-free route and commercial facade window exclusions."""
from pathlib import Path
import tempfile,subprocess
root=Path(__file__).resolve().parents[1];source=(root/'source/level2.h').read_text()
level=source[source.index('struct Level2 {'):source.index(' void drawScenery')]+ '\n};\n'
house=source[source.index('static void l2house('):source.index('static void l2capy')]
prefix=r'''
#include <cmath>
#include <vector>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdint>
struct Rect{float x,y,w,h;};
bool overlap(const Rect&a,const Rect&b){return a.x<b.x+b.w&&a.x+a.w>b.x&&a.y<b.y+b.h&&a.y+a.h>b.y;}
struct Cloud2{Rect r;float origin,amplitude,speed,phase;bool moving;};
constexpr int SW=1280,SH=720;constexpr float L2_W=4290,L2_GROUND=1490;
using u64=uint64_t;using SDL_AudioDeviceID=int;struct SDL_Renderer{};struct Mixer{bool musicPlaying;};
constexpr u64 HidNpadButton_A=1,HidNpadButton_B=2,HidNpadButton_Y=4;
int sfx_water=0,sfx_water_count=0,sfx_damaged1=0,sfx_damaged1_count=0,sfx_complete=0,sfx_complete_count=0,laura_effort=0,laura_effort_count=0,laura_jump=0,laura_jump_count=0,sfx_healed1=0,sfx_healed1_count=0;
template<class...T>void play(T...){};void SDL_LockAudioDevice(int){};void SDL_UnlockAudioDevice(int){};
std::vector<Rect> windows;
void l2box(SDL_Renderer*,float x,float y,float w,float h,int r,int g,int b,float,float){if(r==153&&g==132&&b==116)windows.push_back({x,y,w,h});}
template<class...T>void l2texture(T...){}
'''
tests=r'''
int main(){Mixer m{};
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  Level2 l;l.x=1440;l.feet=L2_GROUND;
  for(int target=0;target<4;++target){
   const auto& p=l.walls[target];float goal=p.x+p.w/2;bool landed=false;
   for(int frame=0;frame<220;++frame){
    float axis=std::fabs(l.x-goal)<12?0:l.x<goal?1:-1;
    l.update(dt,frame==0?HidNpadButton_B:0,axis,0,m);
    if(l.grounded&&(std::fabs(l.feet-p.y)<1||(target==3&&std::fabs(l.feet-1055)<1))){landed=true;break;}
   }
   if(!landed)fprintf(stderr,"dt=%f wall=%d x=%f feet=%f grounded=%d fade=%d\n",dt,target,l.x,l.feet,l.grounded,l.fadeState);
   assert(landed);
  }
  Level2 box;box.x=1340;box.feet=1426;assert(!box.validSupport());
 }
 const Rect driving[]={{3150,685,350,125},{3150,1300,350,190}};
 l2house(nullptr,3150,535,350,L2_GROUND,227,198,158,0,0,driving,2);
 assert(!windows.empty());for(auto&w:windows)for(auto&r:driving)assert(!overlap(w,r));windows.clear();
 const Rect clinic[]={{3670,1090,450,172}};
 l2house(nullptr,3670,965,450,L2_GROUND,246,228,205,0,0,clinic,1);
 assert(!windows.empty());for(auto&w:windows)assert(!overlap(w,clinic[0]));
 puts("Stage 2: no crate support; full wall ascent at 30/60/120 FPS; signs and doors free of windows OK");
}
'''
with tempfile.TemporaryDirectory() as d:
 cpp=Path(d)/'test.cpp';exe=Path(d)/'test';cpp.write_text(prefix+house+level+tests)
 subprocess.run(['g++','-std=c++17','-Wall',str(cpp),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
