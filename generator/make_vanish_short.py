"""make_vanish_short.py <work dir with textures> <out.mp4>: "What if the Sun vanished?" 42 s, 1080x1920, 30 fps (vanish.h on long/five_ways/scenes.c). STEP=n env for a fast preview."""
import subprocess,sys,os,math
from PIL import ImageFont
W,OUT=sys.argv[1:3]; G=os.path.dirname(os.path.abspath(__file__)); D=42; STEP=int(os.environ.get('STEP','1')); run=lambda c:subprocess.run(c,shell=True,check=True)
run(f"""gcc -O3 -march=native -ffast-math -w -DW=1080 -DH=1920 -DFPS_=30 -DEXTRA -DSHOTS='"../../generator/vanish.h"' {G}/../long/five_ways/scenes.c -o {W}/vanish -fopenmp -lm""")
CAP=[(0,4.0,'If the Sun vanished right now,',"you wouldn't notice for 8 minutes"),(4.0,7.8,'Its last light is still on the way','Mercury goes dark first'),(7.8,11.6,'Gravity is just as slow','its pull also travels at light speed'),(11.6,14.5,'So Earth keeps circling','a Sun that is already gone'),(14.5,17.3,'8 minutes 20 seconds: lights out','Earth flies off in a straight line'),(17.3,20.5,'Jupiter shines on for over an hour','its sunlight is still on the way'),(20.5,25.0,'Within days','it is colder than frozen seawater'),(25.0,31.0,'In about a year: \u221273\u00b0C','the oceans are capped with ice'),(31.0,37.0,'In about 1,000 years','even the deepest water freezes'),(37.0,42,'A frozen world','drifting through the dark forever')]
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; fit=lambda s,m:min(m,int(m*950/ImageFont.truetype(B,m).getlength(s)))
f=lambda t:f'0:{int(t//60):02d}:{t%60:05.2f}'
st=lambda n,s,c,o:f'Style: {n},Inter ExtraBold,{s},{c},&H00FFFFFF,&H20000000,&H00000000,0,0,0,0,100,100,0,0,1,{o},0,8,40,40,0,1\n'
H='[Script Info]\nPlayResX: 1080\nPlayResY: 1920\nWrapStyle: 2\nScaledBorderAndShadow: yes\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n'+st('A',88,'&H00FFFFFF',5)+st('B',64,'&H007AD2FF',4)+st('C',52,'&H10FFFFFF',4)+st('N',32,'&H40FFFFFF',3)+st('L',38,'&H10FFFFFF',3)+st('T',44,'&H007AD2FF',4)+'[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n'
E=[]
for a,b,x,y in CAP:
    fd='{\\fad(%d,%d)}'%(0 if a==0 else 200,0 if b==D else 180); k=1.21 # libass sizes Inter smaller than PIL for the same number
    E+=[f'Dialogue: 0,{f(a)},{f(b)},A,,0,0,180,,{fd}{{\\fs{int(fit(x,74)*k)}}}{x}',f'Dialogue: 0,{f(a)},{f(b)},B,,0,0,278,,{fd}{{\\fs{int(fit(y,54)*k)}}}{y}']
sys.path.insert(0,G); _w,_h=W,H; from vanish_cam import *; W,H=_w,_h
TOM=39.0
def temp(d): return 15-88*math.log(1+d/3)/math.log(1+365/3)
def counter(s):
    if s>=TOM: return None
    if s<TE+.05: sec=int(max(0,s-TV)/(TE-TV)*500+1e-6) if s>=TV else 0; return f'{sec//60} MIN {sec%60:02d} S SINCE THE SUN VANISHED'
    d=10**ldays(s)
    if d<1: h=d*24; return f'{int(h)} H {int(h%1*60):02d} MIN SINCE THE SUN VANISHED'
    if d<365: t=round(temp(d)); return f'DAY {int(d)}  \u00b7  AVERAGE {"\u2212" if t<0 else ""}{abs(t)}\u00b0C'
    return f'YEAR {int(d/365.25):,}  \u00b7  BELOW \u221273\u00b0C'
last=None; s0=0; t=0
while t<=D+.01:
    x=counter(t)
    if x!=last:
        if last: E.append(f'Dialogue: 0,{f(s0)},{f(t)},C,,0,0,384,,{last}')
        s0=t; last=x
    t+=1/30
E.append(f'Dialogue: 0,{f(TOM)},{f(D)},T,,0,0,388,,{{\\fad(300,0)}}Tomorrow: a teaspoon of neutron star on Earth')
E.append(f'Dialogue: 0,{f(0)},{f(D)},N,,0,0,452,,Thought experiment. Not to scale.')
lab=lambda t,x,y,txt,al=4,op=0: E.append(f'Dialogue: 1,{f(t)},{f(t+1/15)},L,,0,0,0,,{{\\an{al}\\pos({x:.0f},{y:.0f})\\alpha&H{int(min(255,op)):02X}&}}{txt}')
t=0
while t<TDV+.4:
    fo=255*ee(TDV,TDV+.4,t)
    for i in range(4):
        p=proj(t,planet(i,t))
        if not p: continue
        x,y=p
        if not(10<x<1060 and 560<y<1880): continue
        dark=t>tfront(i)+.2; side=x>800; r=QR[i]
        lab(t,x-(r+14) if side else x+r+14,y-2,NM[i],6 if side else 4,max(fo,150 if dark else 0))
    if t<TV+.5: x,y=proj(t,np.zeros(3)); lab(t,x,y-50,'Sun',2,255*ee(TV,TV+.5,t))
    rs=shellR(t); PL=[q for q in (proj(t,planet(i,t)) for i in range(4)) if q]
    if TV+.6<t<TDV:
        az=.25+.010*t; a=np.arctan2(np.cos(az),np.sin(az))+.45; best=proj(t,np.array([rs*np.cos(a),0,rs*np.sin(a)]))
        if best: lab(t,best[0],best[1]+14,'LAST SUNLIGHT',8,255*(1-ee(TV+.6,TV+1.2,t))+255*ee(TDV-.6,TDV,t))
    t+=1/15
t=TD1
while t<20.4: lab(t,905-24,1690,'Jupiter',6,255*(1-ee(TD1,TD1+.6,t))+255*ee(19.6,20.4,t)); t+=1/15
open(W+'/vanish.ass','w').write(H+'\n'.join(E)+'\n'); run(f'python3 {G}/space_music2.py {W}/vanish.wav dread {D} 0.8 14.5 1 {G}/vanish_cues.py')
L=[]
for k in range(0,D*30,60):
    p=f'{W}/vanish_{k}_s{STEP}.mp4'; L.append(p)
    if not os.path.exists(p): run(f'cd {W} && ./vanish x {D} {k} {k+60} {STEP} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r {30/STEP if STEP>1 else 30} -i - -r 30 -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 {p}')
open(W+'/vl.txt','w').write(''.join(f"file '{p}'\n" for p in L))
li=float([l for l in subprocess.run(f'ffmpeg -i {W}/vanish.wav -af ebur128 -f null -',shell=True,capture_output=True,text=True).stderr.splitlines() if l.strip().startswith('I:')][-1].split()[1])
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/vl.txt -i {W}/vanish.wav -vf ass={W}/vanish.ass -af "volume={-13.8-li}dB,aresample=176400,alimiter=limit=0.70:level=false" -ar 44100 -c:v libx264 -preset medium -crf 18 -maxrate 22M -bufsize 40M -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -shortest -movflags +faststart {OUT}'); print(os.path.getsize(OUT)/1e6,'MB')
