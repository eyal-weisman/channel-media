"""Picture for "Earth stops spinning": spin_comp.py clip.mp4 out.mp4 (1080x1920, 24 fps).
One unbroken clip by Eyal (scenes/spin_clip/spin_v3.mp4, 30 s). Video time t -> clip time ct via ctime(); shared with spin_text.py and spin_audio.py."""
import sys, subprocess, numpy as np, cv2
OPEN, REW, TOT = 3.4, .5, 31.4                       # cold open, rewind, total length
def ctime(t):
    t = np.asarray(t, float)
    s = t - OPEN - REW
    story = np.interp(s, [0, 6.2, 20.2, 24.0, 27.5], [0, 8, 22, 27, 29.95])
    return np.where(t < OPEN, 17.0 + t, np.where(t < OPEN + REW, 20.4 * np.clip(1 - (t - OPEN) / REW, 0, 1) ** 1.6, story))
if __name__ == '__main__':
    SRC, OUT = sys.argv[1:3]; c = cv2.VideoCapture(SRC); F = []
    while True:
        ok, i = c.read()
        if not ok: break
        F.append(i)
    H0, W0 = F[0].shape[:2]
    y = np.arange(H0)[:, None, None] / H0 * 1920          # soft dark band behind the captions (y 190-450 in 1920 px)
    SHADE = (1 - .38 * np.clip(np.minimum((y - 40) / 150, (720 - y) / 270), 0, 1)).astype(np.float32)
    def at(ct):
        x = np.clip(ct * 24, 0, len(F) - 1.001); i = int(x); w = x - i
        return F[i].astype(np.float32) * (1 - w) + F[i + 1].astype(np.float32) * w
    enc = subprocess.Popen(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'bgr24', '-s', f'{W0}x{H0}', '-r', '24', '-i', '-',
                            '-vf', 'scale=1080:1920:flags=lanczos,unsharp=5:5:0.4:5:5:0', '-c:v', 'libx264', '-preset', 'ultrafast', '-crf', '10', '-pix_fmt', 'yuv420p', OUT], stdin=subprocess.PIPE)
    for f in range(int(round(TOT * 24))):
        t = f / 24; ct = float(ctime(t))
        if OPEN <= t < OPEN + REW:                                      # rewind: blend 3 samples for motion blur
            o = sum(at(float(ctime(t + d))) for d in (-.014, 0, .014)) / 3
        else:
            o = at(ct)
        o = o * SHADE
        enc.stdin.write(np.clip(o + .5, 0, 255).astype(np.uint8).tobytes())
    enc.stdin.close(); enc.wait()
