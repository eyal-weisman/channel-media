"""Original score for short24 (Jupiter replaces the Moon): score.py out.wav. New palette, not used before:
bowed string ensemble (ostinato), wordless choir (vowel formants), low tubular bells, plucked harp, timpani. E minor, 31 s, tonal only."""
import sys, wave, numpy as np
from scipy.signal import butter, sosfilt, fftconvolve, lfilter
sys.path.insert(0, '.'); from timing import TOT
out = sys.argv[1]; sr = 44100; n = int(TOT * sr); dry = np.zeros((n, 2)); wet = np.zeros((n, 2)); R = np.random.default_rng(24)
hz = lambda m: 440 * 2 ** ((m - 69) / 12); Q = lambda d: np.arange(int(d * sr)) / sr
sm = lambda a, b, x: (lambda q: q * q * (3 - 2 * q))(np.clip((x - a) / (b - a), 0, 1))
def put(b, t, y, p=0., g=1.):
    i = int(max(0, t) * sr); y = y[:max(0, n - i)]; b[i:i + len(y), 0] += y * g * np.cos((p + 1) * np.pi / 4); b[i:i + len(y), 1] += y * g * np.sin((p + 1) * np.pi / 4)
bp = lambda y, lo, hi: sosfilt(butter(2, [lo, hi], 'band', fs=sr, output='sos'), y)
lp = lambda y, f: sosfilt(butter(2, f, 'low', fs=sr, output='sos'), y)
def env(q, a, r, d): return sm(0, a, q) * (1 - sm(d - r, d, q))
def strings(m, d, a=.4, r=.6, bright=3000):     # detuned saw ensemble with vibrato
    q = Q(d); y = 0
    for dt in (-.004, -.0015, .0012, .0037):
        f = hz(m) * (1 + dt) * (1 + .004 * np.sin(2 * np.pi * (5.1 + 7 * dt) * q + 40 * dt)); ph = np.cumsum(f) / sr
        y = y + (2 * (ph % 1) - 1)
    return lp(y / 4, bright) * env(q, a, r, d)
def choir(m, d, vowel='a', a=1.2, r=1.2):       # buzz source through vowel formants
    F = {'a': (730, 1090, 2440), 'o': (570, 840, 2410), 'u': (300, 870, 2240)}[vowel]; q = Q(d); y = 0
    for dt in (-.006, 0, .005):
        f = hz(m) * (1 + dt) * (1 + .005 * np.sin(2 * np.pi * 4.6 * q + dt * 99)); ph = np.cumsum(f) / sr
        y = y + sum(np.sin(2 * np.pi * k * ph) / k for k in range(1, 30) if k * hz(m) < 6000)
    y = sum(bp(y, fr * .85, fr * 1.15) * g for fr, g in zip(F, (1, .6, .25)))
    return y * env(q, a, r, d)
def bell(m, d=6.):                              # tubular bell partials
    q = Q(d); f = hz(m); rat = (1, 2.76, 5.40, 8.93, 13.34, .5); dec = (.5, .9, 1.6, 2.4, 3.2, .35)
    return sum(np.sin(2 * np.pi * f * r * q + k) * np.exp(-q * e) / (1 + .6 * k) for k, (r, e) in enumerate(zip(rat, dec))) * (1 - np.exp(-q * 2000))
def harp(m, d=2.5):                             # Karplus-Strong pluck
    N = int(sr / hz(m)); buf = R.uniform(-1, 1, N); y = np.zeros(int(d * sr)); y[:N] = buf
    for i in range(N, len(y)): y[i] = .996 * .5 * (y[i - N] + y[i - N - 1])
    return lp(y, 5000) * (1 - np.exp(-Q(d) * 300))
def timp(m=40, d=2.2, g=1.):
    q = Q(d); f = hz(m); ph = 2 * np.pi * (f * q + f * .04 * (1 - np.exp(-q * 30)))
    return g * (np.sin(ph) * np.exp(-q * 2.2) + .5 * np.sin(1.5 * ph) * np.exp(-q * 3.5) + .3 * np.sin(1.98 * ph) * np.exp(-q * 5)) * (1 - np.exp(-q * 350)) * (1 - sm(d * .6, d, q))
