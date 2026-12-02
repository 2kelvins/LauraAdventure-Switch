"""Headless regression checks against the production Level3 physics, no Switch SDK needed."""
from pathlib import Path
import subprocess,tempfile
root=Path(__file__).resolve().parents[1]
level=(root/'source/level3.h').read_text().split(' static void particles',1)[0]+'\n};\n'
stub='''#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cassert>
#include <cstdio>
#include "dance_game.h"
using SDL_AudioDeviceID=int;struct Mixer{};struct Rect{float x,y,w,h;};
constexpr int SW=1280;int laura_jump=0,laura_jump_count=0,sfx_damaged1=0,sfx_damaged1_count=0,sfx_healed1=0,sfx_healed1_count=0;
template<class...T>void play(T...){}template<class...T>void carDoor(T...){}
'''
checks=r'''
Level3 setup(float x,float feet){Level3 l;l.clock=20;l.x=x;l.feet=feet;l.fallPeak=feet;for(auto&c:l.crabs)c.alive=false;return l;}
int main(){Mixer m;
 for(float dt:{1.f/30,1.f/60,1.f/120}){
  // All successive jumps, including the mandatory reversal, are reachable.
  for(int i=0;i<5;++i){
   auto l=setup(Level3::platforms[i].x+80,Level3::platforms[i].y);
   const auto& target=Level3::platforms[i+1];float tx=target.x+80;bool landed=false;
   for(int f=0;f<180;++f){float axis=std::fabs(l.x-tx)<15?0:l.x<tx?1:-1;
    l.update(dt,axis,f==0,false,0,m);
    if(l.grounded&&std::fabs(l.feet-target.y)<1&&std::fabs(l.x-tx)<90){landed=true;break;}
   }
   assert(landed&&l.damageFlash==0);
  }
  auto lower=setup(4460,465);lower.update(dt,0,false,false,0,m);assert(lower.feet==465); // no teleport to stacked upper tier
  auto shell=setup(Level3::shellX,Level3::shellY);shell.update(dt,0,false,false,0,m);assert(shell.shell);
  auto dry=setup(5700,195);dry.grounded=false;
  for(int f=0;f<200&&!dry.grounded;++f)dry.update(dt,0,false,false,0,m);
  assert(dry.grounded&&dry.damageFlash>0&&!dry.finished);
  auto water=setup(5200,195);water.grounded=false;
  for(int f=0;f<200&&!water.grounded;++f)water.update(dt,0,false,false,0,m);
  assert(water.grounded&&water.hurt==0&&water.damageFlash==0);
  auto stomp=setup(5500,195);stomp.grounded=false;stomp.crabs[0]={5495,5505,true};bool bounced=false;
  for(int f=0;f<200;++f){stomp.update(dt,0,false,false,0,m);if(!stomp.crabs[0].alive){bounced=true;break;}}
  assert(bounced&&stomp.speedY<0&&stomp.hurt==0&&stomp.damageFlash==0);
  auto dead=setup(5500,195);dead.grounded=false;
  for(int f=0;f<200&&!dead.grounded;++f)dead.update(dt,0,false,false,0,m);
  assert(dead.damageFlash>0); // flattened crabs are not a cushion
  auto normal=setup(5700,635);normal.update(dt,0,true,false,0,m);
  for(int f=0;f<200&&!normal.grounded;++f)normal.update(dt,0,false,false,0,m);
  assert(normal.hurt==0&&normal.grounded);
  auto side=setup(5500,635);side.crabs[0]={5495,5505,true};side.update(dt,0,false,false,0,m);
  assert(side.hurt>0&&side.crabs[0].alive); // touching the side still hurts
  for(float px:{float(Level3::lastKiosk),float(Level3::kiosk),float(Level3::lastKiosk+180)}){
   auto venue=setup(px,Level3::floorAt(px));venue.ride=Level3::Ride::Landed;
   assert(venue.atDanceKiosk());venue.update(dt,0,false,true,0,m);assert(venue.dance.active);
  }
  auto between=setup(Level3::lastKiosk-25,Level3::floorAt(Level3::lastKiosk-25));between.ride=Level3::Ride::Landed;
  assert(!between.atDanceKiosk());between.update(dt,0,false,true,0,m);assert(!between.dance.active);
  auto surf=setup(Level3::boarding,635);surf.shell=true;surf.ride=Level3::Ride::Surfing;
  for(int f=0;f<4000&&surf.ride!=Level3::Ride::Landed;++f)surf.update(dt,0,false,false,0,m);
  assert(surf.ride==Level3::Ride::Landed&&surf.damageFlash==0);
 }
 puts("30/60/120 FPS: reversed platform route, stacked collision, shell, dry/water/crab landings, ordinary jumps and surf OK");
}
'''
with tempfile.TemporaryDirectory() as folder:
 src=Path(folder)/'beach.cpp';exe=Path(folder)/'beach'
 src.write_text(stub+level+checks)
 subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-I'+str(root/'source'),str(src),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
