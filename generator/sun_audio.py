"""Original sound design for the "Earth falls into the Sun" Short: sun_audio.py out.wav [secs=36] [seed=1]"""
import sys, wave, numpy as np
from scipy.signal import butter, sosfilt
out=sys.argv[1]; secs=float(sys.argv[2]) if len(sys.argv)>2 else 38; total=secs; secs=36.0; rng=np.random.default_rng(int(sys.argv[3]) if len(sys.argv)>3 else 1)
sr=44100; n=int(secs*sr); t=np.arange(n)/sr; TI=26.5; TC=31.6
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
pre=(t<TI); g=ss(0,TI,t)**1.6*pre; q=np.clip(t-TI,0,None); post=(t>=TI)*(1-ss(TC-.5,TC,t))
def ch():
    drone=sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6)+.6*np.sin(t*w)) for f,a,w in [(43.6,.30,.31),(65.4,.22,.23),(87.3,.13,.4),(130.8,.07,.5)])*(.45+.9*g)*pre
    roar=nz(40,380)*.32*g; hiss=nz(900,5000)*.07*ss(12,24,t)*pre
    crack=nz(700,6000)*(np.interp(t,np.arange(0,secs,.02),rng.random(int(np.ceil(secs/.02)))**22))*.55*ss(17,25,t)*pre
    rise=nz(300,2200)*.16*ss(22,TI,t)**2*pre
    boom=post*(np.sin(2*np.pi*(38*q+16*(1-np.exp(-q*3))/3))*np.exp(-q*.9)*1.1+nz(30,260)*np.exp(-q*1.1)*.6+nz(400,5000)*np.exp(-q*7)*.5)
    calm=ss(TI+1.5,TC+1,t)*sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6)) for f,a in [(130.8,.10),(196,.08),(261.6,.06),(329.6,.045),(392,.03)])
    return drone+roar+hiss+crack+rise+boom+calm
main=np.stack([ch(),ch()],1); main=np.tanh(main*.8)
a,b=int(25.6*sr),int(27.8*sr); cold=main[a:b].copy(); f=int(.02*sr); cold[:f]*=np.linspace(0,1,f)[:,None]
m=int(.7*sr); k=np.arange(m)/m; rw=(cold[::-1][:m] if len(cold)>=m else cold[::-1])*.35*(1-k)[:,None]  # rewind whoosh
sw=np.sin(2*np.pi*np.cumsum(1400*(1-k)**2+90)/sr)*.10+nz(500,6000)[:m]*.20*np.sin(np.pi*k)**.7; rw=rw+sw[:,None]
x=np.concatenate([cold,rw,main])[:int(total*sr)]
q=int(.5*sr); x[-q:]*=np.linspace(1,0,q)[:,None]; x*=.85/abs(x).max()
with wave.open(out,'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes())
