"""Original sound design for "What if the Sun became a black hole?": sunbh_audio.py out.wav [total=37] [seed=1]
Story time: Sun roar -> collapse (1.8-3.0) -> boom + hum -> pan whoosh (5.8-8.2) -> ride with the last light, ticks speed up
-> lights out at 16.9 (hit, then near silence) -> cold drone -> ice cracks and wind build to the end (34.1, loops to the cold open)."""
import sys, wave, numpy as np
from scipy.signal import butter, sosfilt
out = sys.argv[1]; total = float(sys.argv[2]) if len(sys.argv) > 2 else 37; rng = np.random.default_rng(int(sys.argv[3]) if len(sys.argv) > 3 else 1)
sr = 44100; secs = 34.1; n = int(secs * sr); t = np.arange(n) / sr
ss = lambda a, b, x: (lambda q: q * q * (3 - 2 * q))(np.clip((x - a) / (b - a), 0, 1))
def nz(lo, hi, m=None):
    y = sosfilt(butter(2, [lo, hi], 'band', fs=sr, output='sos'), rng.standard_normal(n if m is None else m)); return y / y.std()
TD = 16.9
def ch():
    pre = (t < 3.0)
    roar = nz(35, 320) * .30 * (1 + .25 * np.sin(t * 1.7 + rng.uniform(0, 6))) * (1 - ss(2.6, 3.0, t)) * (1 + 1.2 * ss(1.8, 2.9, t))
    roar += nz(300, 1800) * .06 * (1 - ss(2.6, 3.0, t))
    c = np.clip((t - 1.8) / 1.2, 0, 1); fr = 420 * (1 - c) ** 2 + 40
    implode = np.sin(2 * np.pi * np.cumsum(fr) / sr) * .22 * ss(1.8, 2.4, t) * pre + nz(1500, 9000) * .14 * c ** 3 * pre
    q = np.clip(t - 3.0, 0, None); post = t >= 3.0
    boom = post * (np.sin(2 * np.pi * (34 * q + 26 * (1 - np.exp(-q * 2.5)) / 2.5)) * np.exp(-q * .8) * 1.2 + nz(25, 220) * np.exp(-q * 1.0) * .7 + nz(500, 6000) * np.exp(-q * 6) * .45)
    hum = post * (1 - ss(TD - .1, TD, t)) * sum(a * np.sin(2 * np.pi * f * t + rng.uniform(0, 6) + .5 * np.sin(t * w)) for f, a, w in [(36.7, .20, .21), (55.0, .14, .17), (110.3, .05, .33), (733, .012, .9), (1101, .008, 1.3)]) * ss(3.2, 5, t)
    whoosh = nz(250, 4000) * .30 * np.sin(np.pi * np.clip((t - 5.8) / 2.4, 0, 1)) ** 1.5
    ride = (nz(2000, 7000) * .05 + sum(a * np.sin(2 * np.pi * f * t + rng.uniform(0, 6)) for f, a in [(220, .05), (329.6, .04), (440, .03), (659, .02)])) * ss(7.5, 10, t) * (1 - ss(TD - .05, TD, t))
    gl = np.clip((t - 13.0) / (TD - 13.0), 0, 1); riser = (np.sin(2 * np.pi * np.cumsum(180 + 900 * gl ** 2) / sr) * .06 + nz(800, 6000) * .12 * gl ** 2) * (t < TD) * ss(13, 14, t)
    # ticks of the light counter: rate follows its speed
    u = np.clip((t - 3.0) / 13.8, 0, 1); cnt = 499 * (1 - (1 - u) ** 2); ticks = np.zeros(n); idx = np.nonzero(np.diff(np.floor(cnt / 8)) > 0)[0]
    for i in idx:
        m = min(n - i, 900); ticks[i:i + m] += np.sin(2 * np.pi * 2600 * np.arange(m) / sr) * np.exp(-np.arange(m) / 90)
    ticks *= .10 * (t < TD) * ss(4, 6, t)
    qd = np.clip(t - TD, 0, None); dk = t >= TD
    hit = dk * (np.sin(2 * np.pi * (30 * qd + 40 * (1 - np.exp(-qd * 4)) / 4)) * np.exp(-qd * .6) * 1.1 + nz(20, 160) * np.exp(-qd * .9) * .5 + nz(1000, 8000) * np.exp(-qd * 12) * .3)
    cold = dk * ss(TD + .8, TD + 4, t) * sum(a * np.sin(2 * np.pi * f * t + rng.uniform(0, 6) + .3 * np.sin(t * w)) for f, a, w in [(41.2, .16, .13), (61.7, .10, .19), (82.4, .06, .23), (123.5, .03, .31)]) * (1 + .8 * ss(24, 34, t))
    wind = nz(150, 1400) * (.03 + .16 * ss(23, 34, t)) * (.6 + .4 * np.sin(t * .9 + rng.uniform(0, 6)) ** 2) * dk * ss(TD + .5, TD + 3, t)
    env = np.interp(t, np.arange(0, secs, .015), rng.random(int(np.ceil(secs / .015))) ** 30)
    crack = (nz(1800, 7000) * .9 + nz(300, 1200) * .5) * env * ss(23.6, 27, t) * (1 + 1.5 * ss(28, 34, t)) * .5
    pulse = dk * ss(26, 30, t) * np.sin(2 * np.pi * 32 * t) * np.exp(-((t - TD) % 2.2) * 2.2) * .35
    return roar + implode + boom + hum + whoosh + ride + riser + ticks + hit + cold + wind + crack + pulse
main = np.stack([ch(), ch()], 1); main = np.tanh(main * .75)
a, b = int(16.4 * sr), int(18.6 * sr); cold = main[a:b].copy(); f = int(.02 * sr); cold[:f] *= np.linspace(0, 1, f)[:, None]
m = int(.7 * sr); k = np.arange(m) / m; rw = cold[::-1][:m] * .35 * (1 - k)[:, None]
sw = np.sin(2 * np.pi * np.cumsum(1400 * (1 - k) ** 2 + 90) / sr) * .10 + nz(500, 6000, m) * .20 * np.sin(np.pi * k) ** .7; rw = rw + sw[:, None]
x = np.concatenate([cold, rw, main])[:int(total * sr)]
q = int(.04 * sr); x[-q:] *= np.linspace(1, 0, q)[:, None]; x *= .85 / abs(x).max()
with wave.open(out, 'wb') as w: w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x * 32767).astype('<i2').tobytes())
