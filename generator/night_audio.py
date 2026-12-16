# Non-repeating "real night" rain audio. Writes s16le stereo 48 kHz to stdout.
import numpy as np, sys
HOURS=float(sys.argv[1]) if len(sys.argv)>1 else 8
sr=48000; B=30; OV=2; n=(B+OV)*sr; total=int(HOURS*3600)
rng=np.random.default_rng(2026)
f=np.fft.rfftfreq(n,1/sr)
bedshape=(np.maximum(f,60)/60)**-0.5*(1/(1+(f/7000)**4))*(1+1.2*np.exp(-((np.log(np.maximum(f,1))-np.log(1500))**2)/0.6))
dshape=np.exp(-((np.log(np.maximum(f,1))-np.log(3000))**2)/0.35)
lowshape=np.where(f<150,(np.maximum(f,20)/20)**-0.8,0)*(f>18)
def noise(shape):
    y=np.fft.irfft(np.fft.rfft(rng.standard_normal(n))*shape,n); return y/np.sqrt((y**2).mean())
k=int(sr*0.04); tt=np.arange(k)/sr; env=(1-np.exp(-tt/0.0015))*np.exp(-tt/0.009)
def intensity(t):  # t seconds
    h=t/3600
    if h<0.5: return 1.0
    if h<1.5: return 1.0-0.4*(h-0.5)
    if h<HOURS-1.5: return 0.55+0.08*np.sin(2*np.pi*(h-1.5)/2.3)
    return max(0.3, 0.55-0.25*(h-(HOURS-1.5))/1.5)
thunders=sorted(rng.uniform(60,25*60,size=6))
fade=np.sin(np.linspace(0,np.pi/2,OV*sr))**2
prev=None
for b in range(int(np.ceil(total/B))):
    t0=b*B; I=intensity(t0+B/2)
    c=noise(bedshape); L=(0.7*c+0.3*noise(bedshape))*(0.12+0.12*I); R=(0.7*c+0.3*noise(bedshape))*(0.12+0.12*I)
    src=noise(dshape); dps=30+110*I
    for p in rng.integers(0,n-k,size=int((B+OV)*dps)):
        a=rng.uniform(0.15,0.6)*0.35; pan=rng.uniform(); s=src[p:p+k]*env*a; L[p:p+k]+=s*(1-pan); R[p:p+k]+=s*pan
    low=None
    for th in thunders:
        if t0-8 < th < t0+B+OV:
            if low is None: low=noise(lowshape)
            a=int((th-t0)*sr); idx=np.arange(n); u=(idx-a)/sr
            e=np.where(u>=0,(1-np.exp(-np.maximum(u,0)/0.35))*np.exp(-np.maximum(u,0)/2.5),0)*0.12
            L+=low*e; R+=low*e
    if t0==0:
        g=np.minimum(1,np.arange(n)/(10*sr)); L*=g; R*=g
    blk=np.stack([L,R],1)
    if prev is not None:
        blk[:OV*sr]=prev*(1-fade[:,None])+blk[:OV*sr]*fade[:,None]
    out=blk[:B*sr]; prev=blk[B*sr:]
    if t0+B>=total:
        out=out[:(total-t0)*sr]; tail=min(len(out),60*sr); out[-tail:]*=np.linspace(1,0,tail)[:,None]
    np.clip(out,-1,1,out=out); sys.stdout.buffer.write((out*32767*0.9).astype('<i2').tobytes())
    if b%120==0: print(f"{t0/3600:.2f}h",file=sys.stderr)
