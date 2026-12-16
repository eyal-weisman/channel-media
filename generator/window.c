// Rain on a window with blurred city bokeh behind it. Seamless loop. Raw RGB24 to stdout.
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
#define NS 900   /* static beads */
#define NM 70    /* sliding drops */

static float bgf[W*H*3]; static uint8_t bg[W*H*3], fr[W*H*3];
static unsigned rs=777; static float rnd(){ rs=rs*1664525u+1013904223u; return (rs>>8)/16777216.0f; }

static void add_glow(float cx,float cy,float r,float R,float G,float B,float a){
  int x0=cx-r*2.5f,x1=cx+r*2.5f,y0=cy-r*2.5f,y1=cy+r*2.5f;
  for(int y=y0;y<=y1;y++){ if(y<0||y>=H) continue; for(int x=x0;x<=x1;x++){ if(x<0||x>=W) continue;
    float dx=x-cx,dy=y-cy,d=sqrtf(dx*dx+dy*dy)/r;
    float k = d<1? (0.75f+0.25f*d*d) : expf(-(d-1)*(d-1)*6)*0.9f; // flat disc with soft edge
    k*=a; float*p=&bgf[(y*W+x)*3]; p[0]+=R*k; p[1]+=G*k; p[2]+=B*k; } }
}

static inline uint8_t px(float*p,int c){ return p[c]>255?255:(p[c]<0?0:(uint8_t)p[c]); }
static inline void put(int x,int y,float a,float r,float g,float b){
  if(x<0||x>=W||y<0||y>=H||a<=0) return; if(a>1)a=1; uint8_t*p=&fr[(y*W+x)*3];
  p[0]+= (r-p[0])*a; p[1]+=(g-p[1])*a; p[2]+=(b-p[2])*a; }

// a lens-like drop: samples background shifted & flipped (refraction), dark rim, highlight
static void drop(float cx,float cy,float r,float alpha){
  int x0=cx-r-2,x1=cx+r+2,y0=cy-r*1.15f-2,y1=cy+r*1.15f+2;
  for(int y=y0;y<=y1;y++) for(int x=x0;x<=x1;x++){
    if(x<0||x>=W||y<0||y>=H) continue;
    float dx=(x-cx)/r, dy=(y-cy)/(r*1.15f), d=sqrtf(dx*dx+dy*dy); if(d>1.05f) continue;
    float cov = d<0.95f?1:(1.05f-d)/0.1f;
    int sx=(int)(cx-dx*r*3.5f), sy=(int)(cy-dy*r*3.5f); if(sx<0)sx=0; if(sx>=W)sx=W-1; if(sy<0)sy=0; if(sy>=H)sy=H-1;
    uint8_t*s=&bg[(sy*W+sx)*3];
    float shade = 1.15f - 0.55f*powf(d,4); // darker rim
    float r_=s[0]*shade+8, g_=s[1]*shade+8, b_=s[2]*shade+10;
    if(r_>255)r_=255; if(g_>255)g_=255; if(b_>255)b_=255;
    put(x,y,cov*alpha,r_,g_,b_);
    float hx=dx+0.35f, hy=dy+0.45f; float h=expf(-(hx*hx+hy*hy)*28); // highlight top-left
    if(h>0.02f) put(x,y,h*0.8f*alpha*cov,240,240,250);
  }
}

typedef struct{ float x,y,r; } Bead; static Bead bd[NS];
typedef struct{ float x,y0,r,sp,wob,ph; } Slide; static Slide sl[NM];

int main(int argc,char**argv){
  int F0=argc>1?atoi(argv[1]):0, FN=argc>2?atoi(argv[2]):NF;
  // background: dark gradient + bokeh lights
  for(int y=0;y<H;y++) for(int x=0;x<W;x++){ float t=(float)y/H; float*p=&bgf[(y*W+x)*3]; p[0]=10+8*t; p[1]=12+10*t; p[2]=22+14*t; }
  for(int i=0;i<140;i++){ float y=H*(0.25f+rnd()*0.75f), r=18+rnd()*70*(0.4f+0.6f*(float)y/H);
    float t=rnd(); float R,G,B; if(t<0.55f){R=255;G=170+rnd()*50;B=70;} else if(t<0.8f){R=255;G=90;B=70;} else {R=110;G=170;B=255;}
    add_glow(rnd()*W,y,r,R,G,B,0.10f+rnd()*0.25f); }
  for(int i=0;i<W*H*3;i++) bg[i]=px(bgf,i);
  for(int i=0;i<NS;i++){ bd[i].x=rnd()*W; bd[i].y=rnd()*H; float u=rnd(); bd[i].r=1.5f+u*u*u*9; }
  float P=H+200;
  for(int i=0;i<NM;i++){ sl[i].x=rnd()*W; sl[i].y0=rnd()*P; sl[i].r=5+rnd()*7; int k=1+(int)(rnd()*4); sl[i].sp=k*P/NF; sl[i].wob=2+rnd()*5; sl[i].ph=rnd()*6.28f; }
  for(int f=F0;f<F0+FN;f++){
    memcpy(fr,bg,sizeof bg);
    // faint rain behind the glass
    unsigned save=rs; rs=99;
    for(int i=0;i<500;i++){ float x0=rnd()*W, y0=rnd()*(H+150); int k=40+(int)(rnd()*40); float sp=k*(H+150.f)/NF;
      float y=fmodf(y0+sp*f,H+150)-150, x=x0+y*0.08f; if(x>=W) x-=W; float len=sp*1.3f;
      for(int j=0;j<(int)len;j++) put((int)(x+j*0.08f),(int)(y+j),0.10f,170,180,200); }
    rs=save;
    for(int i=0;i<NS;i++) drop(bd[i].x,bd[i].y,bd[i].r,0.9f);
    for(int i=0;i<NM;i++){
      float y=fmodf(sl[i].y0+sl[i].sp*f,P)-100; float x=sl[i].x+sinf(y*0.01f+sl[i].ph)*sl[i].wob;
      // trail
      for(int j=1;j<160;j++){ float yy=y-j*1.2f, xx=sl[i].x+sinf(yy*0.01f+sl[i].ph)*sl[i].wob; float a=0.22f*(1-j/160.f);
        for(int w=-2;w<=2;w++) put((int)xx+w,(int)yy,a*(1-fabsf(w)/3.f),200,205,220); }
      drop(x,y,sl[i].r,1.0f);
    }
    fwrite(fr,1,sizeof fr,stdout);
  }
  return 0;
}
