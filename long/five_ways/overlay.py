"""overlay.py <timing.json> <out.ass>: chapter titles, key facts and live counters."""
import sys,math
from timeline import build
L,secs,shots,ie,end=build(sys.argv[1]); S={a:(b,c) for a,b,c in shots}
f=lambda t:f'{int(t//3600)}:{int(t//60)%60:02d}:{t%60:05.2f}'
H='''[Script Info]
PlayResX: 1920
PlayResY: 1080
WrapStyle: 2
ScaledBorderAndShadow: yes
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Big,Inter ExtraBold,76,&H00FFFFFF,&H00FFFFFF,&H28000000,&H00000000,0,0,0,0,100,100,0,0,1,3,0,1,110,60,150,1
Style: Sub,Inter Medium,36,&H00D8D8D8,&H00FFFFFF,&H28000000,&H00000000,0,0,0,0,100,100,0,0,1,2.5,0,1,114,60,98,1
Style: Num,Inter ExtraBold,150,&H007AD2FF,&H00FFFFFF,&H60000000,&H00000000,0,0,0,0,100,100,0,0,1,3,0,4,120,60,0,1
Style: Ch,Inter ExtraBold,92,&H00FFFFFF,&H00FFFFFF,&H60000000,&H00000000,0,0,0,0,100,100,0,0,1,3,0,4,250,60,0,1
Style: Ttl,Inter Black,120,&H00FFFFFF,&H00FFFFFF,&H60000000,&H00000000,0,0,0,0,100,100,0,0,1,3,0,5,60,60,0,1
Style: Note,Inter Medium,24,&H50FFFFFF,&H00FFFFFF,&H40000000,&H00000000,0,0,0,0,100,100,0,0,1,1.5,0,3,60,50,40,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
'''
E=[]
def ev(a,b,st,tx,fade=(350,350)): E.append(f'Dialogue: 0,{f(a)},{f(b)},{st},,0,0,0,,{{\\fad({fade[0]},{fade[1]})}}{tx}')
def fact(a,d,big,sub): ev(a,a+d,'Big',big); ev(a,a+d,'Sub',sub)
def live(a,b,fn,sub,step=.125):
    ev(a,b,'Sub',sub); t=a; last=None; st=a
    while t<=b+1e-6:
        x=fn(t) if t<b else None
        if x!=last:
            if last is not None: E.append(f'Dialogue: 0,{f(st)},{f(t)},Big,,0,0,0,,{last}')
            st=t; last=x
        t+=step
ln=lambda s,i,o=0: L[(s,i)][0]+o
le=lambda s,i: sum(L[(s,i)])
at=lambda k:S[k][0]; en=lambda k:sum(S[k])
for i,(s,name) in enumerate([('rogue','A ROGUE PLANET'),('hole','THE SUN BECOMES\\NA BLACK HOLE'),('moon','THE MOON FALLS'),('sun','EARTH FALLS\\NINTO THE SUN'),('nstar','TWO NEUTRON STARS\\NCOLLIDE')]):
    a=secs[s][0]+.5; ev(a,a+3.5,'Num',str(i+1)); ev(a,a+3.5,'Ch',name)
ev(ie-3.6,ie-.3,'Ttl','5 WAYS\\NEARTH COULD END',(250,400))
ev(1,end-3,'Note','Thought experiment. Not to scale.')
# 1
fact(ln('rogue',0,6.2),6.0,'20x','more rogue planets than stars (one NASA estimate)')
fact(ln('rogue',2,.4),4.6,'318 EARTHS','the mass of Jupiter')
live(at('r3')+.2,en('r3')-.2,lambda t:f"{int(round((lambda h:math.sqrt(150000**2+(90000*h)**2))(16*(1-min(1,(t-at('r3'))/(en('r3')-at('r3')-1.0)))**1.5)/1000)*1000):,} KM",'distance to Earth')
fact(ln('rogue',4,1.6),5.6,'~400,000x','the pull of the Moon\'s tides (our estimate)')
live(at('r7')+.3,en('r8')-.3,lambda t:(lambda v:f'{v:.1f} KM/S')(29.8+20*(lambda q:q*q*(3-2*q))(min(1,max(0,(t-at('r7')-1.5)/9.5)))),'Earth\'s speed. The Sun loses us above 42')
def au(t): u=min(1,max(0,(t-at('r9'))/S['r9'][1])); d=365*u**1.6; return d,1+4.2*(d/192)**.85
live(at('r9')+.2,en('r9')-.2,lambda t:f'DAY {int(au(t)[0])}   SUNLIGHT {max(1,round(100/au(t)[1]**2))}%','after the flyby (our estimate)')
fact(ln('rogue',7,5.6),6.5,'3.5 EARTH MASSES','needed to keep an ocean liquid without a sun')
# 2
fact(ln('hole',1,4.6),4.4,'700,000 KM TO 3 KM',"the Sun's radius, before and after")
fact(ln('hole',2,4.0),5.5,'SAME MASS, SAME PULL','Earth stays on its orbit')
live(at('h4')+.2,at('h5')+1.0,lambda t:(lambda q:f'{int(q//60)}:{int(q%60):02d}')(500*max(0,min(1,(t-at('h4')-.2)/(at('h5')+.8-at('h4')-.2)))),'the last sunlight is on its way')
def tc(d):
    P=[(0,15),(7,-3),(30,-22),(120,-50),(365,-73)]
    for (a,x),(b,y) in zip(P,P[1:]):
        if d<=b: return x+(y-x)*(d-a)/(b-a)
    return -73
