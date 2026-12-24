"""Sound + narration for the asteroid Short: asteroid_audio.py out.wav voice_dir"""
import sys, wave, numpy as np, soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly
out, vd = sys.argv[1], sys.argv[2]; rng=np.random.default_rng(8); sr=44100; TOT=42.6; n=int(TOT*sr); t=np.arange(n)/sr
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
E=lambda x,y:np.interp(t,x,y)
g=E([0,3.1,3.7,4,9,12.8,16,16.2,19,24,28,34,36.5,42.6],[1,.8,.1,.12,.22,.42,.9,1,.85,.55,.38,.25,0,0])
def ch():
    ph=2*np.pi*np.cumsum(33+9*g)/sr
    x=np.sin(ph)*.42*g+np.sin(1.5*ph+.5*np.sin(t*.8))*.2*g+nz(28,150)*.28*g+nz(150,900)*.07*g**1.5
    x+=nz(300,2600)*E([0,12.9,13.3,16,16.25,16.6],[0,0,.10,.42,.05,0])                     # entry roar
    cr=np.interp(t,np.arange(900)*.05,rng.random(900)**6)
    x+=nz(500,6000)*cr*E([0,.6,2.9,3.2,16.4,17.6,24,28,33],[0,.4,.3,0,0,.45,.3,.10,0])     # debris crackle
    x+=nz(120,700)*(1+.5*np.sin(t*.9+rng.uniform(0,6)))*E([0,25,28.5,34,36.5],[0,0,.13,.13,0]) # dusty wind
    c=E([0,35,37.5],[0,0,1])
    return x+c*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6)) for f,a in [(110,.09),(164.8,.075),(220,.055),(277.2,.04),(329.6,.028)])
m=np.stack([ch(),ch()],1)
def hit(at,a,f=44,d=1.7):
    q=np.clip(t-at,0,None); on=t>=at; return (on*(np.sin(2*np.pi*(f*.55*q+f*.6*(1-np.exp(-q*7))/7))*np.exp(-q*d)*a+nz(40,1400)*np.exp(-q*5)*a*.35))[:,None]
m=m+hit(0,1.4,40,1.3)+hit(16.1,1.5,40,1.2)+hit(17.0,.6)+hit(3.72,.35)
k=np.clip((t-3.2)/.5,0,1); on=((t>=3.2)&(t<3.7)); m+=(on*(np.sin(2*np.pi*np.cumsum(1300*(1-k)**2+90)/sr)*.12+nz(500,6000)*.12*np.sin(np.pi*k)))[:,None]
m=np.tanh(m*.85); v=np.zeros(n)
for i,at in enumerate([.10,3.9,11.75,16.8,21.35,26.7,31.95,35.4]):
    y,r=sf.read(f'{vd}/as{i}.wav'); y=resample_poly(y,sr,r); j=int(at*sr); y=y[:n-j]; v[j:j+len(y)]+=y
env=sosfilt(butter(1,6,fs=sr,output='sos'),np.abs(v)); env=np.maximum(env,np.roll(env,-int(.06*sr))); duck=1/(1+np.clip(env/.05,0,3)*.75)
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); v=np.tanh(v*1.6)*.72
q=int(.4*sr); x=m*duck[:,None]*.5+v[:,None]; x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.9/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
