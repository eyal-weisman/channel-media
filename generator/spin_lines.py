"""Narration for "Earth stops spinning": run in a folder with k.onnx and v.npz (see PIPELINE.md). Writes sp0..7.wav.
Facts: equator 1,674 km/h, oceans slosh on, one day = 365 days (Universe Today); air keeps moving (Space.com); record gust 408 km/h (WMO)."""
import numpy as np, soundfile as sf
from kokoro_onnx import Kokoro
k=Kokoro('k.onnx','v.npz')
L=["If Earth stopped spinning, the oceans wouldn't.",
   "Right now, at the equator, you're moving at about sixteen hundred and seventy kilometers an hour.",
   "Now, Earth stops. But the air doesn't.",
   "Winds four times faster than the strongest gust ever measured.",
   "Everything loose is blown away.",
   "And the oceans keep moving too, straight over the land.",
   "Then, one day lasts a whole year.",
   "Six months of daylight. Then, six months of night."]
for i,x in enumerate(L):
    y,sr=k.create(x,voice='am_michael',speed=1.05 if i in(0,1) else .97,lang='en-us'); y=np.asarray(y).squeeze(); z=np.where(abs(y)>.01)[0]; y=y[max(0,z[0]-200):z[-1]+1200]; sf.write(f'sp{i}.wav',y/abs(y).max()*.9,sr); print(i,round(len(y)/sr,2))
