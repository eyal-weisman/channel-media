"""One continuous fall from two Muse clips: fall_comp.py clips_dir out.mp4 (24 fps, 1080x1920, includes cold open and rewind).
A = fall_full.mp4 (sea -> clouds -> space), B = fall_v2.mp4 (beach; Earth torn apart; into the black)."""
import sys, subprocess, numpy as np, cv2
D,OUT=sys.argv[1:3]; W,H=720,1280; FPS=24; OFF=4.3; END=26.4
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
def clip(n):
    c=cv2.VideoCapture(f'{D}/{n}.mp4'); f=[]
    while True:
        ok,i=c.read()
        if not ok: return f
        f.append(i)
A,B=clip('fall_full'),clip('fall_v2')
def at(f,t): x=np.clip(t*24,0,len(f)-1.001); i=int(x+1e-6); w=x-i; return f[i].astype(np.float32) if w<.04 else f[i].astype(np.float32)*(1-w)+f[i+1].astype(np.float32)*w
def aff(i,s,src,dst): return i if abs(s-1)<1e-4 and np.hypot(src[0]-dst[0],src[1]-dst[1])<.05 else cv2.warpAffine(i,np.float32([[s,0,dst[0]-s*src[0]],[0,s,dst[1]-s*src[1]]]),(W,H),flags=cv2.INTER_CUBIC,borderMode=cv2.BORDER_REFLECT)
def grade(i,ref,k):                                      # pull colours of i toward ref by k
    if k<=0: return i
    m,s=i.reshape(-1,3).mean(0),i.reshape(-1,3).std(0); j=(i-m)*(ref[1]/s)+ref[0]; return i*(1-k)+j*k
rb=at(B,9.4); REF=(rb.reshape(-1,3).mean(0),rb.reshape(-1,3).std(0)); HB,HA,HM=(.555*W,.215*H),(.50*W,.367*H),(.53*W,.275*H)
def story(s):
    o=None
    if s<4.0: o=at(B,s*1.15)
    elif s<9.1:
        o=at(B,4.6+s-4.0); k=ss(7.7,9.0,s); o=aff(o,1+.27*k,HB,(HB[0]+(HM[0]-HB[0])*k,HB[1]+(HM[1]-HB[1])*k))
    if 8.6<=s<11.25:
        k=1-ss(8.9,10.7,s); a=aff(at(A,14.4-(11.25-s)),1+.16*k,HA,(HA[0]+(HM[0]-HA[0])*k,HA[1]+(HM[1]-HA[1])*k)); a=grade(a,REF,.75*(1-ss(8.8,10.4,s))); w=ss(8.6,9.1,s); o=a if o is None else o*(1-w)+a*w
    if 11.25<=s<13.15: o=at(B,10.05+s-11.25)
    if 12.75<=s<18.45:
        b=at(B,13.35+s-12.75); w=ss(12.75,13.15,s); o=b if o is None else o*(1-w)+b*w
    if 18.45<=s<21.5: o=at(B,19.05+(s-18.45)*4.4/3.05)
    if s>=21.5: o=at(B,23.45+(s-21.5)*.72)
    if s>=18.45: o=aff(o,1+.16*ss(18.45,22,s),(W/2,.49*H),(W/2,.49*H))          # keep moving forward
    q=np.interp(s,[12.6,13.3,16,18],[0,1,.7,0])
    if q>0: o=aff(o,1.018,(W/2,H/2),(W/2+4.5*q*np.sin(s*37),H/2+4.5*q*np.cos(s*31)))
    return o
enc=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','24','-i','-','-vf','scale=1080:1920:flags=lanczos,unsharp=5:5:0.45:5:5:0','-c:v','libx264','-preset','ultrafast','-crf','10','-pix_fmt','yuv420p',OUT],stdin=subprocess.PIPE)
for f in range(int(round((OFF+END)*FPS))):
    v=f/FPS
    if v<3.8: o=story(13.2+v*.98)                              # the climax: Earth is torn apart
    elif v<OFF: o=story((OFF-v)/.5*12.4)                    # rewind
    else: o=story(v-OFF)
    enc.stdin.write((o.clip(0,255)+.5).clip(0,255).astype(np.uint8).tobytes())
enc.stdin.close(); enc.wait()
