"""make.py <work dir with Earth textures> <kitchen frames dir> <out.mp4> [half]: joins kitchen.py frames and blast.c, adds captions, counter, score.
half = 540x960 preview, every 2nd frame. Kitchen frames k_0000.png... from kitchen.py."""
import subprocess,sys,os,numpy as np
from scipy.ndimage import uniform_filter1d as uf
from PIL import Image,ImageFont,ImageFilter
W,K,OUT=sys.argv[1:4]; HALF=len(sys.argv)>4; G=os.path.dirname(os.path.abspath(__file__)); w,h=(540,960) if HALF else (1080,1920); ST=2 if HALF else 1; D=35.5; N=int(D*30); FA,FB=224,238; F0=int(7.6*30)
run=lambda c:subprocess.run(c,shell=True,check=True); tag='h' if HALF else 'f'
run(f'gcc -O3 -march=native -ffast-math -w -DW={w} -DH={h} {G}/blast.c -o {W}/blast_{tag} -fopenmp -lm')
os.makedirs(f'{W}/sp_{tag}',exist_ok=True)
for a in range(F0,N,60): # space part in chunks, so a stopped render can continue
    p=f'{W}/sp_{tag}/{a}.mkv'
    if not os.path.exists(p): run(f'cd {W} && ./blast_{tag} {a} {min(N,a+60)} {ST} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s {w}x{h} -r {30//ST} -i - -c:v libx264rgb -preset ultrafast -crf 6 t_{tag}.mkv && mv t_{tag}.mkv {p}')
CAP=[(0,2.5,'One teaspoon of a neutron star','weighs over a billion tons'),(2.5,5.0,'Its own gravity is so strong','that the whole table falls into it'),(5.0,7.35,"Only the star's gravity kept it squeezed",'Here, nothing does'),(8.7,12.2,'So it explodes','the moment it is free'),(12.2,16.2,'More energy than the asteroid','that ended the dinosaurs'),(16.2,20.6,'The shock wave runs around the planet',"Krakatoa's did it 3 times in 1883"),(20.6,25.0,'Burning debris falls back everywhere','and the sky itself glows red'),(25.0,29.6,'It meets itself','on the far side of the world'),(29.9,35.5,'And one neutron star holds','a billion billion teaspoons')]
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; fit=lambda s,m:min(m,int(m*960/ImageFont.truetype(B,m).getlength(s))); f=lambda t:f'0:{int(t//60):02d}:{t%60:05.2f}'
st=lambda n,s,c,o:f'Style: {n},Inter ExtraBold,{s},{c},&H00FFFFFF,&H28000000,&H70000000,0,0,0,0,100,100,0,0,1,{o},2,8,40,40,0,1\n'
H='[Script Info]\nPlayResX: 1080\nPlayResY: 1920\nWrapStyle: 2\nScaledBorderAndShadow: yes\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n'+st('A',88,'&H00FFFFFF',5)+st('B',64,'&H007AD2FF',4)+st('C',50,'&H10FFFFFF',4)+st('N',32,'&H40FFFFFF',3)+'[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n'; E=[]
for a,b,x,y in CAP:
    fd='{\\fad(%d,%d)}'%(0 if a==0 else 200,0 if b==D else 180); E+=[f'Dialogue: 0,{f(a)},{f(b)},A,,0,0,180,,{fd}{{\\fs{int(fit(x,74)*1.21)}}}{x}',f'Dialogue: 0,{f(a)},{f(b)},B,,0,0,278,,{fd}{{\\fs{int(fit(y,54)*1.21)}}}{y}']
E.append(f'Dialogue: 0,{f(.6)},{f(7.35)},C,,0,0,384,,{{\\fad(300,200)}}EXTREME SLOW MOTION')
S0,SE=7.6,29.6; last=None; t=8.7; s0=t
while t<SE+.05:
    x=min(max((t-S0)/(SE-S0),0),1); km=int(round((.045+(np.pi-.045)*x**1.22)*6371/10)*10); s=f'SHOCK WAVE: {min(km,20015):,} KM'
    if s!=last:
        if last: E.append(f'Dialogue: 0,{f(s0)},{f(t)},C,,0,0,384,,{last}')
        s0=t; last=s
    t+=1/15
