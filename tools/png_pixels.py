import struct, zlib

def decode(data):
 assert data[:8]==b"\x89PNG\r\n\x1a\n"
 p=8; raw=b""; width=height=mode=None
 while p<len(data):
  n=struct.unpack_from(">I",data,p)[0]; tag=data[p+4:p+8]; val=data[p+8:p+8+n];p+=n+12
  if tag==b"IHDR":
   width,height,depth,mode,_,_,interlace=struct.unpack(">IIBBBBB",val)
   assert depth==8 and mode in (2,6) and interlace==0
  elif tag==b"IDAT":raw+=val
  elif tag==b"IEND":break
 bpp=4 if mode==6 else 3; stride=width*bpp
 decoded=zlib.decompress(raw); rows=[]; prev=bytearray(stride);at=0
 for _ in range(height):
  f=decoded[at];at+=1; row=bytearray(decoded[at:at+stride]);at+=stride
  for i in range(stride):
   a=row[i-bpp] if i>=bpp else 0;b=prev[i];c=prev[i-bpp] if i>=bpp else 0
   if f==1:row[i]=(row[i]+a)&255
   elif f==2:row[i]=(row[i]+b)&255
   elif f==3:row[i]=(row[i]+((a+b)//2))&255
   elif f==4:
    q=a+b-c;da=abs(q-a);db=abs(q-b);dc=abs(q-c)
    row[i]=(row[i]+(a if da<=db and da<=dc else b if db<=dc else c))&255
   else:assert f==0
  if bpp==3:rows.extend((row[j],row[j+1],row[j+2],255) for j in range(0,stride,3))
  else:rows.extend(tuple(row[j:j+4]) for j in range(0,stride,4))
  prev=row
 return width,height,rows
