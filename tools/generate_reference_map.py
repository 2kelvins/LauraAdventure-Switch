"""Embed the supplied indexed PNG as deduplicated 16x16 tiles (stdlib only)."""
import struct,zlib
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
