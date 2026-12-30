// droplet erosion on a float32 NxN height map (in place)
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
static uint64_t s=88172645463325252ull; static float rnd(void){s^=s<<13;s^=s>>7;s^=s<<17;return (s>>40)/16777216.f;}
int main(int c,char**v){int N=atoi(v[2]);long D=atol(v[3]);float*h=malloc(4L*N*N);FILE*f=fopen(v[1],"rb");fread(h,4,(long)N*N,f);fclose(f);
#define A(X,Y) h[(long)(Y)*N+(X)]
for(long i=0;i<D;i++){float x=rnd()*(N-3)+1,y=rnd()*(N-3)+1,dx=0,dy=0,sp=1,w=1,sd=0;for(int k=0;k<70;k++){int X=x,Y=y;float u=x-X,t=y-Y,a=A(X,Y),b=A(X+1,Y),e=A(X,Y+1),g=A(X+1,Y+1),gx=(b-a)*(1-t)+(g-e)*t,gy=(e-a)*(1-u)+(g-b)*u,H=a*(1-u)*(1-t)+b*u*(1-t)+e*(1-u)*t+g*u*t;dx=dx*.08f-gx*.92f;dy=dy*.08f-gy*.92f;float l=sqrtf(dx*dx+dy*dy);if(l<1e-7f)break;dx/=l;dy/=l;float nx=x+dx,ny=y+dy;if(nx<1||ny<1||nx>=N-2||ny>=N-2)break;int P=nx,Q=ny;float p=nx-P,q=ny-Q,nh=A(P,Q)*(1-p)*(1-q)+A(P+1,Q)*p*(1-q)+A(P,Q+1)*(1-p)*q+A(P+1,Q+1)*p*q,dh=nh-H,cap=fmaxf(-dh,.0008f)*sp*w*5;
if(sd>cap||dh>0){float z=dh>0?fminf(dh,sd):(sd-cap)*.25f;sd-=z;A(X,Y)+=z*(1-u)*(1-t);A(X+1,Y)+=z*u*(1-t);A(X,Y+1)+=z*(1-u)*t;A(X+1,Y+1)+=z*u*t;}else{float z=fminf((cap-sd)*.25f,-dh);sd+=z;float W=0,ws[25];int n=0;for(int j=-2;j<=2;j++)for(int m=-2;m<=2;m++){float r=fmaxf(0,2.3f-sqrtf(j*j+m*m));ws[n++]=r;W+=r;}n=0;for(int j=-2;j<=2;j++)for(int m=-2;m<=2;m++,n++){int a1=X+m,b1=Y+j;if(a1>=0&&b1>=0&&a1<N&&b1<N)A(a1,b1)-=z*ws[n]/W;}}
sp=sqrtf(fmaxf(0,sp*sp-dh*3));w*=.985f;x=nx;y=ny;}}
f=fopen(v[1],"wb");fwrite(h,4,(long)N*N,f);fclose(f);}
