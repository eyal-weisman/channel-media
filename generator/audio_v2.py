import numpy as np, wave, sys
# usage: audio_v2.py out.wav seconds thunder_times(comma, may be empty) drops_per_sec seed
out=sys.argv[1]; T=int(sys.argv[2]); TH=[float(t) for t in sys.argv[3].split(',') if t]; DPS=float(sys.argv[4]); seed=int(sys.argv[5])
sr=44100; X=3; N=(T+X)*sr; rng=np.random.default_rng(seed)
f=np.fft.rfftfreq(N,1/sr)
def shaped(shape):
    y=np.fft.irfft(np.fft.rfft(rng.standard_normal(N))*shape,N); return y/np.sqrt((y**2).mean())
# soft rain bed: pink-ish, gentle hump ~1.5 kHz, smooth roll-off above 7 kHz
bedshape=(np.maximum(f,60)/60)**-0.5*(1/(1+(f/7000)**4))*(1+1.2*np.exp(-((np.log(np.maximum(f,1))-np.log(1500))**2)/0.6))
common=shaped(bedshape); l=shaped(bedshape); r=shaped(bedshape)
bedL=0.7*common+0.3*l; bedR=0.7*common+0.3*r
# droplets: soft attack, short decay, band-limited -> no crackle
dshape=np.exp(-((np.log(np.maximum(f,1))-np.log(3000))**2)/0.35)
k=int(sr*0.04); t=np.arange(k)/sr; env=(1-np.exp(-t/0.0015))*np.exp(-t/0.009)
dropsL=np.zeros(N); dropsR=np.zeros(N); src=shaped(dshape)
for p in rng.integers(0,N-k,size=int((T+X)*DPS)):
    a=rng.uniform(0.15,0.6); pan=rng.uniform(0,1)
    seg=src[p:p+k]*env*a; dropsL[p:p+k]+=seg*(1-pan); dropsR[p:p+k]+=seg*pan
# thunder: deep, slow swell
low=shaped(np.where(f<150,(np.maximum(f,20)/20)**-0.8,0)*(f>18))
th=np.zeros(N)
for t0 in TH:
    a=int(t0*sr); n=min(int(8*sr),N-a); tt=np.arange(n)/sr
    th[a:a+n]+=low[a:a+n]*(1-np.exp(-tt/0.35))*np.exp(-tt/2.5)*0.9
L=bedL*0.22+dropsL*0.35+th; R=bedR*0.22+dropsR*0.35+th
Lp=T*sr; xf=X*sr; w=np.sin(np.linspace(0,np.pi/2,xf))**2
def loop(y):
    o=y[:Lp].copy(); o[:xf]=o[:xf]*w+y[Lp:Lp+xf]*(1-w); return o
L,R=loop(L),loop(R); m=max(np.abs(L).max(),np.abs(R).max()); L,R=L/m*0.8,R/m*0.8
with wave.open(out,'wb') as fo:
    fo.setnchannels(2); fo.setsampwidth(2); fo.setframerate(sr); fo.writeframes((np.stack([L,R],1)*32767).astype('<i2').tobytes())
d=np.abs(np.diff(L)); print('max jump',round(d.max(),3),'seam',round(abs(L[-1]-L[0]),4))
