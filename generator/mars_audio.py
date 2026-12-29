"""Original sound design for the Mars impact Short: mars_audio.py out.wav [secs=30]"""
import sys,wave,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
out=sys.argv[1]; secs=float(sys.argv[2]) if len(sys.argv)>2 else 30; rng=np.random.default_rng(3); sr=44100; n=int(secs*sr); t=np.arange(n)/sr; TC=1.7
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def nz(lo,hi): y=sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)); return y/y.std()
q=np.clip(t-TC,0,None); on=(t>=TC)*1.
def ch(p):
    rush=(1-on)*(.35+.65*(t/TC)**2)*(nz(120,2600)*.30+.5*np.sin(2*np.pi*np.cumsum(38+90*(t/TC)**3)/sr))
    boom=on*(1.7*np.sin(2*np.pi*(24*q+30*(1-np.exp(-q*2.6)))+p*.2)*np.exp(-q*.42)+nz(24,210)*np.exp(-q*.38)*.95+nz(400,7000)*np.exp(-q*2.2)*.75)
    roar=on*nz(35,420)*(.95*np.exp(-q*.075)*(1-ss(13,22,t)*.70))*(.75+.25*np.sin(2*np.pi*.45*t+p))
    wave_=nz(180,2400)*.62*ss(2.5,6,t)*(1-ss(9,12.5,t))*(.6+.4*np.sin(2*np.pi*.8*t+2*p))
    cr=np.interp(t,np.arange(0,secs+.1,.014),rng.random(int(np.ceil((secs+.1)/.014)))**15)*nz(300,6500)*.95*ss(TC,TC+1.2,t)*(1-.75*ss(12,22,t))
    fire=nz(700,4500)*.10*ss(8,13,t)*(1-.5*ss(20,28,t))
    f=np.array([36.7,55,73.4,110,130.8,164.8]); g=[.34,.24,.20,.13,.10,.08]; pad=sum(a*np.sin(2*np.pi*x*(1+.0015*np.sin(2*np.pi*.1*t+i))*t+i*1.7+p) for i,(x,a) in enumerate(zip(f,g)))*ss(11,19,t)*.42
    end=.26*np.sin(2*np.pi*27.5*t+p)*ss(20,26,t)
    return rush+boom+roar+wave_+cr+fire+pad+end
x=np.stack([ch(0),ch(.8)],1); ir=np.random.default_rng(1).standard_normal((int(2.4*sr),2))*np.exp(-np.arange(int(2.4*sr))/sr*2.4)[:,None]; ir/=np.sqrt((ir**2).sum(0)); x+=np.stack([fftconvolve(x[:,c],ir[:,c])[:n]*.16 for c in (0,1)],1)
x=np.tanh(x*.62); f=int(.012*sr); x[:f]*=np.linspace(0,1,f)[:,None]; x[-4*f:]*=np.linspace(1,0,4*f)[:,None]; x*=.85/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
