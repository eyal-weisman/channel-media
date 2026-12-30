"""Three clearly different original space scores: space_music2.py out.wav <organ|beat|alien|dread> [secs=30] [impact=1.7] [ring=19] [semitone shift=0] [cue sheet.py]"""
import sys,wave,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
out,mode=sys.argv[1:3]; arg=lambda i,d:float(sys.argv[i]) if len(sys.argv)>i else d
secs,TC,RG=arg(3,30),arg(4,1.7),arg(5,19); sr=44100; n=int(secs*sr); rng=np.random.default_rng(4); dry=np.zeros((n,2)); wet=np.zeros((n,2)); SH=arg(6,0); hz=lambda m:440*2**((m+SH-69)/12); Q=lambda d:np.arange(int(d*sr))/sr
def put(b,t,y,p=0,g=1.):
    i=int(max(0,t)*sr); y=y[:max(0,n-i)]; b[i:i+len(y),0]+=y*g*np.cos((p+1)*np.pi/4); b[i:i+len(y),1]+=y*g*np.sin((p+1)*np.pi/4)
sm=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def bp(y,lo,hi,o=2): return sosfilt(butter(o,[lo,hi],'band',fs=sr,output='sos'),y)
def deep(g=1.,d=6.): q=Q(d); return g*(np.sin(2*np.pi*(34*q+16*(1-np.exp(-q*4))))+.5*np.sin(2*np.pi*(68*q+26*(1-np.exp(-q*5)))))*np.exp(-q*.8)*(1-np.exp(-q*180))
def saw(f,d,fc,det=(0,)):
    t=Q(d); y=np.zeros(len(t)); fc=np.broadcast_to(fc,len(t))
    for k in range(1,40):
        if f*k>12000: break
        a=np.exp(-(f*k/fc)**2)/k
        for e in det: y+=a*np.sin(2*np.pi*f*k*(1+e)*t+rng.uniform(0,6))
    return y/len(det)
if mode=='organ': # church-like organ and a wordless choir, slow and huge, C minor
    def organ(m,d,br):
        q=Q(d); f=hz(m); y=sum(a*b*np.sin(2*np.pi*f*h*q+i) for i,(h,a,b) in enumerate([(.5,.5,1),(1,1,1),(2,.75,1),(3,.40,br),(4,.45,br),(6,.22,br*br),(8,.26,br*br)])); return y*sm(0,.10,q)*(1-sm(d-.35,d,q))*(1+.05*np.sin(2*np.pi*6*q))
    def choir(m,d):
        q=Q(d); f=hz(m); y=np.zeros(len(q))
        for e in (-.006,-.002,.003,.007): v=f*(1+e)*(1+.004*np.sin(2*np.pi*(4.8+60*abs(e))*q+e*900)); ph=2*np.pi*np.cumsum(v)/sr; y+=sum(np.sin(k*ph)/k**.8 for k in range(1,14) if f*k<5000)
        return (bp(y,560,820)*1.0+bp(y,1000,1300)*.6+bp(y,2500,3000)*.22+y*.03)*sm(0,.7,q)*(1-sm(d-.8,d,q))
    ch=[(TC,[36,48,60,63,67]),(5.4,[32,44,60,63,68]),(9.0,[41,53,60,65,68]),(12.4,[43,55,59,62,67]),(15.8,[36,48,60,63,72]),(RG,[32,44,63,68,72]),(22.4,[39,51,63,67,75]),(26,[43,55,62,67,71]),(28,[36,48,60,67,72])]
    for i,(a,c) in enumerate(ch):
        b=ch[i+1][0] if i+1<len(ch) else secs; pr=i/8
        for j,m in enumerate(c): put(wet,a,organ(m,b-a+.12,.45+.55*pr),(j-2)*.3,(.11 if j>1 else .15)*(.62+.6*pr))
        if i>=2:
            for j,m in enumerate(c[2:]): put(wet,a,choir(m,b-a+.5),(j-1)*.6,.05*(.6+.7*pr))
    put(wet,.0,organ(60,TC,.5)*(Q(TC)/TC)**1.5,0,.16); put(wet,0,organ(67,TC,.5)*(Q(TC)/TC)**1.5,0,.14)
    for t0 in (TC,RG,28): put(dry,t0,deep(),0,.8 if t0==TC else .5)
    rt,wg=1.0,.95
