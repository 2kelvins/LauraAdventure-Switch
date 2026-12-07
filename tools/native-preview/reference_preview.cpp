#include <SDL.h>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdint>
constexpr int SW=1280,SH=720;
struct TerrainRun{uint32_t rgba,count;};struct TerrainAsset{int w,h;const TerrainRun*runs;int count;};
static void fill(SDL_Renderer*r,float x,float y,float w,float h,Uint8 R,Uint8 G,Uint8 B,int cam=0){
 SDL_SetRenderDrawColor(r,R,G,B,255); SDL_Rect a{int(x-cam),int(y),int(w),int(h)};SDL_RenderFillRect(r,&a);
}
static void line(SDL_Renderer*r,int x,int y,int x2,int y2,Uint8 R,Uint8 G,Uint8 B,int cam=0){SDL_SetRenderDrawColor(r,R,G,B,255);SDL_RenderDrawLine(r,x-cam,y,x2-cam,y2);}

static SDL_Texture* loadPixelTexture(SDL_Renderer*r,const TerrainAsset&a,SDL_BlendMode mode){
  SDL_Surface*s=SDL_CreateRGBSurfaceWithFormat(0,a.w,a.h,32,SDL_PIXELFORMAT_RGBA8888);
  if(!s)return nullptr;
  Uint32*px=(Uint32*)s->pixels;int pos=0;
  for(int j=0;j<a.count;j++){
   const TerrainRun&run=a.runs[j];
   Uint32 color=SDL_MapRGBA(s->format,Uint8(run.rgba>>24),Uint8(run.rgba>>16),Uint8(run.rgba>>8),Uint8(run.rgba));
   for(uint32_t k=0;k<run.count;k++)px[pos++]=color;
  }
  SDL_Texture* texture=SDL_CreateTextureFromSurface(r,s);SDL_FreeSurface(s);
  if(texture)SDL_SetTextureBlendMode(texture,mode);
  return texture;
}
static const char* glyph(char c){switch(c){
 case 'A':return "011101000110001111111000110001";case 'B':return "11110100011000111110100011000111110";
 case 'C':return "01111100001000010000100001000001111";case 'D':return "11110100011000110001100011000111110";
 case 'E':return "11111100001000011110100001000011111";case 'F':return "11111100001000011110100001000010000";
 case 'G':return "01111100001000010111100011000101111";case 'H':return "10001100011000111111100011000110001";
 case 'I':return "11111001000010000100001000010011111";case 'J':return "00111000100001000010100101001001100";
 case 'K':return "10001100101010011000101001001010001";case 'L':return "10000100001000010000100001000011111";
 case 'M':return "10001110111010110101100011000110001";case 'N':return "10001110011010110011100011000110001";
 case 'O':return "01110100011000110001100011000101110";case 'P':return "11110100011000111110100001000010000";
 case 'Q':return "01110100011000110001101011001001101";case 'R':return "11110100011000111110101001001010001";
 case 'S':return "01111100001000001110000010000111110";case 'T':return "11111001000010000100001000010000100";
 case 'U':return "10001100011000110001100011000101110";case 'V':return "10001100011000110001100010101000100";
 case 'X':return "10001100010101000100010101000110001";case 'Y':return "10001100010101000100001000010000100";
 case ',':return "00000000000000000000000000010001000";case '!':return "00100001000010000100001000000000100";
 case 'Z':return "11111000010001000100010001000011111";case '-':return "00000000000000011111000000000000000";
 case '6':return "00110010001000011110100011000101110";case '2':return "01110100010000100010001000100011111";
 case '3':return "11110000010000101110000010000111110";case '9':return "01110100011000101111000010000101110";
 case '1':return "00100011000010000100001000010001110";case '0':return "01110100011001110101110011000101110";
 case ' ':return "00000000000000000000000000000000000";default:return "00000000000000000000000000000000000";
 }}
