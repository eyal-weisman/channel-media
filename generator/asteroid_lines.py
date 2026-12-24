"""Narration for the asteroid Short: run in a folder with k.onnx and v.npz (see PIPELINE.md, Narration). Writes as0..7.wav."""
import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["A rock this big wiped out the dinosaurs.","Five hours earlier. A ten kilometer asteroid passes the Moon. It covers twenty kilometers every second.","At that speed, it crosses our whole atmosphere in about five seconds.","It slams into the ocean, and opens a crater more than a hundred and fifty kilometers wide.","Molten rock is blasted into space, and falls back all over the planet.","Then, dust blocks the Sun. Plants could stop growing for almost two years.","Last time, three out of four species disappeared.","Relax. We have found about ninety five percent of the big ones. None is expected to hit us for a thousand years."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.0 if i==0 else .97,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'as{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
