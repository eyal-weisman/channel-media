"""Original score for the teaspoon Short: score.py out.wav [breaks: mug cup glass release, seconds]. A new palette (not dread, not the countdown):
a spoon tapped on porcelain, glass-harmonica tones, objects as tuned ceramic and glass modes, a low rising pull, silence, one huge hit,
war drums that speed up with the shock front, low horns, and the same spoon tap to end. G minor, 36 s, tonal sounds only."""
import sys,wave,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
out=sys.argv[1]; bk=[float(x) for x in sys.argv[2:6]] or [2.77,3.57,4.40,6.93]; REL=bk[3] if len(bk)>3 else 6.93; HIT=REL+.62; END=29.6; D=35.5; sr=44100; n=int(D*sr); dry=np.zeros((n,2)); wet=np.zeros((n,2)); R=np.random.default_rng(5)
hz=lambda m:440*2**((m-69)/12); Q=lambda d:np.arange(int(d*sr))/sr; sm=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def put(b,t,y,p=0.,g=1.):
    i=int(max(0,t)*sr); y=y[:max(0,n-i)]; b[i:i+len(y),0]+=y*g*np.cos((p+1)*np.pi/4); b[i:i+len(y),1]+=y*g*np.sin((p+1)*np.pi/4)
lp=lambda y,f:sosfilt(butter(2,f,'low',fs=sr,output='sos'),y)
def modes(f,rat,dec,d,bright=1.): q=Q(d); return sum(bright**k/(1+.35*k)*np.sin(2*np.pi*f*r*q+k)*np.exp(-q*e) for k,(r,e) in enumerate(zip(rat,dec)))*(1-np.exp(-q*3000))
spoon=lambda f=2093,d=3.2: modes(f,(1,2.76,5.40,.501),(1.7,3.2,7,2.2),d,.8)
cer=lambda f,d=.9: modes(f,(1,1.58,2.24,2.92,3.9),(9,12,16,22,30),d,.9)
gls=lambda f,d=1.6: modes(f,(1,2.32,4.25,6.63),(4,6,9,14),d,.85)
def harm(m,d,a=1.5): q=Q(d); f=hz(m)*(1+.0025*np.sin(2*np.pi*4.3*q)); ph=2*np.pi*np.cumsum(f)/sr; return (np.sin(ph)+.22*np.sin(2*ph)+.10*np.sin(3.01*ph))*sm(0,a,q)*(1-sm(d-1.2,d,q))*(1+.10*np.sin(2*np.pi*3.1*q))
def horn(m,d,g=1.): q=Q(d); f=hz(m); e=sm(0,.35,q)*(1-sm(d-.7,d,q)); y=sum(np.sin(2*np.pi*f*k*q*(1+dt)+k)/k**(1.9-.9*e) for k in range(1,16) for dt in (-.0016,.0019)); return g*lp(y,1500)*e
def drum(f=52,d=1.3,g=1.): q=Q(d); ph=2*np.pi*(f*q+f*.055*(1-np.exp(-q*26))*1.6); return g*(np.sin(ph)*np.exp(-q*4.2)+.45*np.sin(1.59*ph)*np.exp(-q*7)+.25*np.sin(2.14*ph)*np.exp(-q*11))*(1-np.exp(-q*900))
def boom(d=7.): q=Q(d); return np.sin(2*np.pi*(27*q+22*(1-np.exp(-q*2.6))))*np.exp(-q*.55)+.6*np.sin(2*np.pi*(41*q+40*(1-np.exp(-q*4))))*np.exp(-q*1.1)
# kitchen
put(wet,.0,spoon(),.0,.34); put(wet,0,harm(79,REL-.4,2.0),-.5,.030); put(wet,1.0,harm(86,REL-1.4,2.5),.5,.022)
q=Q(REL-.55); f=30*(1+2.6*(q/q[-1])**2.6); ph=2*np.pi*np.cumsum(f)/sr; put(dry,.55,(np.sin(ph)+.5*np.sin(2*ph)+.3*np.sin(3*ph)*sm(2,6,q))*sm(0,2.5,q)*(.35+.65*(q/q[-1])**1.5)*(1-sm(q[-1]-.05,q[-1],q)),0,.42)
for k in range(22): t=1.15+2.6*R.random()**.8; put(wet,t,cer(R.uniform(900,2400),.35),R.uniform(-.7,.7),.045)
for t,fn,fr,k,g in ((bk[0],cer,620,16,.17),(bk[1],cer,840,16,.17),(bk[2],gls,1650,22,.12)):
    put(dry,t,drum(66,.8),0,.32); put(wet,t,fn(fr,1.4),0,g*1.3)
    for i in range(k): put(wet,t+.55*R.random()**2.2,fn(fr*R.uniform(1.1,4.2),.7),R.uniform(-.9,.9),g*R.uniform(.25,.8))
