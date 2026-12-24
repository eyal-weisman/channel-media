"""Narration for the zoom Short: run in a folder with k.onnx and v.npz (see PIPELINE.md). Writes zo0..9.wav."""
import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["From the biggest thing we know, to the smallest.","This wall of galaxies may be ten billion light-years long. If it's even real.","Our galaxy, the Milky Way.","One of the largest stars we know.","In front of it: our Sun.","And in front of the Sun: Earth.","Down to one grain of sand.","On it, a virus. Five thousand times smaller.","A single atom. Almost all empty space.","Deep in its center: a proton.","And inside, quarks. No one has ever managed to measure their size."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.05 if i==0 else .97,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'zo{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
