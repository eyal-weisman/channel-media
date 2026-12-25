"""Narration for "Earth stops spinning": run in a folder with k.onnx and v.npz (see PIPELINE.md). Writes sp0..6.wav."""
import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["If Earth stopped spinning, the ocean wouldn't.","At the equator, you're moving at almost seventeen hundred kilometers an hour. You just can't feel it.","Now, Earth stops. But the air keeps going.","The wind is about five times faster than any ever recorded.","And the oceans keep moving too, straight over the land.","After that, one day lasts a whole year. Six months of light, then six months of dark.","Relax. Nothing in nature can suddenly stop it. Our days only grow by about two milliseconds every century."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.03 if i==0 else .98,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'sp{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