E.append(f'Dialogue: 0,{f(s0)},{f(30.6)},C,,0,0,384,,{{\\fad(0,400)}}SHOCK WAVE: 20,015 KM')
E.append(f'Dialogue: 0,{f(0)},{f(D)},N,,0,0,452,,Thought experiment. Not to scale.'); open(f'{W}/ts.ass','w').write(H+'\n'.join(E)+'\n')
run(f'python3 {G}/score.py {W}/ts.wav')
li=float([l for l in subprocess.run(f'ffmpeg -i {W}/ts.wav -af ebur128 -f null -',shell=True,capture_output=True,text=True).stderr.splitlines() if l.strip().startswith('I:')][-1].split()[1])
open(f'{W}/ts_{tag}.txt','w').write(''.join(f"file 'sp_{tag}/{a}.mkv'\n" for a in range(F0,N,60)))
rd=subprocess.Popen(f'cd {W} && ffmpeg -loglevel error -f concat -safe 0 -i ts_{tag}.txt -f rawvideo -pix_fmt rgb24 -',shell=True,stdout=subprocess.PIPE)
enc=subprocess.Popen(f'ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s {w}x{h} -r {30//ST} -i - -i {W}/ts.wav -vf "ass={W}/ts.ass" -af "volume={-13.8-li}dB,aresample=176400,alimiter=limit=0.70:level=false" -ar 44100 -r 30 -c:v libx264 -preset {"veryfast" if HALF else "medium"} -crf {21 if HALF else 17} -maxrate 24M -bufsize 44M -pix_fmt yuv420p -g 60 -c:a aac -b:a 192k -shortest -movflags +faststart {OUT}',shell=True,stdin=subprocess.PIPE)
yy=np.linspace(0,1,h)[:,None,None]; top=1-.50*np.clip((.34-yy)/.25,0,1); rs=np.random.default_rng(1)
def kitchen(i):
    im=Image.open(f'{K}/k_{i:04d}.png').convert('RGB'); im=im.resize((w,h),Image.LANCZOS)
    if not HALF: im=im.filter(ImageFilter.UnsharpMask(1.6,45,2))
    a=(np.asarray(im,np.float32)/255)**2.2; hi=np.clip(a-.80,0,1)*4; q=hi[::4,::4]
    def bl(q,r):
        r=int(2*r+1)
        for _ in range(2): q=uf(uf(q,r,0),r,1)
        return q
    g=bl(q,3*w/1080+1)*.35+bl(q,14*w/1080+1)*.35+bl(q,40*w/1080+1)*.5; g=np.stack([np.asarray(Image.fromarray(g[...,c]).resize((w,h),Image.BILINEAR)) for c in range(3)],-1); k=max(0,(i-206)/28); a=a*top+g*(.35+3.2*k*k)+max(0,(i-216)/16)**3*.9; a=np.clip(a,0,1)**(1/2.2); return np.clip(a+rs.normal(0,.008,(h,w,1)),0,1)
sz=w*h*3
for i in range(0,N,ST):
    s=np.frombuffer(rd.stdout.read(sz),np.uint8).reshape(h,w,3)/255. if i>=F0 else None; k=kitchen(i) if i<FB else None
    if s is None: o=k
    elif k is None: o=s
    else: m=min(1,max(0,(i-FA)/(FB-FA))); m=m*m*(3-2*m); o=k*(1-m)+s*m
    enc.stdin.write((o*255+.5).astype(np.uint8).tobytes())
enc.stdin.close(); enc.wait(); print(OUT,os.path.getsize(OUT)/1e6,'MB')
