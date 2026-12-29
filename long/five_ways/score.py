"""score.py <timing.json> <vo dir> <out.wav>: original score + sound effects + narration (ducked), 44.1 kHz stereo."""
import sys,wave,numpy as np,soundfile as sf
from scipy.signal import butter,sosfilt,fftconvolve,resample_poly
from timeline import build
L,secs,shots,ie,end=build(sys.argv[1]); VO,OUT=sys.argv[2:4]; sr=44100; n=int((end+.5)*sr); rng=np.random.default_rng(5); S={a:(b,c) for a,b,c in shots}
mus=np.zeros((n,2),np.float32); fx=np.zeros((n,2),np.float32)
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def bp(lo,hi,m): y=sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(m+2000))[2000:]; return y/y.std()
def put(buf,t,y,pan=0,g=1.):
    i=int(t*sr); y=y[:max(0,n-i)]; 
    if i<0: y=y[-i:]; i=0
    buf[i:i+len(y),0]+=y*g*np.cos((pan+1)*np.pi/4)*1.2; buf[i:i+len(y),1]+=y*g*np.sin((pan+1)*np.pi/4)*1.2
hz=lambda m:440*2**((m-69)/12)
# ---- music: slow pads, bass and sparse bells. chords as midi notes, one chord every ~9 s
CH={'rogue':[[38,57,62,65,69],[34,58,62,65,70],[36,55,60,64,67],[33,57,61,64,69]],'hole':[[36,55,60,63,67],[32,56,60,63,68],[39,55,58,63,70],[31,55,59,62,67]],'moon':[[40,55,59,64,67],[36,55,60,64,67],[33,57,60,64,69],[35,54,59,63,66]],'sun':[[33,57,60,64,69],[29,57,60,65,69],[31,55,59,62,67],[28,56,59,64,68]],'nstar':[[38,57,62,65,69],[36,57,60,65,69],[34,58,62,65,70],[33,57,61,64,69]]}
def pad(f,d,br):
    m=int(d*sr); t=np.arange(m)/sr; y=np.zeros(m); env=ss(0,d*.35,t)*(1-ss(d*.60,d,t))
    for k in range(1,7):
        if f*k>6000: break
        for det in (-.0022,.0017): y+=np.sin(2*np.pi*f*k*(1+det)*t+rng.uniform(0,6))*br**(k-1)/k*(1+.25*np.sin(2*np.pi*.11*k*t+k))
    return y*env
def bell(f,d=6.):
    t=np.arange(int(d*sr))/sr; return (np.sin(2*np.pi*f*t+1.2*np.exp(-t*3)*np.sin(2*np.pi*2.0*f*t))*np.exp(-t*.95)+.3*np.sin(2*np.pi*f*3.0*t)*np.exp(-t*2.5))*(1-np.exp(-t*250))
for s,(a,b) in secs.items():
    t=a+.2; i=0; step=(b-a)/round((b-a)/9.5)
    while t<b-3:
        c=CH[s][i%4]; pr=(t-a)/(b-a); d=min(step*1.65,b+2.5-t)
        for j,m in enumerate(c): put(mus,t,pad(hz(m),d,.42+.18*pr),pan=(j-2)*.28,g=(.075 if j else .15)*(.75+.5*pr))
        if i%2==0 or pr>.5: put(mus,t,pad(hz(c[0]-12),d,.3),g=.12)
        for q in range(3): put(mus,t+step*(.12+.27*q)+rng.uniform(-.1,.1),bell(hz(c[1+(q*2+i)%4]+12)),pan=rng.uniform(-.6,.6),g=.050*(1.1-.4*pr))
        t+=step; i+=1
