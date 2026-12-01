"""Two original instrumental game loops. No samples or melodies from reference songs.
Standard library only; deterministic percussion. --preview also writes WAV demos.
"""
import math,random,array,wave,sys
from pathlib import Path
RATE=24000
TAU=math.tau

def compose(name,bpm,pop):
 beat=60/bpm; length=64*beat; n=round(length*RATE); out=array.array('f',[0])*n
 rng=random.Random(62 if pop else 3)
 def note(start,dur,midi,volume,kind):
  freq=440*2**((midi-69)/12); size=int(dur*RATE)
  for j in range(size):
   t=j/RATE; phase=TAU*freq*t
   env=min(1,t/.012)*min(1,(dur-t)/.065)
   if kind=='bell':v=(math.sin(phase)+.30*math.sin(phase*2)+.12*math.sin(phase*3))*math.exp(-t*4)
   elif kind=='bass':v=math.sin(phase)+.22*math.sin(phase*2)
   elif kind=='pad':v=.6*math.sin(phase)+.18*math.sin(phase*1.003)+.2*math.sin(phase*2)
   else:v=(math.sin(phase)+.33*math.sin(phase*2)+.17*math.sin(phase*3))*math.exp(-t*1.4)
   out[(round(start*RATE)+j)%n]+=volume*env*v
 def drum(start,kind):
  dur=.22 if kind=='kick' else .14 if kind=='clap' else .055
  for j in range(int(dur*RATE)):
   t=j/RATE
   if kind=='kick':v=math.sin(TAU*(48*t+2.7*(1-math.exp(-t*32))))*math.exp(-t*23)*.42
   else:v=rng.uniform(-1,1)*math.exp(-t*(35 if kind=='clap' else 95))*(.15 if kind=='clap' else .07)
   out[(round(start*RATE)+j)%n]+=v
 # Original eight-bar melodic phrases, varied on the second pass.
 melody=([76,79,83,81,79,76,74,76, 79,81,84,83,81,79,76,74] if pop else [74,78,81,78,76,74,71,69, 73,76,81,83,81,76,73,71])
 roots=([45,41,48,43] if pop else [50,47,43,45])
 for bar in range(16):
  root=roots[bar%4]; major=(bar%4!=0) if pop else (bar%4!=1)
  for interval in [0,4 if major else 3,7,14]:note(bar*4*beat,3.9*beat,root+12+interval,.045,'pad')
  for b in range(4):
   at=(bar*4+b)*beat
   drum(at,'kick')
   if b%2:drum(at,'clap')
   for off in [0,.5]:drum(at+off*beat,'hat')
   note(at+.05*beat,.65*beat,root+(12 if b==3 else 0),.18,'bass')
   if not pop:note(at+.5*beat,.32*beat,root+24+[0,7,4,9][b],.09,'bell')
  for k in range(4):
   offset=[0,.75,2,2.75][k];pitch=melody[(bar%4)*4+k]+(12 if bar>=12 and k==3 else 0)
   note((bar*4+offset)*beat,.65*beat,pitch,.19 if pop else .16,'lead' if pop else 'bell')
 # Headroom; seamless instruments wrap tails around the loop boundary.
 peak=max(abs(v) for v in out);scale=.88/max(1,peak)
 pcm=[max(-127,min(127,round(v*scale*127))) for v in out]
 Path('source/'+name+'.h').write_text('#pragma once\nstatic const int8_t '+name+'_pcm[]={'+','.join(map(str,pcm))+'};\nstatic constexpr int '+name+'_count='+str(n)+';\n')
 if '--preview' in sys.argv:
  Path('previews').mkdir(exist_ok=True)
  with wave.open('previews/'+name+'.wav','wb') as w:
   w.setparams((1,2,RATE,0,'NONE','not compressed'));w.writeframes(array.array('h',[v*256 for v in pcm]).tobytes())
 print(name,bpm,round(length,2),'seconds')
compose('marica_breeze',112,False)
compose('dance_starlight',128,True)
