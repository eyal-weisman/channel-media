"""Original space music for Shorts: space_music.py out.wav <a|b> [secs=30] [impact=1.7] [ring=19]
a = wide, floating pads, glassy bells and a slow melody; b = pulsing synth arpeggio with a soft beat. No noise layers."""
import sys,wave,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
out,mode=sys.argv[1:3]; arg=lambda i,d:float(sys.argv[i]) if len(sys.argv)>i else d
secs,TC,RG=arg(3,30),arg(4,1.7),arg(5,19); sr=44100; n=int(secs*sr); rng=np.random.default_rng(8); dry=np.zeros((n,2)); wet=np.zeros((n,2)); hz=lambda m:440*2**((m-69)/12)
def put(b,t,y,p=0,g=1.):
    i=int(max(0,t)*sr); y=y[:max(0,n-i)]; b[i:i+len(y),0]+=y*g*np.cos((p+1)*np.pi/4); b[i:i+len(y),1]+=y*g*np.sin((p+1)*np.pi/4)
sm=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def saw(f,d,fc,det=(-.0035,0,.004)): # soft band-limited saw, fc = brightness curve
    t=np.arange(int(d*sr))/sr; y=np.zeros(len(t)); fc=np.broadcast_to(fc,len(t))
    for k in range(1,25):
        if f*k>9000: break
        a=np.exp(-(f*k/fc)**2)/k
        if a.max()<.003: break
        for e in det: y+=a*np.sin(2*np.pi*f*k*(1+e)*t+rng.uniform(0,6))
    return y/len(det)
def pad(m,d,br=900,at=.35):
    q=np.arange(int(d*sr))/sr; return saw(hz(m),d,br*(.55+.45*np.sin(np.pi*np.clip(q/d,0,1))))*sm(0,d*at,q)*(1-sm(d*.65,d,q))
def bell(m,d=4.): q=np.arange(int(d*sr))/sr; f=hz(m); return (np.sin(2*np.pi*f*q+.9*np.exp(-q*4)*np.sin(2*np.pi*3.01*f*q))+.35*np.sin(2*np.pi*2*f*q)*np.exp(-q*2)+.16*np.sin(2*np.pi*4*f*q)*np.exp(-q*3.2))*np.exp(-q*1.5)*(1-np.exp(-q*350))
def lead(m,d,m0=None): # sine-like voice with vibrato and a small glide
    q=np.arange(int(d*sr))/sr; f=hz(m)*(1+.0045*np.sin(2*np.pi*5.1*q)*sm(.3,1,q)); 
    if m0: f=f*(hz(m0)/hz(m))**np.exp(-q*14)
    ph=2*np.pi*np.cumsum(f)/sr; return (np.sin(ph)+.28*np.sin(2*ph)+.10*np.sin(3*ph))*sm(0,.18,q)*(1-sm(d*.7,d,q))
def deep(g=1.,d=6.): q=np.arange(int(d*sr))/sr; return g*(np.sin(2*np.pi*(33*q+15*(1-np.exp(-q*4))))+.35*np.sin(2*np.pi*(66*q+22*(1-np.exp(-q*5)))))*np.exp(-q*.75)*(1-np.exp(-q*180))
# opening swell into the impact, deep soft hit, then the chords
q=np.arange(int(TC*sr))/sr; put(wet,0,sum(saw(hz(m),TC,300+2600*(q/TC)**2) for m in (50,57,62,69))*(.30+.70*(q/TC)**2),0,.17); put(dry,TC,deep(),0,.95); put(wet,TC,bell(74,5),-.3,.20); put(wet,TC,bell(81,5),.3,.16)
seq=[(TC,[38,50,57,62,65]),(0,[34,50,58,62,65]),(0,[36,52,55,60,67]),(0,[33,52,57,60,64]),(RG,[34,53,58,62,69]),(0,[41,53,57,60,69]),(0,[36,55,60,64,67])]; end=[38,50,57,62,66 if mode=='a' else 65]
st=[TC+(RG-TC)*i/4 for i in range(4)]+[RG+(secs-3.4-RG)*i/3 for i in range(3)]+[secs-3.4]; ch=[c for _,c in seq]+[end]; st.append(secs)
for i,c in enumerate(ch):
    a,d=st[i],st[i+1]-st[i]; late=i>=4; L=d+1.9 if i<len(ch)-1 else d
    for j,m in enumerate(c): put(wet if j else dry,a-.25,pad(m,L,(650 if mode=='a' else 520)+(450 if late else 0)+60*j,.22),(j-2)*.35,(.125 if j else .26)*(1.15 if late else 1))