elif mode=='beat': # driving electronic track, 124 bpm, E minor, no pads
    b4=60/124; T0=TC; k=0
    def kick(): q=Q(.32); return np.sin(2*np.pi*(50*q+7.5*(1-np.exp(-q*38))))*np.exp(-q*10)+.25*np.sin(2*np.pi*1800*q)*np.exp(-q*260)
    def clap(): q=Q(.2); return bp(rng.standard_normal(len(q)),900,3200)*np.exp(-q*24)
    def tick(): q=Q(.05); return bp(rng.standard_normal(len(q)),6000,11000)*np.exp(-q*95)
    roots=[40,40,36,43]; ar=[0,7,12,15,19,15,12,7]
    q=Q(TC); put(wet,0,saw(82.4,TC,250+5200*(q/TC)**2.2,(-.006,0,.006))*(.25+.75*(q/TC)),0,.42); put(dry,TC,deep(),0,.8)
    s16=b4/4
    while T0+k*s16<secs-.25:
        t0=T0+k*s16; bar=k//16; r=roots[(bar//1)%4]; brk=9<=bar<10; drop=t0>=RG-.3; e=Q(.22)
        if k%4==0 and not brk: put(dry,t0,kick(),0,.95)
        if k%8==4 and t0>TC+3.7 and not brk: put(wet,t0,clap(),0,.20)
        if k%4==2 and t0>TC+3.7: put(dry,t0,tick(),.3,.12)
        if k%4!=0 or brk: put(dry,t0,saw(hz(r),.20,260+900*np.exp(-Q(.20)*14))*np.exp(-Q(.20)*7)*(1-np.exp(-Q(.20)*400)),0,.55)
        op=900+3600*np.clip((t0-TC)/16,0,1); put(dry,t0,saw(hz(r+24+ar[k%8]+(12 if drop and k%16>=8 else 0)),.22,op*np.exp(-e*9)+300,(-.004,.004))*np.exp(-e*9)*(1-np.exp(-e*600)),.65*np.sin(k*.9),.24); put(wet,t0,saw(hz(r+24+ar[k%8]),.22,op*.7)*np.exp(-e*10),-.6*np.sin(k*.9),.06)
        if drop and k%4==0: g=Q(b4*.95); put(wet,t0,saw(hz([64,67,71,74,72,71,67,66][(k//4)%8]+12),b4*.95,3200*np.exp(-g*2)+700,(-.007,0,.007))*np.exp(-g*2.2)*(1-np.exp(-g*300)),0,.21)
        k+=1
    rt,wg=3.2,.28
elif mode=='dread': # scary and dramatic: heartbeat, huge low brass-like hits, dissonant strings, low choir, falling glides
    def brass(m,d,br=1.): # the big low hit: opens bright, closes dark, slightly falling pitch
        q=Q(d); y=sum(a*saw(hz(m+k),d,(220+2300*br*np.exp(-q*1.5)*(1-np.exp(-q*14))),(-.008,-.003,.004,.009)) for k,a in ((0,1),(12,.7),(7,.35),(13,.16))); return y*(1-np.exp(-q*30))*np.exp(-q*.62)*(1-sm(d-.8,d,q))*(1+.10*np.sin(2*np.pi*5.5*q))
    def strings(ms,d,a0,a1): # tremolo cluster that grows
        q=Q(d); y=sum(saw(hz(m)*(1+.003*np.sin(2*np.pi*(.3+.07*i)*q+i)),d,2600,(-.004,.004)) if False else saw(hz(m),d,2300+1200*(q/d),(-.005,.004)) for i,m in enumerate(ms))/len(ms)**.7; return y*(a0+(a1-a0)*(q/d)**1.6)*(.62+.38*np.sin(2*np.pi*9.5*q))*sm(0,.3,q)*(1-sm(d-.10,d,q))
    def choir(m,d):
        q=Q(d); f=hz(m); y=np.zeros(len(q))
        for e in (-.007,-.002,.003,.008): v=f*(1+e)*(1+.005*np.sin(2*np.pi*4.6*q+e*900)); ph=2*np.pi*np.cumsum(v)/sr; y+=sum(np.sin(k*ph)/k**.7 for k in range(1,22) if f*k<4500)
        return (bp(y,320,560)*1.0+bp(y,700,980)*.55+bp(y,2300,2800)*.12)*sm(0,.8,q)*(1-sm(d-.7,d,q))
    def fall(a,b,d): q=Q(d); f=hz(a)*(hz(b)/hz(a))**((q/d)**1.3); ph=2*np.pi*np.cumsum(f*(1+.008*np.sin(2*np.pi*6*q)))/sr; return (np.sin(ph)+.4*np.sin(2.01*ph)+.2*np.sin(3.02*ph))*sm(0,.25,q)*(1-sm(d*.6,d,q))
    beat_=lambda g: np.concatenate([(lambda q:np.sin(2*np.pi*(46*q+3.2*(1-np.exp(-q*30))))*np.exp(-q*13))(Q(.24)),.75*(lambda q:np.sin(2*np.pi*(41*q+2.6*(1-np.exp(-q*30))))*np.exp(-q*12))(Q(.34))])*g
    if len(sys.argv)<=7: put(wet,0,strings((74,75,80,81),TC,.5,1.6),0,.95); put(wet,0,fall(50,74,TC),0,.32)
    CUE=len(sys.argv)>7
    if CUE: exec(open(sys.argv[7]).read()) # own cue sheet: hits, STR, CHO, FAL, BEAT
    else: hits=[(TC,26,5.2,2.3),(6.6,25,4.4,.85),(10.9,28,4.6,.95),(15.2,27,4.0,.90),(RG,26,4.2,1.1),(22.6,22,4.0,1.0),(26.2,26,3.8,1.3)]
    for a,m,d,g in hits: put(wet,a,brass(m,d,g),0,.62*g); put(dry,a,deep(.8*min(g,1.8),min(5,secs-a)),0,.70)
    if CUE:
        for a,b,p0,p1,g in BEAT:
            t0=a
            while t0<b: put(dry,t0,beat_(1),0,g); t0+=p0+(p1-p0)*(t0-a)/(b-a)
    t0=TC+2.2
    while not CUE and t0<RG-1.0: put(dry,t0,beat_(1),0,.72); t0+=1.02-.42*(t0-TC)/(RG-TC)
    t0=RG+1.6
    while not CUE and t0<secs-.6: put(dry,t0,beat_(1),0,.60); t0+=1.25
    for a,b,ms,x,y in STR if CUE else [(3.2,6.6,(74,75),.10,.55),(6.8,10.9,(75,76,81),.14,.75),(11.1,15.2,(77,78,83),.18,.95),(15.4,RG,(80,81,86,87),.25,1.5),(22.8,26.2,(74,80,81),.12,.95)]: put(wet,a,strings(ms,b-a,x,y),.25*np.sin(a),.30)
    for a,b,ms in CHO if CUE else [(8.6,12.6,(38,45,50,53)),(12.4,16.0,(37,44,49,52)),(15.8,RG+.3,(40,46,52,55)),(RG,22.9,(38,45,50,53,57)),(22.5,26.5,(34,46,50,53,58)),(26.1,secs,(38,45,50,53,56))]:
        for j,m in enumerate(ms): put(wet,a,choir(m,b-a),(j-2)*.35,.115 if a<RG-.1 else .150)
    for a,x,y,d in FAL if CUE else [(4.6,86,70,2.2),(9.4,88,71,2.0),(13.6,91,72,2.0),(20.6,86,62,2.6),(27.4,81,50,2.4)]: put(wet,a,fall(x,y,d),.7*np.sin(a*2),.085)
    rt,wg=1.35,.60
else: # alien: singing glides, sonar pings with echoes, warbles over a deep drone; no chords, no beat
    q=Q(secs); dr=sum(a*np.sin(2*np.pi*f*q*(1+.002*np.sin(2*np.pi*.07*q+i))+i) for i,(f,a) in enumerate([(55,.5),(82.5,.3),(110.7,.26),(165,.10)]))*(.45+.55*sm(TC,TC+3,q)); put(wet,0,dr,0,.24)
    def glide(pts,d): # theremin-like voice through (time, note) points
        g=Q(d); m=np.interp(g,[p[0] for p in pts],[p[1] for p in pts]); w=int(.16*sr); m=np.convolve(np.pad(m,(w,w),'edge'),np.hanning(w)/np.hanning(w).sum(),'same')[w:-w]; f=hz(m)*(1+.011*np.sin(2*np.pi*5.6*g)*sm(.4,1.2,g)); ph=2*np.pi*np.cumsum(f)/sr; return (np.sin(ph)+.22*np.sin(2*ph)+.08*np.sin(3*ph))*sm(0,.35,g)*(1-sm(d-.6,d,g))
    put(wet,.1,glide([(0,57),(1.6,81)],1.75),0,.26)
    for a,p in [(4.0,[(0,69),(1.0,76),(2.2,75),(3.4,68)]),(8.2,[(0,64),(.8,75),(2.4,74),(3.6,69)]),(12.8,[(0,81),(1.4,80),(2.6,73),(3.8,69)]),(RG,[(0,69),(1.2,81),(2.6,80),(4.0,76)]),(23.8,[(0,76),(1.4,87),(3.0,86),(5.8,57)])]: put(wet,a,glide(p,p[-1][0]+.5),.25*np.sin(a),.25)
    for i,a in enumerate(np.arange(2.6,secs-1.2,1.55)):
        e=Q(1.4); m=[93,88,94,81,87,93,82,88][i%8]; y=np.sin(2*np.pi*hz(m)*e+.6*np.sin(2*np.pi*hz(m)*1.41*e)*np.exp(-e*7))*np.exp(-e*4.2)*(1-np.exp(-e*400))
        for r in range(4): put(wet,a+r*.31,y,(-1)**r*.75,.11*.58**r)
    for a in (6.4,11.4,17.0,22.2,27.0): e=Q(1.5); f=420+300*np.sin(2*np.pi*7*e)*np.exp(-e*1.2)+900*np.exp(-e*2.2); put(wet,a,np.sin(2*np.pi*np.cumsum(f)/sr)*sm(0,.1,e)*(1-sm(.5,1.5,e)),.6*np.sin(a*3),.085)
    put(dry,TC,deep(1.1,7),0,.95); put(dry,RG,deep(.6),0,.8); rt,wg=1.25,.85
m=int(4*sr); ir=np.random.default_rng(2).standard_normal((m,2))*np.exp(-np.arange(m)/sr*rt)[:,None]; ir=sosfilt(butter(1,[200,5200],'band',fs=sr,output='sos'),ir,axis=0); ir/=np.sqrt((ir**2).sum(0))
x=dry+wet*.75+np.stack([fftconvolve(wet[:,c],ir[:,c])[:n] for c in (0,1)],1)*wg
f=int(.015*sr); x[:f]*=np.linspace(0,1,f)[:,None]; g=int(.35*sr); x[-g:]*=np.linspace(1,0,g)[:,None]; x/=np.percentile(abs(x),99.8); x=np.tanh(x*1.15); x*=.9/abs(x).max()
with wave.open(out,'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x*32767).astype('<i2').tobytes())
