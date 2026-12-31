"""Original score for "What If the Sun Vanished?" (short22): score_vanish.py out.wav
Deliberately NOT the dread palette: a ticking countdown with a pulsing low ostinato and a piano motif up to the lights-out (14.5 s),
0.35 s of silence, one timpani-like hit, then a cold section: glass pads, celesta "ice crystals", low bowed drone, slow falling piano.
D minor. Tonal sounds only (no noise layers). 42 s, 44.1 kHz stereo."""
import sys,wave,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
out=sys.argv[1]; sr=44100; D=42.0; n=int(D*sr); dry=np.zeros((n,2)); wet=np.zeros((n,2)); rng=np.random.default_rng(22)
TV,TE=0.8,14.5
hz=lambda m:440*2**((m-69)/12); Q=lambda d:np.arange(int(d*sr))/sr; sm=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def put(b,t,y,p=0.,g=1.):
    i=int(max(0,t)*sr); y=y[:max(0,n-i)]; b[i:i+len(y),0]+=y*g*np.cos((p+1)*np.pi/4); b[i:i+len(y),1]+=y*g*np.sin((p+1)*np.pi/4)
def lp(y,f): return sosfilt(butter(2,f,'low',fs=sr,output='sos'),y)
def piano(m,d=3.0,v=1.): # additive piano-like tone: slightly stretched partials, faster decay up high
    q=Q(d); f=hz(m); y=sum((1/k**1.3)*np.sin(2*np.pi*f*k*(1+.0004*k*k)*q+k)*np.exp(-q*(1.1+.55*k)) for k in range(1,12) if f*k<9000)
    return v*y*(1-np.exp(-q*900))
def bell(m,d=4.0): # FM bell, inharmonic
    q=Q(d); f=hz(m); i=3.2*np.exp(-q*1.4); return np.sin(2*np.pi*f*q+i*np.sin(2*np.pi*f*1.414*q))*np.exp(-q*.9)*(1-np.exp(-q*600))
def celesta(m,d=2.5): q=Q(d); f=hz(m); return (np.sin(2*np.pi*f*q)+.35*np.sin(2*np.pi*f*4.01*q)*np.exp(-q*6)+.12*np.sin(2*np.pi*f*7.2*q)*np.exp(-q*12))*np.exp(-q*1.8)*(1-np.exp(-q*1200))
def tick(hi=True): q=Q(.06); f=2400 if hi else 1800; return np.sin(2*np.pi*f*q)*np.exp(-q*120)+.5*np.sin(2*np.pi*f*2.7*q)*np.exp(-q*200)
def timp(m,d=5.0,g=1.): # pitch drops a little, membrane-like partials
    q=Q(d); f=hz(m)*(1+.06*np.exp(-q*8)); ph=2*np.pi*np.cumsum(f)/sr
    return g*(np.sin(ph)+.5*np.sin(1.5*ph)*np.exp(-q*2)+.3*np.sin(1.98*ph)*np.exp(-q*3)+.15*np.sin(2.44*ph)*np.exp(-q*5))*np.exp(-q*.7)*(1-np.exp(-q*300))
def sub(d,f0=36.7,g=1.): q=Q(d); return g*np.sin(2*np.pi*(f0*q+10*(1-np.exp(-q*3))))*np.exp(-q*.6)*(1-np.exp(-q*120))
def pulse(m,d,cut): # low synth note for the ostinato: two detuned squares through a low-pass
    q=Q(d); f=hz(m); y=np.sign(np.sin(2*np.pi*f*q))+np.sign(np.sin(2*np.pi*f*1.006*q+1)); return lp(y*np.exp(-q*5)*(1-np.exp(-q*400)),cut)*.5
def glass(ms,d,g=1.): # cold pad: sine clusters with slow beating, long swell
    q=Q(d); y=sum(np.sin(2*np.pi*hz(m)*(1+e)*q+j) for j,m in enumerate(ms) for e in (-.0025,.0025))/len(ms)
    return g*y*sm(0,2.2,q)*(1-sm(d-1.6,d,q))*(1+.15*np.sin(2*np.pi*.23*q))
def bow(m,d,g=1.): # low bowed drone: band-limited saw with slow vibrato
    q=Q(d); f=hz(m)*(1+.004*np.sin(2*np.pi*4.8*q)); ph=2*np.pi*np.cumsum(f)/sr; y=sum(np.sin(k*ph)/k for k in range(1,18) if hz(m)*k<3500)
    return g*lp(y,900)*sm(0,1.5,q)*(1-sm(d-1.2,d,q))
