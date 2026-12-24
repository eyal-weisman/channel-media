import numpy as np, sys, soundfile as sf, glob, os, subprocess
from kokoro_onnx import Kokoro
D=os.path.dirname(os.path.abspath(__file__))
if not os.path.exists(D+'/v.npz'):
    with open(D+'/v.npz','wb') as f: np.savez(f,**{os.path.basename(p)[:-4]:np.fromfile(p,'<f4').reshape(-1,1,256) for p in glob.glob(D+'/js/package/voices/[ab]*.bin')})
k=Kokoro(D+'/k.onnx',D+'/v.npz')
seg=[(0.35,3.5,"What if the Moon fell to Earth?"),(3.8,8.5,"At half its distance, the tides would already be eight times stronger."),(8.8,13.4,"Oceans pile up, and coastal cities go under."),(13.7,17.8,"But the Moon would never reach us in one piece."),(18.9,22.8,"Eighteen thousand kilometers out, Earth's gravity tears it apart."),(23.2,28.2,"The wreckage spreads into a ring. For a moment, we look like Saturn."),(28.6,32.6,"Then, the pieces begin to fall."),(33.0,35.9,"Relax. The real Moon is drifting away.")]
for v,lang in [('am_michael','en-us'),('bm_george','en-gb')]:
    tr=np.zeros(36*24000)
    for a,b,x in seg:
        sp=.92
        while True:
            y,sr=k.create(x,voice=v,speed=sp,lang=lang); y=np.asarray(y).squeeze(); nzr=np.where(abs(y)>.01)[0]; y=y[max(0,nzr[0]-200):nzr[-1]+1200]
            if len(y)/sr<=b-a or sp>1.2: break
            sp+=.04
        print(v,a,round(len(y)/sr,2),'/',round(b-a,2),'speed',round(sp,2)); i=int(a*sr); tr[i:i+len(y)]+=y[:len(tr)-i]
    sf.write(f'{D}/{v}.wav',tr/abs(tr).max()*.9,24000)
    subprocess.run(['ffmpeg','-loglevel','error','-y','-i','/home/claude/channel-media/shorts/short10_moon_falls.mp4','-i',f'{D}/{v}.wav','-filter_complex','[1:a]aresample=44100,highpass=f=70,acompressor=threshold=-20dB:ratio=3:attack=8:release=120:makeup=2,aformat=channel_layouts=stereo,asplit[v][k];[0:a]volume=0.55[m];[m][k]sidechaincompress=threshold=0.03:ratio=8:attack=30:release=350[d];[d][v]amix=inputs=2:normalize=0,loudnorm=I=-15:TP=-1.5[a]','-map','0:v','-map','[a]','-c:v','copy','-ar','44100','-c:a','aac','-b:a','160k',f'{D}/moon_voice_{v}.mp4'],check=True)
