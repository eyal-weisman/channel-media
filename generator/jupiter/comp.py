"""comp.py clip.mp4 out_video.mp4 [step]: picture + captions + counter for short24 (1080x1920, 24 fps, no audio)."""
import sys, os, subprocess, numpy as np, cv2
from PIL import Image, ImageDraw, ImageFont
from timing import *
SRC, OUT = sys.argv[1:3]; STEP = int(sys.argv[3]) if len(sys.argv) > 3 else 1
B = '/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'
B = B if os.path.exists(B) else '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
CAPS = [(0, OPEN, "What if Jupiter replaced the Moon?", "The oceans would rise to meet it"),
        (2.9, 4.6, "One normal evening", "The Moon: half a degree wide"),
        (4.9, 8.6, "Now swap it for Jupiter", "318 times Earth's mass"),
        (8.9, 11.6, "40 times wider than the Moon", "like a dinner plate at arm's length"),
        (11.9, 14.6, "Night almost turns to day", "thousands of times brighter than the Moon"),
        (14.9, 19.6, "It pulls the oceans toward it", "about 26,000 times harder than the Moon"),
        (20.0, 23.0, "The crust cracks open", "like Jupiter's volcanic moon Io"),
        (23.3, 25.2, "Io is the most volcanic world", "in the Solar System"),
        (25.6, 28.8, "Earth would circle Jupiter", "once every 1.5 days"),
        (29.0, TOT, "Earth: just another", "moon of Jupiter")]
FN = {}
def font(s): return FN.setdefault(s, ImageFont.truetype(B, s))
def fit(t, s, w=960): l = font(s).getlength(t); return s if l <= w else int(s * w / l)
def text(d, t, y, s, c, a, b):
    f = font(s); d.text(((1080 - f.getlength(t)) / 2, y), t, font=f, fill=(*c, int(255 * a)), stroke_width=b, stroke_fill=(0, 0, 0, int(215 * a)))
ss = lambda a, b, x: (lambda q: q * q * (3 - 2 * q))(min(1, max(0, (x - a) / (b - a))))
def overlay(t):
    im = Image.new('RGBA', (1080, 1920), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    for a, b, l1, l2 in CAPS:
        if a <= t <= b:
            al = min(1, (t - a) / .2 if a > 0 else 1, (b - t) / .2 if b < TOT else 1)
            text(d, l1, 132, fit(l1, 74), (255, 255, 255), al, 5); text(d, l2, 224, fit(l2, 50), (255, 212, 128), al, 4)
    cnt = None
    if 2.9 <= t < 11.7: cnt = f'Size in the sky: {0.52 + (21.1 - 0.52) * ss(story(3.5), story(10.5), t):.1f}°'
    elif 14.9 <= t < 20.0:
        k = 1 + 25839 * ss(15.2, 19.4, t) ** 2; cnt = f'Pull on the oceans: ×{k:,.0f}'
    elif t >= 25.6: cnt = 'One orbit: 1.5 days'
    if cnt:
        a0 = [x for x in (2.9, 14.9, 25.6) if x <= t][-1]; al = min(1, (t - a0) / .25)
        text(d, cnt, 1600, 50, (255, 255, 255), .96 * al, 4)
    text(d, 'Illustration. Not to scale', 1676, 28, (255, 255, 255), .7, 2)
    return np.asarray(im, np.float32)
c = cv2.VideoCapture(SRC); F = []
while True:
    ok, i = c.read()
    if not ok: break
    F.append(cv2.resize(i, (1080, 1920), interpolation=cv2.INTER_LANCZOS4))
N = len(F)
y = np.arange(1920, dtype=np.float32)[:, None, None]
SHADE = 1 - .42 * np.clip(np.minimum((y - 60) / 90, (400 - y) / 110), 0, 1)       # soft band behind captions
SHADE2 = 1 - .30 * np.clip(np.minimum((y - 1560) / 50, (1740 - y) / 50), 0, 1)     # and behind the counter
def at(ct):
    x = min(max(ct * 24, 0), N - 1.001); i = int(x); w = x - i
    return F[i].astype(np.float32) * (1 - w) + F[i + 1].astype(np.float32) * w
enc = subprocess.Popen(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'bgr24', '-s', '1080x1920', '-r', str(24 / STEP), '-i', '-',
                        '-vf', 'unsharp=5:5:0.35:5:5:0', '-c:v', 'libx264', '-preset', 'medium', '-crf', '16', '-pix_fmt', 'yuv420p', OUT], stdin=subprocess.PIPE)
for f in range(0, int(round(TOT * 24)), STEP):
    t = f / 24; ct = ctime(t)
    if OPEN <= t < S0: o = sum(at(ctime(t + dt)) for dt in (-.012, -.004, .004, .012)) / 4      # rewind with motion blur
    else: o = at(ct)
    if t >= END:                                                                              # hold: slow push-in on the last frame
        z = 1 + .035 * ss(END, TOT, t); M = cv2.getRotationMatrix2D((540, 960), 0, z); o = cv2.warpAffine(o, M, (1080, 1920), flags=cv2.INTER_CUBIC)
    if t < .15: o *= .4 + 4 * t                                                               # quick fade-in from the first frame
    o = o * SHADE * SHADE2
    ov = overlay(t); a = ov[..., 3:] / 255
    o = o * (1 - a) + ov[..., 2::-1] * a
    enc.stdin.write(np.clip(o + .5, 0, 255).astype(np.uint8).tobytes())
enc.stdin.close(); enc.wait()
