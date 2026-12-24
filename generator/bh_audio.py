"""Sound + narration for the black hole Short: bh_audio.py out.wav voice_dir. Video time; story starts at 3.7 s."""
import sys, wave, numpy as np, soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly
out, vd = sys.argv[1], sys.argv[2]; rng=np.random.default_rng(5); sr=44100; TOT=41.3; OF=3.7; n=int(TOT*sr); t=np.arange(n)/sr
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
# story-time axis with the same remap as the picture
T=np.where(t<3.2,22.3+t,np.where(t<OF,25.5*np.clip(1-(t-3.2)/.5,0,1)**1.6,t-OF)); g=np.interp(T,[0,6,14,20,24,27,30.7,31.2,37.6],[.10,.18,.40,.75,1,.9,.45,0,0]); calm=ss(31.4,33.5,t-OF)
def ch():
    ph=2*np.pi*np.cumsum(34+10*g)/sr
    x=np.sin(ph)*.42*g+np.sin(1.5*ph+.5*np.sin(t*.9))*.22*g+nz(28,150)*.30*g+nz(150,900)*.085*g**1.5+nz(1500,7000)*.020*g**2
    grind=nz(60,420)*(np.interp(t,np.arange(720)*.06,rng.random(720)**5))*np.interp(T,[12,18,22,27,29],[0,.35,.9,.7,0])*.55
    return x+grind+calm*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6)) for f,a in [(110,.09),(164.8,.075),(220,.055),(277.2,.04),(329.6,.028)])
m=np.stack([ch(),ch()],1)
def hit(at,a,f=46):
    q=np.clip(t-at,0,None); on=t>=at; return (on*(np.sin(2*np.pi*(f*.6*q+f*.5*(1-np.exp(-q*7))/7))*np.exp(-q*2.4)*a+nz(40,1200)*np.exp(-q*8)*a*.25))[:,None]
m=m+hit(0,1.1)+hit(OF+20.2,1.0)+hit(OF+16.4,.5)
k=np.clip((t-3.2)/.5,0,1); on=((t>=3.2)&(t<OF)); m+=(on*(np.sin(2*np.pi*np.cumsum(1300*(1-k)**2+90)/sr)*.12+nz(500,6000)*.12*np.sin(np.pi*k)))[:,None]
m=np.tanh(m*.85)
v=np.zeros(n)
for i,at in enumerate([.10,OF+.15,OF+7.3,OF+12.1,OF+16.4,OF+22.2,OF+25.8,OF+31.7]):
    y,r=sf.read(f'{vd}/bh{i}.wav'); y=resample_poly(y,sr,r); j=int(at*sr); y=y[:n-j]; v[j:j+len(y)]+=y
env=sosfilt(butter(1,6,fs=sr,output='sos'),np.abs(v)); env=np.maximum(env,np.roll(env,-int(.06*sr))); duck=1/(1+np.clip(env/.05,0,3)*.75)
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); v=np.tanh(v*1.6)*.72
q=int(.4*sr); x=m*duck[:,None]*.52+v[:,None]; x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.9/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
