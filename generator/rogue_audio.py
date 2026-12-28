"""Original sound design for the rogue planet Short: rogue_audio.py out.wav [secs=33] [seed=1]
Approach: deep drone rising in pitch and loudness; closest pass (13 s): sub-bass swell and a long groan of the crust;
cracks (15-21 s): crackle and rumbles; sling (20.5 s): whoosh; after it: thin cold wind and a fading low tone."""
import sys, wave, numpy as np
from scipy.signal import butter, sosfilt
out=sys.argv[1]; secs=float(sys.argv[2]) if len(sys.argv)>2 else 33; rng=np.random.default_rng(int(sys.argv[3]) if len(sys.argv)>3 else 1)
sr=44100; n=int(secs*sr); t=np.arange(n)/sr; TC=13.0; TF=20.5
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
nz=lambda lo,hi:(lambda y:y/y.std())(sosfilt(butter(2,[lo,hi],'band',fs=sr,output='sos'),rng.standard_normal(n)))
near=np.exp(-(t-TC)**2/9); app=ss(0,TC,t)
def ch(pan):
    f0=34+16*app**2-10*ss(TC,TF,t)
    ph=2*np.pi*np.cumsum(f0)/sr
    drone=(.30*np.sin(ph+pan)+.16*np.sin(2.01*ph)+.08*np.sin(3.02*ph+pan))*(.50+.50*app**1.5)*(1-.7*ss(TF,TF+3,t))
    beat=(.5+.5*np.sin(2*np.pi*(.6+2.2*app**3)*t))**3*nz(30,160)*.35*ss(4,TC,t)*(1-ss(TC+1,TC+4,t))
    swell=nz(18,90)*(1.4*near*ss(8,TC,t)+.5*ss(TC,TC+2,t)*(1-ss(TC+2,TF,t)))
    groan=np.sin(2*np.pi*np.cumsum(48+9*np.sin(2*np.pi*.23*t)+6*nz(1,6)*.3)/sr+pan)*.6*ss(TC-1,TC+1.5,t)*(1-ss(TC+4,TF,t))
    surge=nz(150,1400)*.40*ss(TC,TC+3,t)*(1-ss(TF-1,TF+1,t))*(.6+.4*np.sin(2*np.pi*.35*t+pan))
    pops=np.interp(t,np.arange(0,secs,.016),rng.random(int(np.ceil(secs/.016)))**18)
    crk=pops*nz(400,6000)*1.6*ss(TC+2,TF-1,t)*(1-ss(TF+2,TF+6,t))
    rum=nz(25,220)*.95*ss(TC+2.5,TF,t)*(1-.6*ss(TF+1,TF+6,t))
    w=np.clip(t-TF,0,None); hit=(t>=TF-.6)*1.
    whoosh=nz(200,4000)*.6*np.exp(-np.abs(t-TF)*2.2)*ss(TF-1.2,TF,t)+hit*.9*np.sin(2*np.pi*(26*w+20*(1-np.exp(-w*2))))*np.exp(-w*.7)*(t>=TF)
    wind=nz(500,3500)*.10*ss(TF+1,TF+5,t)*(.6+.4*np.sin(2*np.pi*.12*t+pan))
    ice=np.interp(t,np.arange(0,secs,.05),rng.random(int(np.ceil(secs/.05)))**30)*nz(2000,9000)*.5*ss(TF+3,TF+8,t)
    low=np.sin(2*np.pi*27.5*t+pan)*.35*ss(TF+2,TF+6,t)*(1-ss(secs-3,secs,t)*.7)
    sting=(.9*np.sin(2*np.pi*(29*t+14*(1-np.exp(-t*3)))+pan*.3)+.45*nz(40,320))*np.exp(-t*1.1)
    return sting+drone+beat+swell+groan+surge+crk+rum+whoosh+wind+ice+low
x=np.stack([ch(0),ch(.8)],1); x=np.tanh(x*.8); f=int(.02*sr); x[:f]*=np.linspace(0,1,f)[:,None]; x[-3*f:]*=np.linspace(1,0,3*f)[:,None]; x*=.8/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
