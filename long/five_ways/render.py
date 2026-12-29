"""render.py <work dir> <timing.json>: renders every shot in 2 s pieces (skips finished ones), 1920x1080, 24 fps."""
import subprocess,sys,os,time
from timeline import build,FPS
W,TJ=sys.argv[1:3]; L,secs,shots,ie,end=build(TJ); os.makedirs(W+'/clips',exist_ok=True); only=sys.argv[3:]; t0=time.time()
for n,a,D in shots:
    if only and n not in only: continue
    N=round(D*FPS); out=f'{W}/clips/{n}.mp4'; tag=f'{D}'
    if os.path.exists(out) and open(out+'.txt').read()==tag: continue
    parts=[]
    for k in range(0,N,96):
        p=f'{W}/clips/{n}_{D}_{k}.mp4'; parts.append(p)
        if os.path.exists(p): continue
        r=subprocess.run(f'cd {W} && ./scenes {n} {D} {k} {k+96} | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1920x1080 -r {FPS} -i - -c:v libx264 -preset ultrafast -crf 11 -pix_fmt yuv420p {p}.t.mp4 && mv {p}.t.mp4 {p}',shell=True)
        if r.returncode: sys.exit('failed '+n)
    open(W+'/l.txt','w').write(''.join(f"file '{p}'\n" for p in parts)); subprocess.run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {W}/l.txt -c copy {out}',shell=True,check=True); open(out+'.txt','w').write(tag)
    [os.remove(p) for p in parts]; print(n,D,round(time.time()-t0),flush=True)
print('DONE',round(time.time()-t0),flush=True)
