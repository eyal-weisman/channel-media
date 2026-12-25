"""Sound + narration for "Earth stops spinning": spin_audio.py out.wav voice_dir. Clip time c = ctime(t) from spin_comp.py."""
import sys, wave, numpy as np, soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly
from spin_comp import ctime, OPEN, REW, TOT
out,vd=sys.argv[1:3]; rng=np.random.default_rng(11); sr=44100; n=int(TOT*sr); t=np.arange(n)/sr; c=ctime(t)
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
E=lambda x,y:np.interp(c,x,y)
def ch(k):
    gust=1+.35*np.sin(2*np.pi*t*.31+k)+.2*np.sin(2*np.pi*t*.83+2*k)
    x=nz(40,160)*E([0,8,9,30],[.10,.12,.30,.35])                                             # low planet rumble
    x+=nz(180,1400)*E([0,7,8.5,11,16,30],[.01,.02,.25,.45,.55,.65])*gust                   # wind roar
    x+=nz(1200,7000)*E([8.5,11,16,30],[0,.10,.16,.18])*gust                                  # wind hiss and sand
    x+=nz(120,2500)*E([14,16.5,19,24,30],[0,.35,.55,.6,.5])*(1+.3*np.sin(t*1.3+k))           # ocean surge
    cr=np.interp(t,np.arange(800)*.04,rng.random(800)**6); x+=nz(70,1800)*cr*E([12,14,22,25],[0,.7,.6,0])   # debris
    pad=E([0,6,8.2,9],[.5,.6,.3,0]); x+=pad*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6))*(.6+.4*np.sin(t*w)) for f,a,w in [(98,.06,.4),(146.8,.04,.7),(196,.025,1.0)])   # calm before
    dk=E([20,24,30],[0,.5,.8]); x+=dk*sum(a*np.sin(2*np.pi*f*t+k)*(.6+.4*np.sin(t*w)) for f,a,w in [(55,.10,.3),(82.4,.06,.5)])   # dark ending tone
    return x
m=np.stack([ch(0),ch(1)],1)
def hit(at,a,f=42,d=1.8): q=np.clip(t-at,0,None); return ((t>=at)*(np.sin(2*np.pi*(f*.55*q+f*.6*(1-np.exp(-q*7))/7))*np.exp(-q*d)*a+nz(40,1200)*np.exp(-q*7)*a*.25))[:,None]
m=m+hit(0,1.3)+hit(OPEN+REW,.5)+hit(10.15,1.4,36,1.1)+hit(19.3,.9)+hit(27.0,1.1,34,.9)
k=np.clip((t-OPEN)/REW,0,1); on=(t>=OPEN)&(t<OPEN+REW); m+=(on*(np.sin(2*np.pi*np.cumsum(1300*(1-k)**2+90)/sr)*.12+nz(500,6000)*.12*np.sin(np.pi*k)))[:,None]
m=np.tanh(m*.9); v=np.zeros(n)
for i,at in enumerate([.1,4.1,10.1,12.6,17.0,19.2,23.4,27.0]):
    y,r=sf.read(f'{vd}/sp{i}.wav'); y=resample_poly(y,sr,r); j=int(at*sr); y=y[:n-j]; v[j:j+len(y)]+=y
env=sosfilt(butter(1,6,fs=sr,output='sos'),np.abs(v)); env=np.maximum(env,np.roll(env,-int(.06*sr))); duck=1/(1+np.clip(env/.05,0,3)*.7)
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); v=np.tanh(v*1.6)*.72; q=int(.12*sr); x=m*duck[:,None]*.5+v[:,None]; x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.9/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
