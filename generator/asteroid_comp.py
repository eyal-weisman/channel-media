"""One continuous shot for the asteroid Short: asteroid_comp.py a.mp4 g.mp4 track.txt clips_dir out_story.mp4
Story time: code approach (0-9.4), Flow fall (9.15-12.4), impact and debris on the SAME ground plate (12.4-21.4), code pull-back (20.6-38.9)."""
import sys, subprocess, numpy as np, cv2
A,G,TR,D,OUT=sys.argv[1:]; W,H=1080,1920; TI,TG,END=12.4,20.6,38.9; IP=(670,1290)
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def clip(n):
    c=cv2.VideoCapture(f'{D}/{n}.mp4'); f=[]
    while True:
        ok,i=c.read()
        if not ok: break
        f.append(i)
    return f
fall,imp,ej=clip('fall'),clip('impact'),clip('ejecta')
def at(f,t):                                   # frame at clip time t, blended, upscaled, float 0..1
    x=np.clip(t*24,0,len(f)-1.001); i=int(x); w=x-i; a=f[i].astype(np.float32)*(1-w)+f[i+1].astype(np.float32)*w; return cv2.resize(a,(W,H),interpolation=cv2.INTER_CUBIC).clip(0,255)/255
yy,xx=np.mgrid[0:H,0:W].astype(np.float32)
# clean plate: last fall frame without the asteroid and its trail (mirrored neighbours, black sky)
P=at(fall,7.9); L=P.copy(); x0,x1=int(.47*W),int(.86*W)
for x in range(x0,x1):
    w=ss(0,1,(x-x0)/(x1-x0)); L[:,x]=P[:,x0-(x-x0)]*(1-w)+P[:,min(W-1,x1+int((x1-x)*.35))]*w
m=(ss(x0-1,x0+50,xx)*(1-ss(x1-50,x1,xx))*(1-ss(.60*H,.70*H,yy)))[...,None]; P=P*(1-m)+L*m
sky=(1-ss(.50*H,.515*H,yy))[...,None]; P=P*(1-sky)
rng=np.random.default_rng(3)
for _ in range(420):
    x,y,b=rng.integers(4,W-4),rng.integers(4,int(.5*H)),.08+.6*rng.random()**6; cv2.circle(P,(int(x),int(y)),1,(b,b,b),-1,cv2.LINE_AA)
dm=np.exp(-(((xx-.565*W)/(.40*W))**4+((yy-.615*H)/(.13*H))**4))[...,None]
em=(1-ss(985,1140,yy))[...,None]; ed=np.minimum(np.minimum(xx,W-xx)/300,yy/420).clip(0,1); ed=(ed*ed*(3-2*ed))[...,None]
nz=sum(cv2.resize(rng.random((int(H/c),int(W/c))).astype(np.float32),(W,H),interpolation=cv2.INTER_CUBIC)*a for c,a in[(130,.42),(60,.27),(27,.17),(12,.09),(6,.05)])[...,None]; nz=((nz-.32)/.36).clip(0,1); hz=lambda q:ss(1002,1034,yy)[...,None] if q>.97 else 1.0
def aff(i,s,src,dst,b=cv2.BORDER_CONSTANT): return cv2.warpAffine(i,np.float32([[s,0,dst[0]-s*src[0]],[0,s,dst[1]-s*src[1]]]),(W,H),flags=cv2.INTER_LINEAR,borderMode=b)
scr=lambda a,b:1-(1-a.clip(0,1))*(1-b.clip(0,1))
track=np.loadtxt(TR)
def sparks(tau,s,pos):
    e=at(ej,.28+tau*.85); e=((e-.10)/.90).clip(0,1)*em*(ed*(1-ss(.8,.98,s))+ss(.8,.98,s)); return aff(e,1.12*s,(594,1118),pos)
def impact(tau,s=1.0,pos=IP):
    b=aff(P,s*(1+.004*tau),IP,pos,cv2.BORDER_REFLECT); k=ss(0,4.5,tau); r=np.hypot((xx-pos[0])/s,(yy-pos[1])/s/.55)
    lit=np.exp(-(r/520)**2)[...,None]*(1-.35*k); b=b*(1-.55*k)*(np.float32([.80,.86,1.0])*k+(1-k))+b*lit*np.float32([.10,.38,.95])*.9
    R=150+330*tau**.8; ring=np.exp(-((r-R)/(14+R*.07))**2)*(1-ss(500,1500,R)); b=b+hz(s)*(ring*.42)[...,None]*np.float32([.85,.95,1])*(.35+b)
    d=at(imp,min(.42,.05+tau*.25)); d=((d-.42)/.58).clip(0,1)*dm; d=hz(s)*aff(d,s*(1+.45*ss(0,7,tau)),(610,1185),pos); c=ss(.5,5,tau)
    d=d*(np.float32([1,1,1])*(1-c)+np.float32([.10,.42,1.0])*c)*(1-.45*ss(2,8,tau))*((1-c)+c*(.22+1.35*nz**1.5)); b=scr(b,d)
    return scr(b,sparks(tau,s,(pos[0],pos[1]-42*s)))
enc=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-preset','ultrafast','-crf','10','-pix_fmt','yuv420p',OUT],stdin=subprocess.PIPE)
ca,cg=cv2.VideoCapture(A),cv2.VideoCapture(G)
for f in range(int(END*30)):
    s=f/30; o=None
    if s<9.4-1e-6: ok,i=ca.read(); o=i.astype(np.float32)/255
    if 9.15<=s<TI:
        ct=7.92*((s-9.15)/(TI-9.15))**1.45; c=aff(at(fall,ct),1,(0,0),(0,230*(1-ss(0,1.5,ct)))); w=ss(9.15,9.4,s); o=c if o is None else o*(1-w)+c*w
    if TI<=s<TG+.8:
        tau=s-TI; sh=9*np.exp(-tau*1.6); q=1.0; pos=IP
        if s>=TG: t=track[int(round((s-TG)*30))]; q=t[3]/3800; pos=(t[1],t[2])
        o=impact(tau,q*(1.012 if q==1 else 1.0),(pos[0]+sh*np.sin(s*61),pos[1]+sh*np.cos(s*53)))
    if s>=TG:
        ok,i=cg.read(); g=i.astype(np.float32)/255; w=ss(TG,TG+.8,s); t=track[int(round((s-TG)*30))]; q=t[3]/3800; fd=1-ss(TG+.9,TG+2.6,s)
        if fd>0: g=scr(g,sparks(s-TI,max(q,.02),(t[1],t[2]-42*q))*fd)
        o=g if o is None or w>=1 else o*(1-w)+g*w
    fl=np.interp(s,[TI-.14,TI+.03,TI+.16,TI+.75],[0,1,.95,0])
    if fl>0:
        r=np.hypot(xx-(690 if s<TI else IP[0]),yy-1290); a=np.exp(-(r/(60+2600*fl**1.6))**2)*min(1,fl*1.6); o=scr(o,a[...,None]*np.float32([.93,.98,1]))
    enc.stdin.write((o.clip(0,1)*255+.5).astype(np.uint8).tobytes())
enc.stdin.close(); enc.wait()
