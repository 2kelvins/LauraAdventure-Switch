"""Embed the supplied indexed PNG as deduplicated 16x16 tiles (stdlib only)."""
import struct,zlib,json
from pathlib import Path
p=Path('assets/reference/stage4-layout.png').read_bytes();at=8;packed=b'';pal=[]
while at<len(p):
 n=struct.unpack_from('>I',p,at)[0];tag=p[at+4:at+8];d=p[at+8:at+8+n];at+=n+12
 if tag==b'IHDR':w,h,depth,mode,_,_,interlace=struct.unpack('>IIBBBBB',d);assert (depth,mode,interlace)==(8,3,0)
 if tag==b'PLTE':pal=[tuple(d[i:i+3]) for i in range(0,len(d),3)]
 if tag==b'IDAT':packed+=d
raw=zlib.decompress(packed);rows=[];prev=bytearray(w);pos=0
for y in range(h):
 f=raw[pos];pos+=1;row=bytearray(raw[pos:pos+w]);pos+=w
 for x in range(w):
  a=row[x-1] if x else 0;b=prev[x];c=prev[x-1] if x else 0
  if f==1:row[x]=(row[x]+a)&255
  elif f==2:row[x]=(row[x]+b)&255
  elif f==3:row[x]=(row[x]+((a+b)//2))&255
  elif f==4:
   q=a+b-c;ds=[abs(q-a),abs(q-b),abs(q-c)];row[x]=(row[x]+[a,b,c][ds.index(min(ds))])&255
  else:assert f==0
 rows.append(row);prev=row
# Continue the existing soil below its cut-off edge. Keep sky openings above
# the terrain, the loop aperture and the bridge/waterfall gaps unchanged.
# Collision remains authored independently; this is purely visual padding.
floors=json.loads(Path('assets/reference/stage4-collision.json').read_text())
sky=pal.index((0,146,255))
original=[bytes(row) for row in rows]
for x in range(w):
 if 1088<=x<1280 or 2624<=x<2816:continue
 lowest=max(floors[x//8]);start=min(h,int(lowest)+20)
 bottom=next((y for y in range(h-1,start-1,-1) if original[y][x]!=sky),None)
 if bottom is None or bottom==h-1:continue
 strip=[original[max(0,bottom-31)+i][x] for i in range(16)]
 if sky in strip:strip=[original[992+i][64+x%16] for i in range(16)]
 for y in range(bottom+1,h):rows[y][x]=strip[(y-bottom-1)%16]
assert rows[1200][300]!=sky, 'Soil extension missing'
assert rows[615][5504]==sky, 'Loop opening must remain transparent'
assert rows[1000][1184]==sky, 'Bridge gap must remain open'
index={};tiles=[];grid=[]
for y in range(0,h,16):
 for x in range(0,w,16):
  tile=b''.join(bytes(row[x:x+16]) for row in rows[y:y+16])
  if tile not in index:index[tile]=len(tiles);tiles.append(tile)
  grid.append(index[tile])
lines=['#pragma once','static const unsigned char referencePalette[][3]={'+','.join('{%d,%d,%d}'%c for c in pal)+'};',
'static const unsigned char referenceTiles[][256]={'+','.join('{'+','.join(map(str,t))+'}' for t in tiles)+'};',
'static const unsigned short referenceGrid[]={'+','.join(map(str,grid))+'};']
Path('source/reference_map_generated.h').write_text('\n'.join(lines)+'\n')
print(f'Reference: {w}x{h}, {len(tiles)} unique tiles')
