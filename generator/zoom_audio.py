"""Sound + narration for the zoom Short: zoom_audio.py out.wav voice_dir lv.txt (log10 of the view width per frame)."""
import sys, wave, numpy as np, soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly
out,vd,lvf=sys.argv[1:4]; rng=np.random.default_rng(4); sr=44100; TOT=46.2; n=int(TOT*sr); t=np.arange(n)/sr; ft=np.arange(int(TOT*30))/30; lv=np.loadtxt(lvf)[:len(ft)]
sp=np.abs(np.gradient(lv,1/30)); sp=np.convolve(sp,np.ones(5)/5,'same'); L=np.interp(t,ft,lv); G=np.interp(t,ft,np.clip(sp/3,0,1.6))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
# endless rising tone (one octave per 9 decades), louder when the zoom is fast
def ch(ps):
    x=np.zeros(n); u=(26.4-L)/9
    for k in range(9):
        p=(u+k)%9; f=27.5*2**p; a=np.exp(-((p-3.2)/1.7)**2); x+=np.sin(2*np.pi*np.cumsum(f)/sr+ps*k)*a
    x*=.10*(.35+.65*np.clip(G,0,1)); x+=nz(200,1800)*.055*G**1.3+nz(1800,8000)*.022*G**1.5+nz(28,120)*(.10+.12*G)
    big=np.interp(L,[-20,0,10,26],[.0,.35,.8,1]); x+=(np.sin(2*np.pi*41.2*t)*.18+np.sin(2*np.pi*61.7*t+np.sin(t*.7))*.10)*big
    sm=np.interp(L,[-14,-8,-2],[1,.6,0]); x+=sm*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6))*(.6+.4*np.sin(t*w)) for f,a,w in [(329.6,.045,.9),(493.9,.035,1.3),(659.3,.025,.7),(987.8,.012,1.7)])
    sea=np.exp(-((L-2.6)/1.3)**2); return x+nz(300,5000)*sea*.13
m=np.stack([ch(1.0),ch(1.6)],1)
def hit(at,a,f): q=np.clip(t-at,0,None); on=t>=at; return (on*(np.sin(2*np.pi*(f*.6*q+f*.5*(1-np.exp(-q*7))/7))*np.exp(-q*2.2)*a+nz(60,1500)*np.exp(-q*9)*a*.18))[:,None]
for at,a,f in [(0,1.2,44),(3.6,.9,40),(11.2,.7,46),(15.0,.9,44),(18.8,.6,55),(21.4,.6,62),(26.7,.45,82),(30.2,.45,98),(34.1,.45,110),(38.9,.5,98),(41.6,.7,70)]: m=m+hit(at,a,f)
m=np.tanh(m*.95); v=np.zeros(n)
for i,at in enumerate([.10,4.0,10.9,14.7,18.3,20.6,25.5,28.9,33.6,38.3,41.0]):
    y,r=sf.read(f'{vd}/zo{i}.wav'); y=resample_poly(y,sr,r); j=int(at*sr); y=y[:n-j]; v[j:j+len(y)]+=y
env=sosfilt(butter(1,6,fs=sr,output='sos'),np.abs(v)); env=np.maximum(env,np.roll(env,-int(.06*sr))); duck=1/(1+np.clip(env/.05,0,3)*.65)
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); v=np.tanh(v*1.6)*.72; q=int(.5*sr); x=m*duck[:,None]*.5+v[:,None]; x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.9/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
