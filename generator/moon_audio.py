"""Original sound design for the "Moon falls to Earth" Short.
moon_audio.py out.wav [secs=36] [seed=1]
Rising low drone + rumble as the Moon approaches, a deep crack at the Roche limit (t=18 s),
airy ring shimmer, then meteor whooshes and impact thumps (t>28.5 s)."""
import sys, numpy as np, wave
out = sys.argv[1]; secs = float(sys.argv[2]) if len(sys.argv) > 2 else 36; seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1
sr = 44100; n = int(secs * sr); t = np.arange(n) / sr; rng = np.random.default_rng(seed)

def lp(x, fc):  # one-pole low-pass
    a = np.exp(-2 * np.pi * fc / sr); y = np.empty_like(x); acc = 0.0
    from scipy.signal import lfilter
    return lfilter([1 - a], [1, -a], x)

def sstep(a, b, x):
    x = np.clip((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x)

approach = sstep(0, 18, t) ** 1.5
drone = (np.sin(2 * np.pi * 41 * t) + 0.6 * np.sin(2 * np.pi * 61.5 * t + np.sin(t * 0.7)) + 0.3 * np.sin(2 * np.pi * 82 * t)) * (0.15 + 0.5 * approach)
drone *= (1 - 0.6 * sstep(18, 20, t)) + 0.4 * sstep(28, 34, t)
rumble = lp(lp(rng.standard_normal(n), 90), 90) * 18 * (0.1 + 1.2 * approach) * (1 - 0.7 * sstep(18.5, 22, t)) + \
         lp(lp(rng.standard_normal(n), 120), 120) * 22 * sstep(28.5, 34, t)
# riser into the breakup
riser_f = 200 + 1800 * sstep(13, 18, t) ** 2
riser = lp(rng.standard_normal(n), 3000) * 0.08 * sstep(13, 18, t) * (t < 18)
# crack at 18 s: broadband burst + sub thump
dt = np.clip(t - 18, 0, None); on = (t >= 18)
crack = on * (rng.standard_normal(n) * np.exp(-dt * 6) * 0.9 + np.sin(2 * np.pi * (55 - 20 * np.minimum(dt, 1)) * dt) * np.exp(-dt * 1.5) * 1.4)
crack += on * lp(rng.standard_normal(n), 400) * np.exp(-dt * 0.8) * 2.0
# ring shimmer: soft high partials
shim = sum(np.sin(2 * np.pi * f * t + p) for f, p in [(523, 0), (659, 1), (784, 2), (1046, 3)]) * 0.02 * sstep(19, 23, t) * (1 - 0.6 * sstep(28, 32, t))
# meteors: whoosh + thump
met = np.zeros(n)
for _ in range(26):
    t0 = rng.uniform(28.5, secs - 0.8); i0 = int(t0 * sr); L = int(rng.uniform(0.5, 1.2) * sr); i1 = min(n, i0 + L)
    k = np.arange(i1 - i0) / L; env = np.sin(np.pi * k) ** 2
    w = lp(rng.standard_normal(i1 - i0), rng.uniform(800, 2500)) * env * rng.uniform(0.3, 0.7)
    met[i0:i1] += w
    j0 = i1; j1 = min(n, j0 + int(0.6 * sr)); tt = np.arange(j1 - j0) / sr
    met[j0:j1] += np.sin(2 * np.pi * (60 - 25 * tt) * tt) * np.exp(-tt * 7) * rng.uniform(0.6, 1.1)
mix = drone * 0.5 + rumble + riser + crack + shim + met * 0.8
mix *= sstep(0, 0.3, t) * (1 - sstep(secs - 1.2, secs, t))
mix = np.tanh(mix * 0.9) * 0.85
st = np.stack([mix, np.roll(mix, 30)], 1)
with wave.open(out, 'wb') as w:
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((st * 32767).astype('<i2').tobytes())
