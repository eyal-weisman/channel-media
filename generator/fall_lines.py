"""Narration for "fall into a black hole": run in a folder with k.onnx and v.npz (see PIPELINE.md). Writes fa0..5.wav."""
import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["Inside this black hole, you'd last twelve point eight seconds.","It weighs as much as four million Suns, like the giant at the center of our galaxy.","Its gravity lifts the sea. Then the sand. Then you.","Now time slows down. To anyone watching from far away, you seem to freeze right here.","You cross the edge at almost the speed of light. Nothing comes back from here.","Twelve point eight seconds later, you're a thread of atoms."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.04 if i in(0,5) else .97,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'fa{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
