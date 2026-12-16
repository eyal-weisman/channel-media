// Snowfall over a pine forest at night. Seamless loop. Raw RGB24 to stdout.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#ifndef W
#define W 1080
#endif
#ifndef H
#define H 1920
#endif
#ifndef SECS
#define SECS 30
#endif
#define FPS 30
#define NF (FPS*SECS)
#define NFL 1600

static uint8_t bg[W*H*3], fr[W*H*3];
static unsigned rs=4242; static float rnd(){ rs=rs*1664525u+1013904223u; return (rs>>8)/16777216.0f; }
static inline void setc(int x,int y,float r,float g,float b){ if(x<0||x>=W||y<0||y>=H) return; uint8_t*p=&bg[(y*W+x)*3]; p[0]=r;p[1]=g;p[2]=b; }
static inline void put(int x,int y,float a,float r,float g,float b){ if(x<0||x>=W||y<0||y>=H||a<=0) return; if(a>1)a=1; uint8_t*p=&fr[(y*W+x)*3]; p[0]+=(r-p[0])*a; p[1]+=(g-p[1])*a; p[2]+=(b-p[2])*a; }

static void tree(float cx,float base,float h,float wdt,float r,float g,float b){
  int tiers=6;
  for(int t=0;t<tiers;t++){ float top=base-h+t*h/tiers*0.85f, bot=top+h/tiers*1.6f, half=wdt*(0.35f+0.65f*(t+1)/tiers)/2;
    for(int y=(int)top;y<=(int)bot;y++){ float u=(y-top)/(bot-top); float hw=half*u; for(int x=(int)(cx-hw);x<=(int)(cx+hw);x++) setc(x,y,r,g,b);
      // snow on branch tips
      if(u>0.9f) for(int x=(int)(cx-hw);x<=(int)(cx+hw);x++) if(rnd()<0.5f) setc(x,y,r+90,g+95,b+105); } }
  for(int y=(int)(base-h*0.1f);y<base+8;y++) for(int x=(int)(cx-wdt*0.04f);x<cx+wdt*0.04f;x++) setc(x,y,r*0.8f,g*0.8f,b*0.8f);
}

typedef struct{ float x0,y0,sp,sz,a,ph,amp; } Fl; static Fl fl[NFL];

int main(int argc,char**argv){
  int F0=argc>1?atoi(argv[1]):0, FN=argc>2?atoi(argv[2]):NF;
  for(int y=0;y<H;y++){ float t=(float)y/H; for(int x=0;x<W;x++){ float dx=(x-W*0.7f)/W, dy=(y-H*0.18f)/H; float moon=expf(-(dx*dx+dy*dy)*40)*35;
      setc(x,y,14+18*t+moon,20+22*t+moon,38+26*t+moon*1.1f); } }
  // moon
  for(int y=0;y<H;y++) for(int x=0;x<W;x++){ float d=hypotf(x-W*0.7f,y-H*0.18f); if(d<55){ float k=d>52?(55-d)/3:1; uint8_t*p=&bg[(y*W+x)*3]; p[0]+= (225-p[0])*k; p[1]+=(228-p[1])*k; p[2]+=(235-p[2])*k; } }
  // ground snow
  for(int y=(int)(H*0.8f);y<H;y++) for(int x=0;x<W;x++){ float u=(y-H*0.8f)/(H*0.2f); setc(x,y,120+40*u,130+40*u,155+35*u); }
  // three layers of trees, far to near
  for(int L=0;L<3;L++){ int n= L==0?14: L==1?9:5; float base=H*(0.62f+0.09f*L);
    float c[3][3]={{40,52,72},{24,34,50},{10,16,24}};
    for(int i=0;i<n;i++){ float h=H*(0.18f+0.10f*L)*(0.7f+rnd()*0.6f); tree(rnd()*W,base+rnd()*H*0.05f,h,h*0.42f,c[L][0],c[L][1],c[L][2]); } }
  for(int y=(int)(H*0.86f);y<H;y++) for(int x=0;x<W;x++){ float u=(y-H*0.86f)/(H*0.14f); setc(x,y,150+50*u,158+50*u,180+45*u); }
  float P=H+60;
  for(int i=0;i<NFL;i++){ float dpt=rnd(); int k=3+(int)(dpt*7); fl[i].sp=k*P/NF; fl[i].x0=rnd()*W; fl[i].y0=rnd()*P;
    fl[i].sz=0.8f+dpt*dpt*4.5f; fl[i].a=0.35f+0.6f*dpt; fl[i].ph=rnd()*6.283f; fl[i].amp=6+dpt*22; }
  for(int f=F0;f<F0+FN;f++){
    memcpy(fr,bg,sizeof bg);
    for(int i=0;i<NFL;i++){
      float y=fmodf(fl[i].y0+fl[i].sp*f,P)-30;
      // horizontal sway: integer cycles per loop keeps it seamless
      float x=fmodf(fl[i].x0+fl[i].amp*sinf(6.2831853f*3*f/NF+fl[i].ph)+W,W);
      float r=fl[i].sz; for(int yy=(int)(y-r-1);yy<=(int)(y+r+1);yy++) for(int xx=(int)(x-r-1);xx<=(int)(x+r+1);xx++){
        float d=hypotf(xx-x,yy-y); float cov=r+0.5f-d; if(cov<=0) continue; if(cov>1) cov=1; put(xx,yy,cov*fl[i].a,235,240,250); }
    }
    fwrite(fr,1,sizeof fr,stdout);
  }
  return 0;
}