if mode=='a':
    for i,c in enumerate(ch):
        a,d=st[i],st[i+1]-st[i]; k=0; step=.54
        while a+k*step<st[i+1]-.1: put(wet,a+k*step,bell(c[1+[0,2,3,1,3,2][k%6]]+12,2.6),.7*np.sin(k*1.7+i),(.075 if i<4 else .10)*(1 if k%3 else 1.4)); k+=1
    mel=[(st[1],74,2.1),(st[1]+2.1,77,2.1),(st[2],76,2.2),(st[2]+2.2,72,2.1),(st[3],76,2.0),(st[3]+2.0,81,2.4),(RG,77,1.3),(RG+1.3,81,1.3),(st[5],84,1.4),(st[5]+1.4,81,1.1),(st[6],79,1.3),(st[6]+1.3,76,1.2),(st[7],74,3.3)]; p=None
    for t0,m,d in mel: put(wet,t0,lead(m-(0 if t0>=RG else 12),d+.35,p),.08,.15 if t0>=RG else .12); p=m-(0 if t0>=RG else 12)
else:
    bt=60/104/4; k=0
    while TC+.9+k*bt<secs-2.6:
        t0=TC+.9+k*bt; i=max(j for j in range(len(ch)) if st[j]<=t0+.02); c=ch[i]; m=(c[1:]+[c[1]+12,c[3]+12])[[0,2,3,4,5,3,2,4][k%8]]+12; pr=np.clip((t0-TC)/14,0,1); dq=.34; e=np.arange(int(dq*sr))/sr
        put(wet,t0,saw(hz(m),dq,700+2300*pr*np.exp(-e*7)+250,(-.003,.003))*np.exp(-e*8)*(1-np.exp(-e*500)),.6*np.sin(k*.8),.15*(1.25 if k%4==0 else .85)); put(wet,t0+3*bt,saw(hz(m),dq,900,(0,))*np.exp(-e*9)*(1-np.exp(-e*500)),-.6*np.sin(k*.8),.05)
        if k%2==0: e2=np.arange(int(.26*sr))/sr; put(dry,t0,saw(hz(c[0]),.26,300+260*np.exp(-e2*12))*np.exp(-e2*7)*(1-np.exp(-e2*300)),0,.34)
        if k%8==0 and t0>TC+3.2: e3=np.arange(int(.35*sr))/sr; put(dry,t0,np.sin(2*np.pi*(48*e3+4.2*(1-np.exp(-e3*28))))*np.exp(-e3*9),0,.60)
        k+=1
    p=None
    for t0,m,d in [(RG,77,1.3),(RG+1.3,81,1.3),(st[5],84,1.4),(st[5]+1.4,81,1.1),(st[6],79,1.3),(st[6]+1.3,76,1.2),(st[7],74,3.3)]: put(wet,t0,lead(m,d+.35,p),.08,.13); p=m
put(dry,RG,deep(.5,5),0,1); put(dry,secs-3.4,deep(.45,3.4),0,1)
m=int(3.4*sr); ir=np.random.default_rng(2).standard_normal((m,2))*np.exp(-np.arange(m)/sr*1.7)[:,None]; ir=sosfilt(butter(1,[220,3800],'band',fs=sr,output='sos'),ir,axis=0); ir/=np.sqrt((ir**2).sum(0))
rv=np.stack([fftconvolve(wet[:,c],ir[:,c])[:n] for c in (0,1)],1); x=dry+wet*.70+rv*.62; x=x-(.38 if mode=='b' else .18)*sosfilt(butter(1,95,'low',fs=sr,output='sos'),x,axis=0)+1.5*sosfilt(butter(1,1700,'high',fs=sr,output='sos'),x,axis=0); x=sosfilt(butter(2,9500,'low',fs=sr,output='sos'),x,axis=0)
t=np.arange(n)/sr; x*=(1-.0*t)[:,None]; f=int(.02*sr); x[:f]*=np.linspace(0,1,f)[:,None]; x[-int(.5*sr):]*=np.linspace(1,0,int(.5*sr))[:,None]; x/=abs(x).max(); x=np.tanh(x*1.35); x*=.9/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
