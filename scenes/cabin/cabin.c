// Animate a still cabin image: rain outside the window, drops on glass, fireplace flicker, cup steam.
// Reads bg.rgb (1920x1080 RGB24). Writes raw RGB24 frames to stdout. Seamless loop of SECS seconds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define W 1920
#define H 1080
#ifndef SECS
#define SECS 20
#endif
#define FPS 30
#define NF (FPS*SECS)
#define TAU 6.2831853f
static uint8_t bg[W*H*3], fr[W*H*3], glass[W*H]; static float warm[W*H];
static unsigned rs=31337; static float rnd(){ rs=rs*1664525u+1013904223u; return (rs>>8)/16777216.0f; }
static inline void put(int x,int y,float a,float r,float g,float b){ if(x<0||x>=W||y<0||y>=H||a<=0) return; if(a>1)a=1; uint8_t*p=&fr[(y*W+x)*3]; p[0]+=(r-p[0])*a; p[1]+=(g-p[1])*a; p[2]+=(b-p[2])*a; }
// window polygon (scaled coords)
static const float PX[4]={876,1763,1763,876}, PY[4]={231,46,891,794};
static int inpoly(float x,float y){ int c=0; for(int i=0,j=3;i<4;j=i++){ if(((PY[i]>y)!=(PY[j]>y)) && (x < (PX[j]-PX[i])*(y-PY[i])/(PY[j]-PY[i])+PX[i])) c=!c; } return c; }
// periodic smooth noise: integer temporal cycles => seamless loop
static float pn(float x,float y,int f,float s){ float t=TAU*f/NF;
  return 0.5f*sinf(x*0.031f*s+y*0.017f*s+3*t)+0.3f*sinf(x*0.013f*s-y*0.041f*s+7*t+1.3f)+0.2f*sinf(x*0.057f*s+y*0.023f*s-11*t+2.1f); }

typedef struct{ float x0,y0,sp,len,a; } Streak; static Streak st[1800];
typedef struct{ float x,y0,r,sp,ph; } Drop; static Drop dr[60];
typedef struct{ float x,y,r; } Bead; static Bead bd[700];

