"""narrate.py <kokoro dir> <out dir>: script.txt -> one wav per line + timing.json (Kokoro-82M, am_michael, 0.92)."""
import numpy as np, sys, os, json, soundfile as sf
from kokoro_onnx import Kokoro
K,O=sys.argv[1:3]; os.makedirs(O,exist_ok=True); D=os.path.dirname(os.path.abspath(__file__))
k=Kokoro(K+'/k.onnx',K+'/v.npz'); sec=None; i=0; T=[]
for x in open(D+'/script.txt',encoding='utf8'):
    x=x.strip()
    if x.startswith('#'): sec=x[2:]; i=0; continue
    if not x: continue
    fn=f'{O}/{sec}_{i:02d}.wav'
    if not os.path.exists(fn):
        y,sr=k.create(x,voice='am_michael',speed=.92,lang='en-us'); y=np.asarray(y).squeeze(); n=np.where(abs(y)>.01)[0]; sf.write(fn,y[max(0,n[0]-300):n[-1]+1800],sr)
    T.append(dict(sec=sec,i=i,dur=round(sf.info(fn).duration,2),text=x)); i+=1
json.dump(T,open(O+'/timing.json','w'),indent=0)
for s in dict.fromkeys(t['sec'] for t in T): print(s,round(sum(t['dur'] for t in T if t['sec']==s),1),[t['dur'] for t in T if t['sec']==s])
print('total',round(sum(t['dur'] for t in T),1),'words',sum(len(t['text'].split()) for t in T))
