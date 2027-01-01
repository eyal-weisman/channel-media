"""Shared timing for "What If Jupiter Replaced the Moon?" (short24). Video time t -> clip time ct.
Clip: scenes/jupiter_moon/muse_clip_v1.mp4 (Muse Video 2 by Eyal, 30 s, 720x1280, 24 fps, one shot)."""
import numpy as np
OPEN, REW = 2.0, 0.7            # cold open (wave crashing under Jupiter), rewind
CO0 = 17.6                      # clip time where the cold open starts
S0 = OPEN + REW                 # story starts
# story: compress the calm start, run the rest near 1x, speed through the soft dissolve into space (25-26.6 s)
SS = [0, 2.0, 9.0, 11.5, 18.5, 22.5, 23.3, 26.7]
CT = [0, 3.0, 11.5, 14.0, 21.0, 25.0, 26.6, 29.95]
END = S0 + SS[-1]               # 29.4: last clip frame
HOLD = 1.6                      # hold the final frame with a slow push-in
TOT = END + HOLD                # 31.0 s
def ctime(t):
    if t < OPEN: return CO0 + t
    if t < S0: return (CO0 + OPEN) * (1 - (t - OPEN) / REW) ** 1.5
    if t < END: return float(np.interp(t - S0, SS, CT))
    return 29.95
def story(ct):                  # inverse: clip time -> video time in the story
    return S0 + float(np.interp(ct, CT, SS))