int main(){
  FILE*fi=fopen("bg.rgb","rb"); if(!fi||fread(bg,1,sizeof bg,fi)!=sizeof bg){ fprintf(stderr,"bg.rgb?\n"); return 1; } fclose(fi);
  for(int y=0;y<H;y++) for(int x=0;x<W;x++){ uint8_t*p=&bg[(y*W+x)*3];
    glass[y*W+x] = inpoly(x,y) && (p[0]-p[2]<22) && (p[0]+p[1]+p[2]<330);
    float dx=(x-180)/700.f, dy=(y-680)/600.f; warm[y*W+x]=expf(-(dx*dx+dy*dy)); }
  float P=H+200;
  for(int i=0;i<1800;i++){ float d=rnd(); int k=25+(int)(d*30); st[i].sp=k*P/NF; st[i].x0=876+rnd()*(1763-876); st[i].y0=rnd()*P; st[i].len=st[i].sp*(0.8f+d); st[i].a=0.06f+0.16f*d; }
  for(int i=0;i<60;i++){ dr[i].x=880+rnd()*880; dr[i].y0=rnd()*P; dr[i].r=2.5f+rnd()*3; int k=1+(int)(rnd()*3); dr[i].sp=k*P/NF; dr[i].ph=rnd()*6; }
  for(int i=0;i<700;i++){ bd[i].x=876+rnd()*887; bd[i].y=40+rnd()*860; bd[i].r=0.7f+rnd()*rnd()*2.2f; }
  for(int f=0;f<NF;f++){
    float t=TAU*f/NF;
    // fireplace light: sum of integer-cycle sines -> flicker
    float fl=0.06f*sinf(37*t)+0.04f*sinf(53*t+1.1f)+0.03f*sinf(91*t+2.3f)+0.02f*sinf(131*t+0.4f);
    for(int i=0;i<W*H;i++){ float k=1+fl*warm[i]; uint8_t*s=&bg[i*3]; uint8_t*d=&fr[i*3];
      float r=s[0]*k*1.02f, g=s[1]*k, b=s[2]*(1+fl*warm[i]*0.4f); d[0]=r>255?255:r; d[1]=g>255?255:g; d[2]=b>255?255:b; }
    // flames: shimmer by vertical warp + brightness noise inside the firebox
    for(int y=566;y<775;y++) for(int x=104;x<358;x++){
      uint8_t*s=&bg[(y*W+x)*3]; if(s[0]+s[1]<400) continue; // only bright fire pixels
      float n=pn(x*2,y*3,f,2.0f); int sy=y+(int)(n*6), sx=x+(int)(pn(y*3,x*2,f,1.7f)*3);
      if(sy<566)sy=566; if(sy>774)sy=774; if(sx<104)sx=104; if(sx>357)sx=357;
      uint8_t*q=&bg[(sy*W+sx)*3]; float k=1+0.18f*pn(x,y*1.5f,f,3.0f);
      uint8_t*d=&fr[(y*W+x)*3]; float r=q[0]*k, g=q[1]*k, b=q[2]*k; d[0]=r>255?255:r; d[1]=g>255?255:g; d[2]=b>255?255:b; }
    // rain outside, only where the glass is
    for(int i=0;i<1800;i++){ float y=fmodf(st[i].y0+st[i].sp*f,P)-100, x=st[i].x0+y*0.04f;
      for(int j=0;j<(int)st[i].len;j++){ int px=(int)(x+j*0.04f), py=(int)(y+j); if(px<0||px>=W||py<0||py>=H||!glass[py*W+px]) continue; put(px,py,st[i].a,150,165,175); } }
    // static beads on glass
    for(int i=0;i<700;i++){ int cx=bd[i].x, cy=bd[i].y; if(cy<0||cy>=H||!glass[cy*W+cx]) continue; float r=bd[i].r;
      for(int yy=cy-3;yy<=cy+3;yy++) for(int xx=cx-3;xx<=cx+3;xx++){ float dd=hypotf(xx-bd[i].x,yy-bd[i].y); if(dd<r) put(xx,yy,0.18f*(1-dd/r),165,178,188); } }
    // sliding drops with trails
    for(int i=0;i<60;i++){ float y=fmodf(dr[i].y0+dr[i].sp*f,P)-100; float x=dr[i].x+sinf(y*0.02f+dr[i].ph)*3;
      for(int j=0;j<120;j++){ int py=(int)(y-j), px=(int)(dr[i].x+sinf((y-j)*0.02f+dr[i].ph)*3); if(px<0||px>=W||py<0||py>=H||!glass[py*W+px]) continue; put(px,py,0.18f*(1-j/120.f),180,195,205); }
      for(int yy=(int)(y-dr[i].r-1);yy<=(int)(y+dr[i].r+1);yy++) for(int xx=(int)(x-dr[i].r-1);xx<=(int)(x+dr[i].r+1);xx++){
        if(xx<0||xx>=W||yy<0||yy>=H||!glass[yy*W+xx]) continue; float dd=hypotf(xx-x,yy-y); if(dd<dr[i].r) put(xx,yy,0.55f*(1-dd/dr[i].r*0.6f),200,212,220); } }
    // steam from the cup (around 838,700)
    for(int k=0;k<5;k++){ float ph=fmodf((float)f/NF*4+k/5.f,1.f); float yb=700-ph*110; float a=0.10f*sinf(ph*3.1416f);
      for(int y=(int)yb-14;y<(int)yb+14;y++){ float xc=838+sinf(y*0.08f+k*1.7f+TAU*2*f/NF)*(4+ph*10);
        for(int x=(int)xc-8;x<=(int)xc+8;x++){ float dd=fabsf(x-xc)/(3+ph*6); if(dd<1) put(x,y,a*(1-dd)*(1-fabsf(y-yb)/14),235,230,220); } } }
    fwrite(fr,1,sizeof fr,stdout);
  }
  return 0;
}
