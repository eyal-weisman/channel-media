"""Original sound design for the neutron star Short: nstar_audio.py out.wav [secs=33] [seed=1]
The spiral-in is the real chirp (gravitational-wave frequency = 2 x orbits, tau = 100*(1-t/11.5)^2.2 s) made audible."""
import sys, wave, numpy as np
from scipy.signal import butter, sosfilt
out=sys.argv[1]; secs=float(sys.argv[2]) if len(sys.argv)>2 else 33; rng=np.random.default_rng(int(sys.argv[3]) if len(sys.argv)>3 else 1)
sr=44100; n=int(secs*sr); t=np.arange(n)/sr; TM=11.5; TB=26.0
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
u=np.clip(t/TM,0,1); tau=np.maximum(100*(1-u)**2.2,.0015); fgw=np.minimum(24*(100/tau)**.375,1500); ph=2*np.pi*np.cumsum(fgw)/sr
pre=(t<TM-.10)*1.; q=np.clip(t-TM,0,None); post=(t>=TM)*1.; w=np.clip(t-TB,0,None); hit=(t>=TB)*1.
rot=2*np.pi*(.7*t+4.8*TM*u**4/4)
def ch(pan):
    throb=.62+.38*np.cos(2*rot+pan)
    chirp=(.30*np.sin(ph)+.20*np.sin(2*ph+pan)+.12*np.sin(3*ph)+.07*np.sin(4*ph))*(.45+.75*u**2)*throb*pre
    drone=sum(a*np.sin(2*np.pi*f*t+rng.uniform(0,6)) for f,a in [(41,.22),(61.5,.14),(82.2,.08)])*(.6+.5*u)*pre
    rise=nz(400,5000)*.20*ss(7,TM,t)**2.5*pre*throb
    boom=post*(1.25*np.sin(2*np.pi*(31*q+22*(1-np.exp(-q*3))))*np.exp(-q*.75)+nz(30,240)*np.exp(-q*.8)*.65+nz(600,8000)*np.exp(-q*5)*.55)
    jet=post*nz(900,3200)*.085*ss(0,.5,q)*np.exp(-q*.13)*(1-ss(TB-.2,TB,t))
    g=ss(TM+1,TB,t); gap=1-hit*np.exp(-w*2)*.2
    roar=post*nz(38,340)*(.10+.30*g)*(1-.35*ss(2,6,w))*gap; hiss=post*nz(1200,7000)*.07*ss(TM+2,TM+7,t)*(1-ss(TB,TB+2,t))
    crk=np.interp(t,np.arange(0,secs,.018),rng.random(int(np.ceil(secs/.018)))**22)*nz(500,5000)*.5*ss(TM+5,TB,t)
    r2=nz(250,2500)*.20*ss(TB-3.2,TB,t)**2*(1-hit)
    b2=hit*(1.5*np.sin(2*np.pi*(27*w+30*(1-np.exp(-w*2.5))))*np.exp(-w*.5)+nz(25,200)*np.exp(-w*.42)*.85+nz(400,6000)*np.exp(-w*3)*.6)
    rocks=hit*nz(120,1500)*np.interp(t,np.arange(0,secs,.05),rng.random(int(np.ceil(secs/.05)))**8)*.8*ss(.3,1.5,w)
    return chirp+drone+rise+boom+jet+roar+hiss+crk+r2+b2+rocks
x=np.stack([ch(0),ch(.7)],1); x=np.tanh(x*.7); f=int(.02*sr); x[:f]*=np.linspace(0,1,f)[:,None]; x[-3*f:]*=np.linspace(1,0,3*f)[:,None]; x*=.8/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