for i,m in enumerate((67,70,74,79,82)): put(wet,4.6+i*.42,harm(m,REL-4.6-i*.42+.02,1.4),.4*(-1)**i,.030+.012*i) # cluster climbs, then everything stops
dry[int((REL+.04)*sr):int(HIT*sr)]*=.0; 
# the blast
put(dry,HIT,boom(),0,1.15); put(dry,HIT,drum(44,2.2),0,.9); put(wet,HIT,horn(31,6.5),0,.17); put(wet,HIT+.02,horn(38,6.5),-.3,.10); put(wet,HIT+.1,gls(1046,3),.2,.06)
ch=[(12.0,(31,38,46,50)),(16.0,(27,39,46,51)),(20.0,(32,39,48,51)),(23.4,(26,38,45,50)),(26.4,(26,38,48,54))]
for i,(a,ms) in enumerate(ch):
    b=ch[i+1][0] if i<4 else END
    for j,m in enumerate(ms): put(wet,a,horn(m,b-a+.35,1),(j-1.5)*.35,(.10 if j<2 else .062)*(1+.12*i))
    put(wet,a+.3,harm(ms[-1]+24,b-a,1.6),.5*(-1)**i,.035)
t=10.6; k=0
while t<END-.25: # drums run with the front
    x=(t-10.6)/(END-10.6); a=(1,.45,.6)[k%3]; put(dry,t,drum(50 if k%3==0 else 63,1.2),.25*((k%3)-1),(.34+.30*x)*a); 
    if x>.45 and k%3==2: put(dry,t+.11,drum(74,.5),.4,.16*x)
    t+=.62-.34*x; k+=1
for i in range(70): t=16+13*R.random()**.9; put(wet,t,gls(R.uniform(1800,4600),.5),R.uniform(-1,1),.012) # falling debris glints
put(dry,END,boom(5.5),0,.95); put(dry,END,drum(40,2),0,.8); put(wet,END,horn(31,5.2),0,.13); put(wet,END+.3,harm(74,4.6),.3,.035); put(wet,END+.3,harm(67,4.6),-.3,.035); put(wet,33.2,spoon(2093,2.3),0,.30)
m=int(4*sr); ir=R.standard_normal((m,2))*np.exp(-np.arange(m)/sr*1.35)[:,None]; ir=sosfilt(butter(1,[160,7000],'band',fs=sr,output='sos'),ir,axis=0); ir/=np.sqrt((ir**2).sum(0))
r=np.stack([fftconvolve(wet[:,c],ir[:,c])[:n] for c in (0,1)],1)*.9; g=np.ones(n); i0,i1=int((REL+.02)*sr),int(HIT*sr); g[i0:i1]=np.linspace(1,.04,i1-i0)**1.5; w=wet*.8+r; w*=g[:,None]
x=dry+w; f=int(.004*sr); x[:f]*=np.linspace(0,1,f)[:,None]; e=int(.7*sr); x[-e:]*=np.linspace(1,0,e)[:,None]; x/=np.percentile(abs(x),99.7); x=np.tanh(x*1.05); x*=.9/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
