// Seamless-loop night-city rain animation. Writes raw RGB24 frames to stdout.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

#ifndef W
#define W 1920
#endif
#ifndef H
#define H 1080
#endif
#define FPS 30
#ifndef SECS
#define SECS 60
#endif
#define NF (FPS*SECS)
#define ND 1400

static uint8_t bg[W*H*3], fr[W*H*3];
static unsigned rs = 12345;
static float rnd(){ rs = rs*1664525u+1013904223u; return (rs>>8)/16777216.0f; }

typedef struct { float x0, y0, sp, len, a, wdt; } Drop;
static Drop d[ND];

static inline void blend(int x,int y,float a,float r,float g,float b){
  if(x<0||x>=W||y<0||y>=H||a<=0) return;
  uint8_t*p=&fr[(y*W+x)*3];
  p[0]=(uint8_t)(p[0]+(r-p[0])*a); p[1]=(uint8_t)(p[1]+(g-p[1])*a); p[2]=(uint8_t)(p[2]+(b-p[2])*a);
}

static void make_bg(){
  // night sky gradient
  for(int y=0;y<H;y++){ float t=(float)y/H;
    float r=8+14*t, g=12+22*t, b=28+30*t;
    for(int x=0;x<W;x++){ uint8_t*p=&bg[(y*W+x)*3]; p[0]=r; p[1]=g; p[2]=b; } }
  // far layer (hazy) then near layer (dark)
  for(int layer=0;layer<2;layer++){
    int x=-20;
    while(x<W){
      int bw = layer? 90+(int)(rnd()*150) : 50+(int)(rnd()*90);
      int top = layer? (int)(H*(0.55f+rnd()*0.22f)) : (int)(H*(0.33f+rnd()*0.22f));
      float cr= layer?7:24, cg= layer?8:28, cb= layer?13:44;
      for(int y=top;y<H;y++) for(int xx=x;xx<x+bw&&xx<W;xx++){ if(xx<0) continue;
        uint8_t*p=&bg[(y*W+xx)*3]; p[0]=cr; p[1]=cg; p[2]=cb; }
      int ws=layer?14:10, wh=layer?9:6, gx=layer?22:15, gy=layer?26:18;
      for(int wy=top+10; wy<H-6; wy+=gy) for(int wx=x+7; wx<x+bw-ws; wx+=gx){
        if(rnd()<(layer?0.16f:0.10f)){ float k=layer?0.9f:0.45f;
          float wr=(225+rnd()*30)*k, wg=(160+rnd()*50)*k, wb=(80+rnd()*40)*k;
          for(int yy=wy;yy<wy+wh&&yy<H;yy++) for(int xx=wx;xx<wx+ws*0.6f&&xx<W;xx++){ if(xx<0) continue;
            uint8_t*p=&bg[(yy*W+xx)*3]; p[0]=wr; p[1]=wg; p[2]=wb; } } }
      x+=bw+(layer? (int)(rnd()*30) : (int)(rnd()*8));
    }
  }
}

int main(int argc,char**argv){ int F0=argc>1?atoi(argv[1]):0, FN=argc>2?atoi(argv[2]):NF;
  make_bg();
  const float slant=0.12f; const float P=H+160; // vertical period
  for(int i=0;i<ND;i++){
    float depth=rnd();                 // 0 far .. 1 near
    int k = 30 + (int)(depth*50);       // integer laps per loop => seamless
    d[i].sp = k*P/NF;                   // px per frame
    d[i].x0 = rnd()*W; d[i].y0=rnd()*P;
    d[i].len = d[i].sp*1.4f;
    d[i].a = 0.12f+0.30f*depth; d[i].wdt = 0.7f+1.3f*depth;
  }
  for(int f=F0;f<F0+FN;f++){
    memcpy(fr,bg,sizeof bg);
    float t=(float)f/FPS, fl=0;
    // lightning at 21s and 43s
    float L[2]={21.0f,43.4f};
    for(int j=0;j<2;j++){ float u=t-L[j];
      if(u>=0&&u<0.12f) fl+=1.0f-u/0.12f*0.5f;
      if(u>=0.22f&&u<0.6f) fl+=0.8f*(1-(u-0.22f)/0.38f); }
    if(fl>0){ int add=(int)(fl*55); for(int i=0;i<W*H*3;i+=3){ int v;
      v=fr[i]+add*0.8; fr[i]=v>255?255:v; v=fr[i+1]+add*0.85; fr[i+1]=v>255?255:v; v=fr[i+2]+add; fr[i+2]=v>255?255:v; } }
    for(int i=0;i<ND;i++){
      float y = fmodf(d[i].y0 + d[i].sp*f, P) - 120;
      float x = fmodf(d[i].x0 + y*slant + 4*W, W);
      float x2 = x + d[i].len*slant, y2 = y + d[i].len;
      float c=190+40*(d[i].a);
      int xa=(int)fminf(x,x2)-2, xb=(int)fmaxf(x,x2)+2, ya=(int)y-1, yb=(int)y2+1;
      float vx=x2-x, vy=y2-y, L2=vx*vx+vy*vy;
      for(int py=ya;py<=yb;py++) for(int px=xa;px<=xb;px++){
        float wx=px-x, wy=py-y; float s=(wx*vx+wy*vy)/L2; if(s<0||s>1) continue;
        float dx=wx-s*vx, dy=wy-s*vy; float dist=sqrtf(dx*dx+dy*dy);
        float cov = d[i].wdt*0.5f+0.5f-dist; if(cov<=0) continue; if(cov>1) cov=1;
        blend(px,py,cov*d[i].a*(0.4f+0.6f*s),c*0.85f,c*0.92f,c);
      }
    }
    fwrite(fr,1,sizeof fr,stdout);
  }
  return 0;
}
