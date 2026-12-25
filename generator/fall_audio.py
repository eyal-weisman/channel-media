"""Sound + narration for "fall into a black hole": fall_audio.py out.wav voice_dir. Story time c = t - 4.3 (see fall_comp.py)."""
import sys, wave, numpy as np, soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly
out,vd=sys.argv[1:3]; rng=np.random.default_rng(6); sr=44100; TOT=30.7; n=int(TOT*sr); t=np.arange(n)/sr
c=np.where(t<3.8,13.2+t*.98,np.where(t<4.3,(4.3-t)/.5*12.4,t-4.3))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
E=lambda x,y:np.interp(c,x,y)
def ch(k):
    wave_=np.clip(.55+.45*np.sin(2*np.pi*t/4.3+k*.5),0,1)**1.6
    x=nz(250,4500)*E([0,4,9,9.8],[.17,.18,.12,0])*(.25+.75*wave_)                          # surf
    x+=nz(150,1300)*E([0,3,6,9,10.4,12],[.01,.06,.20,.30,.18,0])*(1+.3*np.sin(t*1.7+k))       # wind
    x+=nz(900,7000)*E([3.5,5,9,10],[0,.06,.07,0])                                      # lifted water and sand
    g=E([0,2,6,9,11.3,13,17.5,20,24.3,24.7,26.4],[.10,.16,.45,.75,.55,1.0,.9,.8,1.15,.35,.15])
    ph=2*np.pi*np.cumsum(31+9*g)/sr; x+=np.sin(ph)*.50*g+np.sin(1.5*ph+.6*np.sin(t*.7+k))*.22*g+nz(26,130)*.30*g
    x+=nz(80,900)*E([20,22,24.3,24.6],[0,.16,.32,0])                                    # rush over the disk
    sp=E([10.5,12,19,22],[0,.7,1,0]); x+=sp*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6))*(.6+.4*np.sin(t*w)) for f,a,w in [(110,.10,.5),(164.8,.06,.8),(233.1,.035,1.1)])
    cr=np.interp(t,np.arange(700)*.05,rng.random(700)**5); x+=nz(60,1600)*cr*E([11.6,12.8,17,18.6],[0,.75,.6,0])   # breaking rock
    return x
m=np.stack([ch(0),ch(1)],1)
def hit(at,a,f=42,d=1.8): q=np.clip(t-at,0,None); return ((t>=at)*(np.sin(2*np.pi*(f*.55*q+f*.6*(1-np.exp(-q*7))/7))*np.exp(-q*d)*a+nz(40,1200)*np.exp(-q*7)*a*.25))[:,None]
m=m+hit(0,1.4)+hit(4.4,.5)+hit(9.6,.6)+hit(16.4,.7)+hit(17.2,1.1)+hit(28.85,1.3,38,1.3)
for i in range(4): m=m+hit(29.2+i*.42,.5-.06*i,58,6)                                       # heartbeat
k=np.clip((t-3.8)/.5,0,1); on=(t>=3.8)&(t<4.3); m+=(on*(np.sin(2*np.pi*np.cumsum(1300*(1-k)**2+90)/sr)*.12+nz(500,6000)*.12*np.sin(np.pi*k)))[:,None]
m=np.tanh(m*.9); v=np.zeros(n)
for i,at in enumerate([.08,4.7,8.6,16.8,19.9,24.0,27.3]):
    y,r=sf.read(f'{vd}/fa{i}.wav'); y=resample_poly(y,sr,r); j=int(at*sr); y=y[:n-j]; v[j:j+len(y)]+=y
env=sosfilt(butter(1,6,fs=sr,output='sos'),np.abs(v)); env=np.maximum(env,np.roll(env,-int(.06*sr))); duck=1/(1+np.clip(env/.05,0,3)*.7)
v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),v); v=np.tanh(v*1.6)*.72; q=int(.12*sr); x=m*duck[:,None]*.5+v[:,None]; x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.9/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
