import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["One tiny black hole could shred the entire Earth.","Three and a half hours earlier. It weighs as much as ten Suns, but it's only sixty kilometers wide.","Its tides are already tens of thousands of times stronger than the Moon's.","The seas surge over the land. The crust begins to crack.","Nine minutes left. The near side is now being pulled harder than Earth can hold on.","The planet is stretched into a stream of glowing rock.","The wreckage spirals in, heated to millions of degrees. And then, it's gone.","Relax. The closest one we know of is about sixteen hundred light years away."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.0 if i==0 else .95,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'bh{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