live(at('h8')+.3,en('h8')-.3,lambda t:(lambda d:f'DAY {int(d)}   {tc(d):.0f}°C'.replace('-','−'))(365*(min(1,(t-at('h8'))/(S['h8'][1]-2.5)))**2.6),'average surface temperature (curve between sourced points)')
fact(ln('hole',7,1.8),3.4,'~1,000 YEARS','for the deepest ocean to freeze')
# 3
def md(t): a,h,b=at('m2'),ln('moon',2,1.3),ln('moon',6,3.6); return 384400*.5**max(0,(t-a)/(h-a)) if t<h else 192200*(18000/192200)**min(1,(t-h)/(b-h))
live(at('m2')+.2,ln('moon',6,5.2),lambda t:f'{int(round(md(t)/100)*100):,} KM','distance to the Moon')
fact(ln('moon',6,6.0),7.5,'ROCHE LIMIT','where Earth\'s gravity pulls the Moon apart')
fact(ln('moon',10,10.0),7.4,'12 KM VS 3,500 KM','the asteroid that ended the dinosaurs, and the Moon')
# 4
fact(ln('sun',0,8.4),3.4,'30 KM/S','the sideways speed that keeps us alive')
cu=[(at('s3')+1.0,0),(ln('sun',3,1),30),(ln('sun',4),41),(ln('sun',5),50),(ln('sun',6),57),(ln('sun',8,-1),63.5),(ln('sun',9),64.6)]
def day(t):
    for (a,x),(b,y) in zip(cu,cu[1:]):
        if t<=b: return x+(y-x)*max(0,(t-a)/(b-a))
    return 64.6
def rr(d): # free fall from rest at 1 AU: d = 64.57*(2/pi)*(acos(sqrt r)+sqrt(r(1-r)))
    lo,hi=0,1
    for _ in range(40):
        m=(lo+hi)/2
        if 64.57*2/math.pi*(math.acos(math.sqrt(m))+math.sqrt(m*(1-m)))>d: lo=m
        else: hi=m
    return (lo+hi)/2
live(at('s3')+1.0,at('s10')+2.4,lambda t:f'DAY {int(day(t))}   {max(.7,149.6*rr(min(64.5,day(t)))):.0f} MILLION KM','distance to the Sun')
fact(at('s11')+.8,5.6,'333,000x','more massive than Earth')
# 5
fact(ln('nstar',1,7.6),5.4,'1 BILLION TONS','one sugar cube of neutron star')
T0=ln('nstar',3); M=at('n5')
tau=lambda t:100*max(.0,(M-t)/(M-T0))**2.2
live(T0,M,lambda t:f'IMPACT IN {math.ceil(tau(t))} S   {int(min(700,12*(100/max(.02,tau(t)))**.375))} TURNS/S','two neutron stars, slowed down')
fact(at('n5')+1.2,5.0,'100,000,000x','brighter than the Sun')
live(at('n7')+.2,en('n8')-.2,lambda t:f"BLAST IN {math.ceil(33*(1-min(1,(t-at('n7'))/(en('n8')-at('n7')-.3))))} MIN",'60,000 km per second (our estimate)')
fact(ln('nstar',8,1.6),5.0,'130,000,000 LIGHT-YEARS','the real collision, seen in 2017')
fact(ln('nstar',8,8.6),4.6,'~10 EARTHS','of gold and platinum, by one estimate')
open(sys.argv[2],'w',encoding='utf8').write(H+'\n'.join(E)+'\n'); print(len(E),'events')
