import numpy as np, wave, sys
src, dst, t0 = sys.argv[1], sys.argv[2], float(sys.argv[3])
with wave.open(src) as f: sr=f.getframerate(); x=np.frombuffer(f.readframes(f.getnframes()),'<i2').reshape(-1,2).astype(float)/32767
n=len(x); rng=np.random.default_rng(3)
fq=np.fft.rfftfreq(n,1/sr); S=np.fft.rfft(rng.standard_normal(n))*np.where(fq<220,(np.maximum(fq,15)/15)**-0.9,0)
low=np.fft.irfft(S,n); low/=np.abs(low).max()
crack=np.fft.irfft(np.fft.rfft(rng.standard_normal(n))*np.where((fq>300)&(fq<3000),1,0),n); crack/=np.abs(crack).max()
t=np.arange(n)/sr-t0; e=np.where(t>=0,(1-np.exp(-np.maximum(t,0)/0.05))*np.exp(-np.maximum(t,0)/1.8),0)
ec=np.where(t>=0,np.exp(-np.maximum(t,0)/0.12),0)
th=low*e*1.3+crack*ec*0.5
y=x+th[:,None]; y/=np.abs(y).max()/0.9
with wave.open(dst,'wb') as f: f.setnchannels(2); f.setsampwidth(2); f.setframerate(sr); f.writeframes((y*32767).astype('<i2').tobytes())
