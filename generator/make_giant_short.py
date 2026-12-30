"""make_giant_short.py <work dir with textures> <out.mp4>: "What if Stephenson 2-18 replaced the Sun?" 34 s, 1080x1920, 30 fps, one shot (giant.h on long/five_ways/scenes.c). STEP=n env for a fast preview (every n-th frame, held)."""
import subprocess,sys,os
from PIL import ImageFont
W,OUT=sys.argv[1:3]; G=os.path.dirname(os.path.abspath(__file__)); D=34; TC=2.3; STEP=int(os.environ.get('STEP','1')); run=lambda c:subprocess.run(c,shell=True,check=True)
run(f"""gcc -O3 -march=native -ffast-math -w -DW=1080 -DH=1920 -DFPS_=30 -DEXTRA -DSHOTS='"../../generator/giant.h"' {G}/../long/five_ways/scenes.c -o {W}/giant -fopenmp -lm""")
CAP=[(0,2.45,'Swap the Sun for Stephenson 2-18','and it swallows Earth whole'),(2.45,5.6,'One of the biggest stars known','Its true size is still uncertain'),(5.6,9.4,'By one estimate, 2,150 times wider','Its edge would reach past Saturn'),(9.4,13.5,'Up to 440,000 times brighter','and Earth is deep inside it'),(13.5,17.5,'The oceans boil away','The sky fills with steam'),(17.5,21.5,'About 10 billion Suns would fit inside','Earth is a speck in the fire'),(21.5,26.0,'The crust melts into a sea of lava','Earth glows like an ember'),(26.0,34,"The star's gas drags Earth inward",'and it is never seen again')]
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; fit=lambda s,m:min(m,int(m*950/ImageFont.truetype(B,m).getlength(s)))
f=lambda t:f'0:{int(t//60):02d}:{t%60:05.2f}'
st=lambda n,s,c,o:f'Style: {n},Inter ExtraBold,{s},{c},&H00FFFFFF,&H20000000,&H00000000,0,0,0,0,100,100,0,0,1,{o},0,8,40,40,0,1\n'
H='[Script Info]\nPlayResX: 1080\nPlayResY: 1920\nWrapStyle: 2\nScaledBorderAndShadow: yes\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n'+st('A',88,'&H00FFFFFF',5)+st('B',64,'&H007AD2FF',4)+st('C',52,'&H10FFFFFF',4)+st('N',32,'&H40FFFFFF',3)+st('L',38,'&H10FFFFFF',3)+'[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n'
E=[]
for a,b,x,y in CAP:
    fd='{\\fad(%d,%d)}'%(0 if a==0 else 200,0 if b==D else 180)
    k=1.21 # libass sizes Inter smaller than PIL for the same number
    E+=[f'Dialogue: 0,{f(a)},{f(b)},A,,0,0,180,,{fd}{{\\fs{int(fit(x,74)*k)}}}{x}',f'Dialogue: 0,{f(a)},{f(b)},B,,0,0,278,,{fd}{{\\fs{int(fit(y,54)*k)}}}{y}']
sys.path.insert(0,G); from giant_cam import stars,proj,T1,T3,PA,PAN
def counter(s):
    if s<T3: return f'STAR WIDTH: {int(round(stars(s))):,} x THE SUN'
    h=48*((s-T3)/23.5)**1.5; return f'{int(h)} H {int(h%1*60):02d} MIN INSIDE THE STAR'
last=None; s0=0; t=0
while t<=D+.01:
    x=counter(t)
    if x!=last:
        if last: E.append(f'Dialogue: 0,{f(s0)},{f(t)},C,,0,0,384,,{last}')
        s0=t; last=x
    t+=1/15
E.append(f'Dialogue: 0,{f(s0)},{f(D+1)},C,,0,0,384,,{last}') if last else None
E.append(f'Dialogue: 0,{f(0)},{f(D)},N,,0,0,452,,Thought experiment. Not to scale.')
import math
NM=['Mars','Jupiter','Saturn']; t=T1+.3
while t<9.2:
    R=.00465*stars(t); a1=f(t); a2=f(t+1/15)
    for i,a in enumerate(PA):
        if R>a: continue
        th=PAN[i]+t*.01; p=proj(t,[a*math.cos(th),0,a*math.sin(th)])
        if p and 30<p[0]<1000 and 520<p[1]<1880: E.append(f'Dialogue: 1,{a1},{a2},L,,0,0,0,,{{\\an4\\pos({p[0]+22:.0f},{p[1]-4:.0f})}}{NM[i]}')
    if 6.8<=t<9.0:
        p=proj(t,[3,12,-6]); E.append(f'Dialogue: 1,{a1},{a2},L,,0,0,0,,{{\\an6\\pos({p[0]-40:.0f},{p[1]:.0f})}}Our Sun at this scale:\\Nsmaller than one pixel')
    t+=1/15
open(W+'/giant.ass','w').write(H+'\n'.join(E)+'\n'); run(f'python3 {G}/space_music2.py {W}/giant.wav dread {D} {TC} 21.5 -2')
L=[]
for k in range(0,D*30,60):
    p=f'{W}/giant_{k}_s{STEP}.mp4'; L.append(p)
    if not os.path.exists(p): run(f'cd {W} && ./giant x {D} {k} {k+60} {STEP} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r {30//STEP if STEP>1 else 30} -i - -r 30 -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 {p}')
open(W+'/gl.txt','w').write(''.join(f"file '{p}'\n" for p in L))
li=float([l for l in subprocess.run(f'ffmpeg -i {W}/giant.wav -af ebur128 -f null -',shell=True,capture_output=True,text=True).stderr.splitlines() if l.strip().startswith('I:')][-1].split()[1])
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/gl.txt -i {W}/giant.wav -vf ass={W}/giant.ass -af "volume={-13.8-li}dB,aresample=176400,alimiter=limit=0.70:level=false" -ar 44100 -c:v libx264 -preset medium -crf 18 -maxrate 22M -bufsize 40M -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -shortest -movflags +faststart {OUT}'); print(os.path.getsize(OUT)/1e6,'MB')
