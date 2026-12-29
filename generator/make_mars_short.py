"""make_mars_short.py <work dir with textures> <out.mp4> [--sheet]: "What if Mars hit Earth?" 30 s, 1080x1920, 30 fps, one shot (mars.h on long/five_ways/scenes.c)."""
import subprocess,sys,os
from PIL import ImageFont
W,OUT=sys.argv[1:3]; G=os.path.dirname(os.path.abspath(__file__)); D=30; TC=1.7; run=lambda c:subprocess.run(c,shell=True,check=True)
run(f"""gcc -O3 -march=native -ffast-math -w -DW=1080 -DH=1920 -DFPS_=30 -DEXTRA -DSHOTS='"../../generator/mars.h"' {G}/../long/five_ways/scenes.c -o {W}/mars -fopenmp -lm""")
CAP=[(0,2.7,'What if Mars hit Earth?','Nothing alive would survive'),(2.8,5.8,'Mars is half as wide as Earth','and a tenth of its mass'),(5.8,9.0,'It hits at over 34,000 km per hour','pulled in by gravity alone'),(9.0,12.2,'The blast beats the dinosaur asteroid','tens of millions of times over'),(12.2,15.6,'The oceans are gone','The surface is a sea of magma'),(15.6,19.0,'The new sky is vaporized rock','at about 1,700 degrees Celsius'),(19.0,22.4,'The wreckage spreads into a ring','of molten rock and metal'),(22.4,26.0,'A crash like this likely made our Moon','about 4.5 billion years ago'),(26.0,30,'Now Earth gets a second one','and nobody is left to see it')]
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; fit=lambda s,m:min(m,int(m*950/ImageFont.truetype(B,m).getlength(s)))
f=lambda t:f'0:{int(t//60):02d}:{t%60:05.2f}'
st=lambda n,s,c,o:f'Style: {n},Inter ExtraBold,{s},{c},&H00FFFFFF,&H20000000,&H00000000,0,0,0,0,100,100,0,0,1,{o},0,8,40,40,0,1\n'
H='[Script Info]\nPlayResX: 1080\nPlayResY: 1920\nWrapStyle: 2\nScaledBorderAndShadow: yes\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n'+st('A',88,'&H00FFFFFF',5)+st('B',64,'&H007AD2FF',4)+st('C',52,'&H10FFFFFF',4)+st('N',32,'&H40FFFFFF',3)+'[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n'
E=[]
for a,b,x,y in CAP:
    fd='{\\fad(%d,%d)}'%(0 if a==0 else 200,0 if b==30 else 180)
    k=1.21 # libass sizes Inter smaller than PIL for the same number
    E+=[f'Dialogue: 0,{f(a)},{f(b)},A,,0,0,180,,{fd}{{\\fs{int(fit(x,74)*k)}}}{x}',f'Dialogue: 0,{f(a)},{f(b)},B,,0,0,278,,{fd}{{\\fs{int(fit(y,54)*k)}}}{y}']
def minutes(s): a=s-TC; return a*5 if a<0 else 60*(a/10.8)**1.25 if a<10.8 else 60+240*((a-10.8)/20.5)**1.35
last=None; s0=0; t=0
while t<=D+.01:
    m=minutes(t); x=f'IMPACT IN {int(-m)+1} MIN' if m<0 else f'{int(m)} MIN AFTER IMPACT' if m<60 else f'{int(m//60)} H {int(m%60//5*5):02d} MIN AFTER IMPACT'
    if x!=last:
        if last: E.append(f'Dialogue: 0,{f(s0)},{f(t)},C,,0,0,384,,{last}')
        s0=t; last=x
    t+=1/15
E.append(f'Dialogue: 0,{f(s0)},{f(D+1)},C,,0,0,384,,{last}') if last else None
E.append(f'Dialogue: 0,{f(0)},{f(D)},N,,0,0,452,,Thought experiment. Not to scale.')
open(W+'/mars.ass','w').write(H+'\n'.join(E)+'\n'); run(f'python3 {G}/space_music2.py {W}/mars.wav dread {D} {TC} 19')
L=[]
for k in range(0,D*30,60):
    p=f'{W}/mars_{k}.mp4'; L.append(p)
    if not os.path.exists(p): run(f'cd {W} && ./mars x {D} {k} {k+60} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 {p}')
open(W+'/ml.txt','w').write(''.join(f"file '{p}'\n" for p in L))
li=float([l for l in subprocess.run(f'ffmpeg -i {W}/mars.wav -af ebur128 -f null -',shell=True,capture_output=True,text=True).stderr.splitlines() if l.strip().startswith('I:')][-1].split()[1])
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/ml.txt -i {W}/mars.wav -vf ass={W}/mars.ass -af "volume={-13.8-li}dB,aresample=176400,alimiter=limit=0.70:level=false" -ar 44100 -c:v libx264 -preset medium -crf 18 -maxrate 22M -bufsize 40M -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -shortest -movflags +faststart {OUT}'); print(os.path.getsize(OUT)/1e6,'MB')