# --- 0 to TE: countdown
put(wet,0,glass([86],TV+.6,1),0,.10); put(dry,TV,sub(4.5,g=1.0),0,.9); put(wet,TV,bell(74,5),-.3,.20); put(wet,TV,bell(62,5),.3,.16)
t=TV+.5; k=0
while t<TE-.35: # clock: one tick per second of video at first, faster toward lights out
    put(dry,t,tick(k%2==0),.5*(-1)**k,.12+.10*(t-TV)/(TE-TV)); per=1.0-.5*(t-TV)/(TE-TV); t+=per/2; k+=1
ost=[50,53,57,53, 50,53,58,53, 50,52,57,52, 49,52,57,52]; bpm=96
t=2.5; i=0
while t<TE-.35: # 16ths of a pulsing ostinato, louder and brighter as the light front moves out
    x=(t-2.5)/(TE-2.85); put(wet,t,pulse(ost[i%16]-12,.3,300+2600*x*x),0,.10+.22*x); t+=60/bpm/4*(1-.18*x); i+=1
for a,ms in [(3.3,[62,65,69]),(5.8,[62,65,70]),(8.3,[61,64,69]),(10.8,[62,65,69,74]),(12.6,[63,67,70,74])]: # piano motif
    for j,m in enumerate(ms): put(wet,a+j*.16,piano(m,3.2,.8),-.4+.3*j,.16)
put(wet,6.1,bell(81,4),.6,.16); put(dry,6.1,timp(38,3,.5),0,.30)   # Mercury dark
put(wet,10.7,bell(79,4),-.6,.18); put(dry,10.7,timp(36,3.5,.6),0,.34) # Venus dark
put(wet,11.0,bow(38,3.15),0,.18); put(wet,11.0,glass([74,77,81],3.15,.8),0,.12) # swell into lights out
# --- TE: hit, then the cold
put(dry,TE,timp(26,7,1.4),0,.70); put(dry,TE,sub(6,30,1.2),0,.9); put(wet,TE,bell(62,6),0,.22); put(wet,TE+.02,piano(26,6,1.2),0,.26)
for a,b,ms,g in [(15.0,21.0,[62,69,74],1),(20.5,25.5,[62,65,72],1),(25.0,31.5,[58,65,70,74],1.1),(31.0,37.5,[57,64,69,72],1.2),(37.0,42,[50,57,62,65,69],1.3)]:
    put(wet,a,glass(ms,b-a+.5,g),0,.13); put(wet,a,bow(ms[0]-24,b-a+.5,g),0,.16)
for a,m,g in [(20.5,31,.5),(25.0,29,.6),(31.0,27,.7),(37.0,26,.9)]: put(dry,a,timp(m,5,g),0,.5); put(wet,a,bell(m+36,5),0,.10)
t=16.0; j=0; ice=[86,89,93,88,91,96,84,93,89,98]
while t<40.5: # celesta crystals, sparse, getting denser as the ice spreads (days -> year), then thinning out
    dens=sm(16,28,t)*(1-sm(33,40,t))*1.0+.25; put(wet,t,celesta(ice[j%10]),.8*np.sin(j*1.7),.07+.05*dens); t+=1.4/(.4+dens)+.15*rng.random(); j+=1
for a,ms in [(17.5,[74,72,69,65]),(23.0,[72,70,69,65]),(28.5,[70,69,65,62]),(34.0,[69,65,62,57]),(38.6,[62,57,53,50])]: # slow falling piano line
    for k,m in enumerate(ms): put(wet,a+k*.55,piano(m,3.5,.7),.3*np.sin(a+k),.13)
# --- mix: reverb, gentle saturation, fades
m=int(4.5*sr); ir=rng.standard_normal((m,2))*np.exp(-np.arange(m)/sr*1.1)[:,None]; ir=sosfilt(butter(1,[180,6500],'band',fs=sr,output='sos'),ir,axis=0); ir/=np.sqrt((ir**2).sum(0))
x=dry+wet*.7+np.stack([fftconvolve(wet[:,c],ir[:,c])[:n] for c in (0,1)],1)*.8
f=int(.01*sr); x[:f]*=np.linspace(0,1,f)[:,None]; g=int(1.4*sr); x[-g:]*=np.linspace(1,0,g)[:,None]**1.5; x/=np.percentile(abs(x),99.9); x=np.tanh(x*1.1); x*=.9/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
