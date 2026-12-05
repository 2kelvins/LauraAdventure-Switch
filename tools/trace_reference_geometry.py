"""Authoring helper: trace grass-supported floors; requires Pillow and NumPy.
The committed geometry is consumed directly by Switch builds.
"""
from PIL import Image
import numpy as np
im=Image.open('assets/reference/stage4-layout.png').convert('RGB');a=np.array(im).astype(int);r,g,b=a[:,:,0],a[:,:,1],a[:,:,2]
green=(g>75)&(g>r*1.25)&(b<g*.5)
brown=(r>60)&(r>g*1.3)&(g>12)&(b<40)
ys=[]
for x in range(0,10240,8):
 col=[]
 for y in range(80,1260):
  if green[y,x:x+8].sum()<3:continue
  if brown[y+12:y+20,x:x+8].mean()<.20:continue
  if col and y-col[-1]<24:continue
  col.append(y)
 ys.append(col)

np.save('/tmp/floors.npy',np.array(ys,dtype=object),allow_pickle=True)


from pathlib import Path
import numpy as np
ys=np.load('/tmp/floors.npy',allow_pickle=True)
tracks=[];active=[]
for col,candidates in enumerate(ys):
 used=set();nxt=[]
 for tid in active:
  t=tracks[tid];lastx,lasty=t[-1]
  options=[(abs(y-lasty),j,y) for j,y in enumerate(candidates) if j not in used and abs(y-lasty)<18]
  if options:
   _,j,y=min(options);used.add(j);t.append((col,y));nxt.append(tid)
  elif col-lastx<9:nxt.append(tid)
 for j,y in enumerate(candidates):
  if j not in used:tracks.append([(col,y)]);nxt.append(len(tracks)-1)
 active=nxt
columns=[[] for _ in ys]
for track in tracks:
 if track[-1][0]-track[0][0]<8:continue
 for k,(x,y) in enumerate(track):
  vals=[v for xx,v in track[max(0,k-2):k+3]];y=int(np.median(vals))-4
  columns[x].append(y)
  if k:
   px,py=track[k-1]
   for xx in range(px+1,x):columns[xx].append(y)
# Close small grass-pattern interruptions, never bridge real gaps.
for i in range(1,len(columns)-1):
 if not columns[i] and columns[i-1] and columns[i+1]:
  for a in columns[i-1]:
   for b in columns[i+1]:
    if abs(a-b)<16:columns[i].append((a+b)//2)
for i in range(len(columns)):
 for y in list(columns[i]):
  for d in range(1,9):
   if i+d>=len(columns):break
   matches=[v for v in columns[i+d] if abs(v-y)<18]
   if matches:
    target=min(matches,key=lambda v:abs(v-y))
    for k in range(1,d):
     if not any(abs(v-y)<18 for v in columns[i+k]):columns[i+k].append(round(y+(target-y)*k/d))
    break
columns=[sorted(set(c))[:6] for c in columns]
Path('source/reference_geometry.h').write_text('#pragma once\nstatic const short referenceFloors[1280][7]={\n'+',\n'.join('{'+','.join(map(str,[len(c)]+c+[0]*(6-len(c))))+'}' for c in columns)+'\n};\n')
