"""assemble.py <work> <timing.json> <mix.wav> <out.mp4>: intro montage + shots + overlays + sound, two-pass, under 100 MB."""
import subprocess,sys,os
from timeline import build,FPS
W,TJ,MIX,OUT=sys.argv[1:5]; L,secs,shots,ie,end=build(TJ); D={a:c for a,b,c in shots}; run=lambda c:subprocess.run(c,shell=True,check=True)
a1=L[('intro',1)][0]-.35 # intro: the break-up of Earth, then a fast cut through all five, then black with the title
cuts=[('n13',.55,a1)]+[('r3',5.6,2.6),('h2',.9,2.7),('m8',3.5,2.4),('s10',.6,2.3),('n5',.0,None)]
t=sum(c[2] for c in cuts[:-1]); T0=ie-3.7; cuts[-1]=('n5',0,T0-t); lst=[]; N=0
for i,(n,ss,d) in enumerate(cuts):
    fr=round((sum(x[2] for x in cuts[:i+1]))*FPS)-N; N+=fr; o=f'{W}/i{i}.mp4'; run(f'ffmpeg -loglevel error -y -ss {ss} -i {W}/clips/{n}.mp4 -frames:v {fr} -c:v libx264 -preset veryfast -crf 11 -pix_fmt yuv420p {o}'); lst.append(o)
fr=round(ie*FPS)-N; run(f'ffmpeg -loglevel error -y -f lavfi -i color=c=black:s=1920x1080:r={FPS} -frames:v {fr} -c:v libx264 -preset veryfast -crf 11 -pix_fmt yuv420p {W}/i9.mp4'); lst+= [f'{W}/i9.mp4']+[f'{W}/clips/{a}.mp4' for a,b,c in shots]
open(W+'/all.txt','w').write(''.join(f"file '{x}'\n" for x in lst)); run(f'cd {W} && python3 {os.path.dirname(os.path.abspath(__file__))}/overlay.py {TJ} o.ass')
br=int((97.0*8e6)/end-165000) # bits/s for the video so the file stays under 100 MB
vf=f'ass={W}/o.ass'
if '--preview' in sys.argv: run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/all.txt -i {MIX} -vf {vf},scale=960:540 -c:v libx264 -preset veryfast -crf 25 -c:a aac -b:a 128k -shortest {OUT}'); sys.exit()
x=f'-c:v libx264 -preset medium -b:v {br} -maxrate {int(br*4)} -bufsize {int(br*8)} -pix_fmt yuv420p -g 96 -aq-mode 3 -passlogfile {W}/pass'
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/all.txt -vf {vf} -an {x} -pass 1 -f mp4 /dev/null')
run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/all.txt -i {MIX} -vf {vf} {x} -pass 2 -af "volume=2.8dB,alimiter=limit=0.84:level=false" -ar 44100 -c:a aac -b:a 160k -shortest -movflags +faststart {OUT}')
print(os.path.getsize(OUT)/1e6,'MB',br)