t=np.arange(int(ie*sr))/sr; put(mus,0,pad(hz(38),ie+2,.5),g=.16); put(mus,0,pad(hz(26),ie+2,.4),g=.14)
for k in range(int((ie-6)/1.2)): m=int(.5*sr); q=np.arange(m)/sr; put(mus,6.4+k*1.2,np.sin(2*np.pi*(52*q+6*(1-np.exp(-q*30))))*np.exp(-q*9),g=.20+.02*k)
# ---- effects
def boom(g=1.,d=7.,f=27.): q=np.arange(int(d*sr))/sr; return g*(1.2*np.sin(2*np.pi*(f*q+26*(1-np.exp(-q*3))))*np.exp(-q*.7)+bp(25,220,len(q))*np.exp(-q*.75)*.6+bp(500,7000,len(q))*np.exp(-q*5)*.30)*(1-np.exp(-q*400))
def rumble(d,lo=22,hi=190): q=np.arange(int(d*sr))/sr; return bp(lo,hi,len(q))*ss(0,d*.4,q)*(1-ss(d*.72,d,q))*(.7+.3*np.sin(2*np.pi*.37*q))
def crackle(d,dens=20,lo=400,hi=6000): q=np.arange(int(d*sr))/sr; r=np.interp(q,np.arange(0,d+.1,.016),rng.random(int(np.ceil((d+.1)/.016)))**dens); return r*bp(lo,hi,len(q))*ss(0,d*.4,q)*(1-ss(d*.7,d,q))
def wind(d,lo=400,hi=2800): q=np.arange(int(d*sr))/sr; return bp(lo,hi,len(q))*(.55+.45*np.sin(2*np.pi*.13*q+1))*ss(0,2,q)*(1-ss(d-2,d,q))
def whoosh(d=2.2,hi=2600): q=np.arange(int(d*sr))/sr; return bp(120,hi,len(q))*np.exp(-((q-d*.55)/(d*.20))**2)
def riser(d): q=np.arange(int(d*sr))/sr; return (bp(300,5000,len(q))*.5+np.sin(2*np.pi*np.cumsum(60+140*(q/d)**3)/sr)*.5)*(q/d)**2.5
for s,(a,b) in secs.items(): put(fx,a+.15,boom(.55,5,32)); put(fx,a-.9,whoosh(),g=.10)
at=lambda k:S[k][0]; D=lambda k:S[k][1]
put(fx,0,boom(1.1)); put(fx,.2,crackle(5.5,8,120,2500),g=.5); put(fx,0,rumble(7),g=.35)
put(fx,at('r3'),rumble(D('r3')+7),g=.16); put(fx,at('r4')+1,whoosh(5,900),g=.22); put(fx,at('r5'),rumble(D('r5')+D('r6')+3),g=.34); put(fx,at('r5')+1,wind(D('r5')+3,150,1300),g=.10); put(fx,at('r6'),crackle(D('r6')+3),g=.55); put(fx,at('r7'),boom(.5)); put(fx,at('r8'),whoosh(4,1200),g=.16); put(fx,at('r9')+2,wind(D('r9')+D('r10')+6),g=.045); put(fx,at('r10'),crackle(D('r10'),34,1500,9000),g=.28)
put(fx,at('h1'),rumble(D('h1')+3,30,300),g=.20); put(fx,at('h2')-.2,riser(3.4),g=.30); put(fx,at('h2')+3.3,boom(1.15,9,24)); put(fx,at('h4'),riser(D('h4')+1.0),g=.16); put(fx,at('h5')+.95,boom(.55,5,30)); put(fx,at('h6')+5.05,boom(.22,3,40)); put(fx,at('h8'),wind(D('h8')+D('h9')+D('h10')+D('h11')-1),g=.050); put(fx,at('h8')+3,crackle(20,34,1500,9000),g=.26)
put(fx,at('m3'),wind(D('m3')+2,140,1300),g=.12)
for k in range(4): put(fx,at('m4')+.8+3.1*k,rumble(4.5),g=.30+.05*k)
put(fx,at('m4')+4,crackle(9),g=.4); put(fx,at('m6'),rumble(D('m6')+2),g=.30); put(fx,at('m6')+7,crackle(D('m6')-6),g=.55); put(fx,at('m6')+D('m6')-3,riser(3),g=.22); put(fx,at('m7'),boom(1.15,8,25)); put(fx,at('m7')+.3,crackle(5,8,150,2500),g=.5)
put(fx,at('m9')+1,rumble(D('m9')+D('m10')+3),g=.42)
for k in range(34): x=at('m9')+2.2+(D('m9')+D('m10')-3)*(k/34)**.75; put(fx,x,boom(1,2.6,38)*.9,pan=rng.uniform(-.8,.8),g=rng.uniform(.06,.20)); put(fx,x-.5,whoosh(1.0,4500),pan=rng.uniform(-.8,.8),g=.05)
put(fx,at('m10'),crackle(D('m10')+2,12),g=.45); put(fx,at('m11'),wind(D('m11')+1,200,1500),g=.07)
for k,g in (('s3',.07),('s5',.14),('s7',.20)): put(fx,at(k),rumble(D(k)+2.5,35,320),g=g)
put(fx,at('s6'),wind(D('s6')+D('s7')+D('s8')+2,500,5200),g=.060); put(fx,at('s8'),rumble(D('s8')+D('s9')),g=.25); put(fx,at('s9'),crackle(D('s9')+3,12),g=.5); put(fx,at('s10'),rumble(D('s10')+4,25,360),g=.42); put(fx,at('s10')+1,riser(D('s10')-1),g=.32); put(fx,at('s11'),boom(1.2,9,24)); put(fx,at('s11'),rumble(D('s11')+D('s12'),30,300),g=.22)
put(fx,at('n2'),rumble(D('n2'),45,400),g=.10)
tc=at('n5'); d=tc-at('n3'); q=np.arange(int(d*sr))/sr; tau=np.maximum(100*((d-q)/d)**2.2,.0015); ph=2*np.pi*np.cumsum(np.minimum(24*(100/tau)**.375,1500))/sr; u=q/d; put(fx,at('n3'),(.5*np.sin(ph)+.3*np.sin(2*ph)+.15*np.sin(3*ph))*(.16+.55*u**3)*ss(0,2,q)*(1-ss(d-.05,d,q)),g=.42)
put(fx,tc,boom(1.35,10,23)); put(fx,at('n6'),wind(D('n6')+2,400,4500),g=.075); put(fx,at('n6')+3,crackle(D('n6')+D('n7'),12),g=.4); put(fx,at('n6'),rumble(D('n6')+D('n7')+D('n8')+1),g=.30); put(fx,at('n10'),rumble(D('n10')),g=.18); put(fx,at('n12'),rumble(D('n12')+1),g=.45); put(fx,at('n13')-6.3,riser(6.3),g=.36); put(fx,at('n13'),boom(1.6,9.3,22)); put(fx,at('n13')+.2,crackle(7.5,8,120,2500),g=.55); put(fx,at('n13'),rumble(8.5),g=.5)
# reverb on the music, a little on effects
ir=np.random.default_rng(1).standard_normal((int(3.2*sr),2))*np.exp(-np.arange(int(3.2*sr))/sr*1.9)[:,None]; ir=sosfilt(butter(2,[180,4200],'band',fs=sr,output='sos'),ir,axis=0); ir/=np.sqrt((ir**2).sum(0))
for c in (0,1): mus[:,c]=mus[:,c]*.75+fftconvolve(mus[:,c],ir[:,c])[:n]*.55; fx[:,c]=fx[:,c]+fftconvolve(fx[:,c],ir[:,c])[:n]*.14
# ---- narration
v=np.zeros(n,np.float32)
for (s,i),(a,d) in L.items(): y,r0=sf.read(f'{VO}/{s}_{i:02d}.wav'); y=resample_poly(y,sr//300,r0//300); k=int(a*sr); v[k:k+len(y)]+=y[:n-k]
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); low=sosfilt(butter(1,[110,240],'band',fs=sr,output='sos'),v); hi=sosfilt(butter(1,[2600,6500],'band',fs=sr,output='sos'),v); v=v+.22*low+.18*hi
env=np.sqrt(np.convolve(v[::44]**2,np.ones(30)/30,'same')); g=np.minimum(1,(env/.09+1e-9)**-.38)*1.0; g=np.convolve(g,np.ones(40)/40,'same'); v*=np.interp(np.arange(n),np.arange(len(g))*44,g); act=env[np.abs(env)>.02]; v*=.125/np.sqrt((act**2).mean())/1.0*1.0
talk=(env>.012).astype(float); k=np.ones(400)/400; talk=np.clip(np.convolve(talk,k,'same')*1.6,0,1); duck=np.interp(np.arange(n),np.arange(len(talk))*44,1-.58*talk)
room=fftconvolve(v,ir[:int(.6*sr),0]*np.exp(-np.arange(int(.6*sr))/sr*8))[:n]
mm=mus/np.sqrt((mus**2).mean())*.050; ff=fx/np.sqrt((fx**2).mean())*.060
x=(mm+ff)*duck[:,None]+(v+.05*room)[:,None]*1.0; f=int(.05*sr); x[:f]*=np.linspace(0,1,f)[:,None]; x[-int(2*sr):]*=np.linspace(1,0,int(2*sr))[:,None]
x=np.where(abs(x)>.6,np.sign(x)*(.6+.38*np.tanh((abs(x)-.6)/.38)),x)
with wave.open(OUT,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((np.clip(x,-1,1)*32767).astype('<i2').tobytes())
db=lambda y:round(20*np.log10(np.sqrt((y**2).mean())+1e-9),1)
for s,(a,b) in secs.items(): print(s,'bg',[db(((mm+ff)*duck[:,None])[int(k*sr):int((k+10)*sr)]) for k in np.arange(a,b-9,10)])
print('voice',db(v[abs(v)>.01]),'peak',abs(x).max())