def sub(m, d, a=.3): q = Q(d); return (np.sin(2 * np.pi * hz(m) * q) + .3 * np.sin(4 * np.pi * hz(m) * q)) * env(q, a, .5, d)
# 0-2.0 cold open: full choir + strings on a dark chord, timpani, sub
for m in (40, 47, 52, 55, 59): put(wet, 0, strings(m, 2.1, .02, .3), (m - 50) / 20, .11)
for m, v in ((64, 'a'), (67, 'a'), (71, 'o')): put(wet, 0, choir(m, 2.1, v, .05, .3), (m - 67) / 8, .05)
put(dry, 0.02, timp(28, 2.0), 0, .9); put(dry, 0, sub(28, 2.0, .01), 0, .45); put(dry, .95, timp(35, 1.1), 0, .5)
# 2.0-2.7 rewind: rising string glissando into silence
q = Q(.7); f = hz(40) * 2 ** (3 * (q / .7) ** 2); ph = np.cumsum(f) / sr; y = lp(2 * (ph % 1) - 1, 2500) * sm(0, .1, q) * (1 - sm(.62, .7, q)); put(wet, 2.0, y, 0, .14)
# 2.7-5 calm: harp arpeggio in E minor, soft high strings
for i, m in enumerate((64, 67, 71, 76, 71, 67, 64, 71, 74, 79)): put(wet, 2.75 + i * .24, harp(m), .4 * np.sin(i), .26)
put(wet, 2.8, strings(83, 2.6, .8, .8, 6000), .3, .035); put(wet, 2.8, strings(76, 2.6, .8, .8, 5000), -.3, .032)
# 5-11.7 Jupiter rises: bell tolls, choir grows, low strings
for t, m in ((5.0, 40), (7.4, 40), (9.7, 43)): put(wet, t, bell(m + 24), 0, .10); put(dry, t, timp(m - 12, 1.6), 0, .28)
for m, v, a in ((52, 'u', 5.0), (59, 'u', 6.2), (64, 'o', 7.6), (67, 'o', 8.6)): put(wet, a, choir(m, 11.8 - a, v, 2.0, .4), (m - 60) / 12, .035)
put(wet, 5.0, strings(40, 6.9, 2.5, .4, 900), 0, .09); put(wet, 5.0, strings(47, 6.9, 3.0, .4, 1200), .2, .06)
# 11.7-14.7 awe: C major over E (Em/C), wide and still
for m, v in ((48, 'u'), (55, 'o'), (64, 'a'), (67, 'a'), (72, 'o'), (76, 'a')): put(wet, 11.7, choir(m, 3.3, v, .6, .6), (m - 62) / 14, .04)
put(wet, 11.7, strings(36, 3.3, .5, .6, 800), 0, .10); put(wet, 11.75, bell(64, 5), .2, .08)
for i, m in enumerate((72, 76, 79, 84)): put(wet, 11.9 + i * .3, harp(m, 2), -.4 + .25 * i, .12)
# 14.9-19.7 tide: string ostinato accelerating, crescendo, timpani roll
t = 14.9; k = 0
while t < 19.65:
    x = (t - 14.9) / 4.8; d = .25 - .13 * x; m = (40, 40, 47, 40, 43, 40, 47, 48)[k % 8]
    put(dry, t, strings(m, d * 1.05, .02, .06, 1500 + 2500 * x), -.2, .17 + .12 * x); put(dry, t, strings(m + 12, d * 1.05, .02, .06, 2000 + 3000 * x), .2, .08 + .07 * x)
    t += d; k += 1
for m in (52, 55, 59, 64): put(wet, 14.9, strings(m, 4.8, 4.0, .05, 4000), (m - 57) / 12, .07)
put(wet, 16.0, choir(64, 3.7, 'a', 3.5, .05), 0, .05); put(wet, 16.0, choir(71, 3.7, 'a', 3.5, .05), .3, .04)
for i in range(60): tt = 17.2 + 2.45 * (i / 60) ** .8; put(dry, tt, timp(28, .45, .10 + .25 * i / 60), .3 * np.sin(i), 1)
put(dry, 19.7, timp(28, 2.5), 0, 1.0); put(dry, 19.7, sub(28, 2.6, .01), 0, .5)
# 20-25 the crust cracks: low cello/bass ostinato in 5/8 feel, timpani pulses, high string stabs with the lightning
t = 20.0; k = 0
while t < 25.1:
    m = (28, 28, 35, 28, 31)[k % 5]; put(dry, t, strings(m + 12, .2, .02, .06, 900), -.1, .2); put(dry, t, strings(m, .2, .02, .06, 500), .1, .16)
    if k % 5 == 0: put(dry, t, timp(28, 1.2), 0, .5)
    t += .2; k += 1
for m in (52, 55, 58): put(wet, 20.0, strings(m, 5.3, 1.0, .3, 2500), (m - 55) / 8, .06)   # diminished: E G Bb
for t in (20.8, 22.2, 23.6, 24.6): put(wet, t, strings(88, .5, .02, .35, 7000), .5, .03); put(wet, t, strings(82, .5, .02, .35, 7000), -.5, .03)
put(wet, 20.0, choir(58, 5.2, 'o', 1.5, .5), 0, .04)
# 25.2-31 space: drop to sparse, bell toll, held dark chord, choir, fade
put(wet, 25.2, strings(40, 1.0, .7, .05, 3000), 0, .1); put(dry, 26.0, timp(28, 2.5), 0, .6); put(wet, 26.0, bell(52, 6), 0, .13)
for m, v in ((40, 'u'), (47, 'u'), (52, 'o'), (55, 'o'), (60, 'a')): put(wet, 26.0, choir(m, TOT - 26.0, v, 1.0, 2.5), (m - 50) / 14, .045)
put(wet, 26.0, strings(28, TOT - 26.0, 1.0, 2.5, 600), 0, .12); put(wet, 29.0, bell(64, 3), .3, .06)
# mix: hall reverb on wet, gentle limiting
m = int(3.2 * sr); ir = R.standard_normal((m, 2)) * np.exp(-np.arange(m) / sr * 1.6)[:, None]; ir = sosfilt(butter(1, [180, 6500], 'band', fs=sr, output='sos'), ir, axis=0); ir /= np.sqrt((ir ** 2).sum(0))
r = np.stack([fftconvolve(wet[:, c], ir[:, c])[:n] for c in (0, 1)], 1)
x = dry + wet * .75 + r * .85
e = int(.9 * sr); x[-e:] *= np.linspace(1, 0, e)[:, None] ** 1.5
x /= np.percentile(abs(x), 99.8); x = np.tanh(x * 1.1); x *= .78 / abs(x).max()
with wave.open(out, 'wb') as o: o.setnchannels(2); o.setsampwidth(2); o.setframerate(sr); o.writeframes((x * 32767).astype('<i2').tobytes())