static void label(SDL_Renderer*r,const char* s,int x,int y,int scale,Uint8 R,Uint8 G,Uint8 B,int cam){
 for(;*s;s++,x+=6*scale){bool acuteA=static_cast<unsigned char>(s[0])==0xC3 && static_cast<unsigned char>(s[1])==0x81;
  bool acuteE=static_cast<unsigned char>(s[0])==0xC3 && static_cast<unsigned char>(s[1])==0x89;
  bool circumE=static_cast<unsigned char>(s[0])==0xC3 && static_cast<unsigned char>(s[1])==0x8A;
  bool cedillaC=static_cast<unsigned char>(s[0])==0xC3 && static_cast<unsigned char>(s[1])==0x87;
  if(cedillaC){fill(r,x+2*scale,y+7*scale,scale,scale,R,G,B,cam);fill(r,x+scale,y+8*scale,2*scale,scale,R,G,B,cam);}
  const char* g=cedillaC?glyph('C'):acuteE?"00010001001111110000111101000011111":circumE?"00100010101111110000111101000011111":acuteA?"00010001000111010001111111000110001":glyph(*s);if(acuteA||acuteE||circumE||cedillaC)++s;for(int k=0;k<35&&g[k];k++)if(g[k]=='1')fill(r,x+(k%5)*scale,y+(k/5)*scale,scale,scale,R,G,B,cam);}
}
#include "reference_scene.h"
int main(){SDL_Init(0);auto* surface=SDL_CreateRGBSurfaceWithFormat(0,SW,SH,32,SDL_PIXELFORMAT_RGBA8888);auto*r=SDL_CreateSoftwareRenderer(surface);if(!initReferenceTextures(r))return 2;
FILE* events=fopen("/tmp/preview-events.txt","w");int frameNo=0;
const char* titles[]={"DO INICIO: PONTE E BOOST","RAMPINHA: POUCO EMBALO, VOLTA","RAMPINHA: LANCAMENTO SEM B","POUSO NA INCLINACAO","MOLA DE CHAO: CAINDO POR CIMA","MOLA LATERAL: VOLTA NO MESMO PISO","LOOP: ENTRADA PELA ABERTURA","LOOP: BATIDA NA LATERAL SOLIDA","ATALHO INFERIOR FECHADO","B: TOQUE CURTO","B: SEGURAR","SIRI: PULO E QUIQUE","SIRI: CONTATO LATERAL","BOOST: ARREMESSO PARA A TELA","BOOST: ARREMESSO PARA O FUNDO"};
const int durations[]={6,3,4,3,3,4,3,3,2,2,2,3,2,2,2};
for(int clip=0;clip<15;++clip){ReferenceScene s;auto&b=s.board;float axis=0;bool jump=false;
auto place=[&](float x,float y,bool ground=true){b.x=x;b.feet=y;b.grounded=ground;};
switch(clip){
case 0:axis=1;break;
case 1:place(1825,b.support(1825,960,20));b.vx=70;b.enterRamp(0,70,0);break;
case 2:place(1730,b.support(1730,960,100));b.vx=1250;b.boost=2;axis=1;break;
case 3:place(1880,870,false);b.vy=300;break;
case 4:place(2160,b.support(2160,900,30)-85,false);b.vy=100;break;
case 5:place(3730,b.support(3730,960,50));b.vx=700;axis=1;break;
case 6:place(5320,704);b.vx=700;axis=1;break;
case 7:place(5320,610,false);b.vx=1250;b.boost=1;axis=1;break;
case 8:place(5360,b.support(5360,827,20));b.vx=1250;b.boost=1;axis=1;break;
case 9:case 10:place(1300,b.support(1300,900,30));jump=true;break;
case 11:place(1510,s.enemies.crabs[0].y-75,false);b.vy=100;break;
case 12:place(1480,b.support(1480,900,30));b.vx=150;b.padReady=false;axis=1;break;
case 13:case 14:place(1435,b.support(1435,900,30));b.vx=1250;b.boost=1;axis=1;ReferenceEnemies::throwFront=clip==13;break;
}
s.camera=std::clamp(b.x-320.f,0.f,9600.f);s.cameraY=std::clamp(b.feet-250.f,0.f,920.f);
for(int f=0;f<durations[clip]*30;++f,++frameNo){for(int sub=0;sub<2;++sub){bool hold=clip==0||clip==10||(clip==9&&f<2);
 if(clip==0){float next=b.support(b.x+12,b.feet,300);jump=b.grounded&&(next<b.feet-14||(std::abs(b.vx)<10&&b.clock>1));}
 if(clip==12&&s.enemies.hurt>0)axis=0;
 if(clip==5&&b.facing<0)axis=-1;
 if(clip==7&&b.controlLock>0)axis=0;
 s.update((clip>=12?.4f:1.f)/60,axis,clip==0?jump:jump&&f==0&&sub==0,hold);
 if(s.enemies.scream)fprintf(events,"%.5f yelp\n",frameNo/30.f+sub/60.f);
 if(s.enemies.pop)fprintf(events,"%.5f pop\n",frameNo/30.f+sub/60.f);
}
s.render(r,axis);fill(r,12,12,1255,98,49,41,69);label(r,titles[clip],28,28,3,255,237,205,0);label(r,b.pathId>=0?"NO LOOP / CURVA":b.grounded?"NO CHAO":"NO AR",28,73,2,180,245,215,0);
if(clip>=12)label(r,"CAMERA LENTA",280,73,2,255,220,150,0);
fill(r,0,680,SW,40,49,41,69);label(r,"PREVIA LOCAL - ANTES DO COMMIT",24,691,2,255,235,215,0);
SDL_RenderPresent(r);fwrite(surface->pixels,4,SW*SH,stdout);
}
}fclose(events);return 0;}
