import numpy as np, wave, sys
out=sys.argv[1]; T=int(sys.argv[2]); sr=44100; X=2; N=(T+X)*sr; rng=np.random.default_rng(int(sys.argv[3]) if len(sys.argv)>3 else 4)
f=np.fft.rfftfreq(N,1/sr)
def sh(s): y=np.fft.irfft(np.fft.rfft(rng.standard_normal(N))*s,N); return y/np.sqrt((y**2).mean())
roar=sh(np.where(f<400,(np.maximum(f,30)/30)**-0.7,0)*(f>25))*0.05
cr=sh(np.exp(-((np.log(np.maximum(f,1))-np.log(2500))**2)/0.8)); L=roar.copy(); R=roar.copy()
for p in rng.integers(0,N-4000,size=(T+X)*9):
    k=int(sr*rng.uniform(0.002,0.03)); t=np.arange(k)/sr; e=np.exp(-t/(k/sr/4))*rng.uniform(0.05,0.5)**2*1.6
    pan=rng.uniform(0.2,0.6); s=cr[p:p+k]*e; L[p:p+k]+=s*(1-pan); R[p:p+k]+=s*pan
Lp=T*sr; xf=X*sr; w=np.sin(np.linspace(0,np.pi/2,xf))**2
def lp(y): o=y[:Lp].copy(); o[:xf]=o[:xf]*w+y[Lp:Lp+xf]*(1-w); return o
L,R=lp(L),lp(R); m=max(abs(L).max(),abs(R).max()); 
with wave.open(out,'wb') as fo: fo.setnchannels(2); fo.setsampwidth(2); fo.setframerate(sr); fo.writeframes((np.stack([L,R],1)/m*0.6*32767).astype('<i2').tobytes())
