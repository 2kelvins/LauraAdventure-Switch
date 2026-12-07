"""Original synthesized cartoon yelp and soft stomp pop; no recordings/samples."""
import math
from pathlib import Path
RATE=48000
parts=['#pragma once']
for name,duration in [('hover_yelp',.48),('hover_pop',.13)]:
 samples=[];phase=0
 for i in range(round(duration*RATE)):
  t=i/RATE;u=t/duration;env=min(1,t/.008)*(1-u)**1.5
  if name=='hover_yelp':
   f=640-340*u+70*math.sin(2*math.pi*18*t);phase+=2*math.pi*f/RATE
   v=(math.sin(phase)+.35*math.sin(phase*2)+.2*math.sin(phase*3))*(.8+.2*math.sin(2*math.pi*28*t))
  else:
   phase+=2*math.pi*(460*math.exp(-t*32)+85)/RATE;v=math.sin(phase)
  samples.append(round(v*env*13000))
 parts.append('static const int16_t '+name+'[]={'+','.join(map(str,samples))+'};')
 parts.append('static constexpr int '+name+'_count='+str(len(samples))+';')
Path('source/hover_sounds.h').write_text('\n'.join(parts)+'\n')
