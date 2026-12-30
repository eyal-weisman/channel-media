"""make_arrive_short.py <work dir with textures> <out.mp4>: "What if a giant star replaced our Sun?" 44 s, 1080x1920, 30 fps (arrive.h on long/five_ways/scenes.c). STEP=n env for a fast preview."""
import subprocess,sys,os
from PIL import ImageFont
W,OUT=sys.argv[1:3]; G=os.path.dirname(os.path.abspath(__file__)); D=44; TC=6.0; STEP=int(os.environ.get('STEP','1')); run=lambda c:subprocess.run(c,shell=True,check=True)
run(f"""gcc -O3 -march=native -ffast-math -w -DW=1080 -DH=1920 -DFPS_=30 -DEXTRA -DSHOTS='"../../generator/arrive.h"' {G}/../long/five_ways/scenes.c -o {W}/arrive -fopenmp -lm""")
CAP=[(0,4.2,'What if a giant star','replaced our Sun?'),(4.2,8.3,'Meet Stephenson 2-18','one of the biggest stars known'),(8.3,12.2,'It swallows our Sun','and then it reaches Earth'),(12.2,16.4,'Six planets are gone','from Mercury to Saturn'),(16.4,20.2,'By one estimate, 2,150 Suns wide','Its true size is still uncertain'),(20.2,24.8,'Only Uranus and Neptune stay outside','roasted by its light'),(24.8,29.4,'And Earth?','It is now deep inside the star'),(29.4,33.6,'The oceans boil away','The sky fills with steam'),(33.6,38.2,'The ground melts into a sea of lava','Nothing survives'),(38.2,44,'Gas drags what is left inward','and Earth is never seen again')]
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; fit=lambda s,m:min(m,int(m*950/ImageFont.truetype(B,m).getlength(s)))
f=lambda t:f'0:{int(t//60):02d}:{t%60:05.2f}'
st=lambda n,s,c,o:f'Style: {n},Inter ExtraBold,{s},{c},&H00FFFFFF,&H20000000,&H00000000,0,0,0,0,100,100,0,0,1,{o},0,8,40,40,0,1\n'
H='[Script Info]\nPlayResX: 1080\nPlayResY: 1920\nWrapStyle: 2\nScaledBorderAndShadow: yes\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n'+st('A',88,'&H00FFFFFF',5)+st('B',64,'&H007AD2FF',4)+st('C',52,'&H10FFFFFF',4)+st('N',32,'&H40FFFFFF',3)+st('L',38,'&H10FFFFFF',3)+'[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n'
E=[]
for a,b,x,y in CAP:
    fd='{\\fad(%d,%d)}'%(0 if a==0 else 200,0 if b==D else 180)
    k=1.21 # libass sizes Inter smaller than PIL for the same number
    E+=[f'Dialogue: 0,{f(a)},{f(b)},A,,0,0,180,,{fd}{{\\fs{int(fit(x,74)*k)}}}{x}',f'Dialogue: 0,{f(a)},{f(b)},B,,0,0,278,,{fd}{{\\fs{int(fit(y,54)*k)}}}{y}']
sys.path.insert(0,G); _w,_h=W,H; from arrive_cam import *; W,H=_w,_h
def counter(s):
    if s<TD0+.8: return f'PLANETS SWALLOWED: {sum(1 for t in T_SW if t is not None and t<=s)} OF 8'
    h=48*((s-TD0)/15.6)**1.5; return f'{int(h)} H {int(h%1*60):02d} MIN INSIDE THE STAR'
last=None; s0=0; t=0
while t<=D+.01:
    x=counter(t)
    if x!=last:
        if last: E.append(f'Dialogue: 0,{f(s0)},{f(t)},C,,0,0,384,,{last}')
        s0=t; last=x
    t+=1/15
E.append(f'Dialogue: 0,{f(s0)},{f(D+1)},C,,0,0,384,,{last}') if last else None
E.append(f'Dialogue: 0,{f(0)},{f(D)},N,,0,0,452,,Thought experiment. Not to scale.')
t=0
lab=lambda t,x,y,txt,al=4,op=0: E.append(f'Dialogue: 1,{f(t)},{f(t+1/15)},L,,0,0,0,,{{\\an{al}\\pos({x:.0f},{y:.0f})\\alpha&H{int(op):02X}&}}{txt}')
while t<26:
    ep=proj(t,planet(3,t)); o=wcam(t)[0]; near=np.linalg.norm(o)<20
    for i in range(8):
        q=planet(i,t)
        if hidden(t,q) or (i<4 and not near) or (i>5 and t<21) : continue
        x,y=proj(t,q)
        if not(10<x<1060 and 500<y<1890): continue
        op=255*min(1,max(0,(t-25.2)/.6)) if i>5 else 0; side=x>820; lab(t,x-(QR[i]+16) if side else x+QR[i]*(2.2 if i==5 else 1)+12,y-2,NM[i],6 if side else 4,op)
    if t<4.6: x,y=proj(t,np.zeros(3)); lab(t,x,y-46,'Sun',2)
    if 17<=t<19.9: x,y=proj(t,np.array([3,12,-6])); lab(t,x-40,y,'Our Sun at this scale:\\Nsmaller than one pixel',6)
    t+=1/15
open(W+'/arrive.ass','w').write(H+'\n'.join(E)+'\n'); run(f'python3 {G}/space_music2.py {W}/arrive.wav dread {D} {TC} 29.4 -2 {G}/arrive_cues.py')
L=[]
for k in range(0,D*30,60):
    p=f'{W}/arrive_{k}_s{STEP}.mp4'; L.append(p)
    if not os.path.exists(p): run(f'cd {W} && ./arrive x {D} {k} {k+60} {STEP} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r {30//STEP if STEP>1 else 30} -i - -r 30 -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 {p}')
open(W+'/al.txt','w').write(''.join(f"file '{p}'\n" for p in L))
li=float([l for l in subprocess.run(f'ffmpeg -i {W}/arrive.wav -af ebur128 -f null -',shell=True,capture_output=True,text=True).stderr.splitlines() if l.strip().startswith('I:')][-1].split()[1])
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/al.txt -i {W}/arrive.wav -vf ass={W}/arrive.ass -af "volume={-13.8-li}dB,aresample=176400,alimiter=limit=0.70:level=false" -ar 44100 -c:v libx264 -preset medium -crf 18 -maxrate 22M -bufsize 40M -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -shortest -movflags +faststart {OUT}'); print(os.path.getsize(OUT)/1e6,'MB')
