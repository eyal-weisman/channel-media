// Asteroid Short, code-made scenes (1080x1920, 30 fps, raw RGB24 to stdout): asteroid <scene a|b|c> <seconds>
// a = asteroid passes the Moon and closes in on Earth; b = dust spreads over Earth; c = calm Earth.
#include "space.h"
#define RW 2048
#define RH 1024
static float rad_[RH][RW], alb_[RH][RW]; static Tex day, night_, cld, moon_, spc;
static void rock(void) { float cr[70][5]; uint32_t s = 5; for (int i = 0; i < 70; i++) { float z = frand(&s) * 2 - 1, l = frand(&s) * 2 * PI, q = sqrtf(1 - z * z); cr[i][0] = q * cosf(l); cr[i][1] = z; cr[i][2] = q * sinf(l); cr[i][3] = .06f + .34f * powf(frand(&s), 3.2f); cr[i][4] = .5f + .5f * frand(&s); }
  #pragma omp parallel for
  for (int y = 0; y < RH; y++) for (int x = 0; x < RW; x++) { float la = (.5f - (y + .5f) / RH) * PI, lo = (x + .5f) / RW * 2 * PI, X = cosf(la) * cosf(lo), Y = sinf(la), Z = cosf(la) * sinf(lo);
    float r = .74f + .52f * fbm(X * 1.25f + 3, Y * 1.25f + 7, Z * 1.25f + 1, 3) + .16f * (fbm(X * 4 + 9, Y * 4, Z * 4, 4) - .47f), rid = fabsf(fbm(X * 3 + 20, Y * 3, Z * 3, 5) - .47f); r -= .10f * sstep(.10f, 0, rid);
    for (int i = 0; i < 70; i++) { float d = acosf(clampf(X * cr[i][0] + Y * cr[i][1] + Z * cr[i][2], -1, 1)) / cr[i][3]; if (d < 1.5f) { float b = d < 1 ? (d * d - 1) * .34f : 0, rim = .10f * expf(-(d - 1) * (d - 1) * 30); r += cr[i][3] * cr[i][4] * (b + rim); } }
    r += .055f * (fbm(X * 17, Y * 17 + 4, Z * 17, 5) - .47f) + .02f * (fbm(X * 60, Y * 60, Z * 60 + 2, 3) - .43f); rad_[y][x] = r; alb_[y][x] = .55f + .9f * fbm(X * 7 + 2, Y * 7, Z * 7, 6); } }
static float rs(const float m[RH][RW], float X, float Y, float Z) { float l = sqrtf(X * X + Y * Y + Z * Z) + 1e-6f, v = (.5f - asinf(clampf(Y / l, -1, 1)) / PI) * RH - .5f, u = atan2f(Z, X) / (2 * PI); u -= floorf(u); u = u * RW - .5f; if (u < 0) u += RW; v = clampf(v, 0, RH - 1.01f); int x = u, y = v; float a = u - x, b = v - y; int x1 = (x + 1) % RW; x %= RW; return (m[y][x] * (1 - a) + m[y][x1] * a) * (1 - b) + (m[y + 1][x] * (1 - a) + m[y + 1][x1] * a) * b; }
static float LX = -.70f, LY = -.30f, LZ = .45f;
static void stars(float dx, float dy, float dim) { uint32_t s = 77; for (int i = 0; i < 1500; i++) { float x = frand(&s) * 1300 - 110 + dx, y = frand(&s) * 2100 - 90 + dy, m = .05f + 1.3f * powf(frand(&s), 14), t = frand(&s); m *= dim; splat(x, y, .75f + .5f * (m > .6f), m * (.8f + .4f * t), m * .95f, m * (1.25f - .5f * t)); } }
static float fb(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
// globe: dust 0..1 spreads from an impact point
static void globe(float cx, float cy, float R, float rot, float t, float dust, float fire, float sun) { const float ct = cosf(.35f), st = sinf(.35f);
  #pragma omp parallel for schedule(dynamic, 16)
  for (int y = (int)fmaxf(0, cy - R * 1.15f); y < (int)fminf(H, cy + R * 1.15f); y++) for (int x = (int)fmaxf(0, cx - R * 1.15f); x < (int)fminf(W, cx + R * 1.15f); x++) { float dx = (x + .5f - cx) / R, dy = (y + .5f - cy) / R, r2 = dx * dx + dy * dy, rr = sqrtf(r2);
    float hz[3] = {.10f + .16f * dust, .30f * (1 - .55f * dust), .80f * (1 - .85f * dust)};
    if (r2 < 1) { float z = sqrtf(1 - r2), qx = dx * ct + dy * st, qy = -dx * st + dy * ct, la = asinf(clampf(-qy, -1, 1)), lo = atan2f(qx, z), U = lo / (2 * PI) + rot, V = .5f - la / PI, dc[3], nc[3], cl, sp, c[3]; samp(&day, U, V, dc); samp(&night_, U, V, nc); samp(&cld, U + t * .0008f, V, &cl); samp(&spc, U, V, &sp);
      float gx = cosf(la) * sinf(U * 2 * PI), gz = cosf(la) * cosf(U * 2 * PI), gy = sinf(la), ndl = dx * LX + dy * LY + z * LZ, lam = clampf(ndl * .92f + .08f, 0, 1); lam *= 1.3f - .3f * lam; lam *= sun; cl = clampf(cl * .92f, 0, 1);
      float h = sp * powf(clampf(ndl * .5f + z * .5f, 0, 1), 60) * .5f * (1 - cl) * sun; for (int k = 0; k < 3; k++) c[k] = (dc[k] * (1 - cl) + .60f * cl) * lam * 1.9f + h;
      float li = sstep(.05f, .22f, nc[0]) * .9f * sstep(.1f, -.15f, ndl) * (1 - .85f * cl) * (1 - dust); c[0] += li; c[1] += li * .7f; c[2] += li * .35f;
      if (dust > 0) { float px = -.30f, py = -.12f, pz = sqrtf(1 - px * px - py * py), an = acosf(clampf(dx * px + dy * py + z * pz, -1, 1)), wx = fb(gx * 2.6f, gy * 2.6f + t * .03f, gz * 2.6f, 4, .55f), n = fb(gx * 3.2f + wx * 2.2f, gy * 6.5f + wx * 1.4f, gz * 3.2f + t * .05f, 7, .60f), front = dust * 4.1f - an - (n - .5f) * 2.6f, d = sstep(-.10f, .95f, front) * (.80f + .20f * sstep(.3f, .6f, n)), n2 = fb(gx * 9 + wx * 3, gy * 14, gz * 9 + t * .08f, 6, .62f);
        float gl = fire * sstep(.56f, .68f, fb(gx * 26 + 30, gy * 26, gz * 26, 6, .66f)) * sstep(.45f, .6f, fb(gx * 3 + 5, gy * 3, gz * 3, 3, .5f)) * (1 - sp) * (.6f + .5f * vnoise(gx * 40, gy * 40, t * 3)); c[0] += gl * 1.1f * (1 - .7f * d); c[1] += gl * .30f * (1 - .8f * d); c[2] += gl * .03f;
        float b = (.04f + 1.25f * powf(n2, 2.6f) + .30f * sstep(.40f, .66f, n)) * (lam * 1.15f + .004f); float ds[3] = {b * .98f, b * .66f, b * .42f}; for (int k = 0; k < 3; k++) c[k] = c[k] * (1 - d * .97f) + ds[k] * d; c[0] += gl * d * .25f; c[1] += gl * d * .05f; }
      float rim = powf(1 - z, 2.6f) * powf(clampf(ndl + .15f, 0, 1), 1.2f) * sun, cov = clampf((1 - rr) * R * .9f, 0, 1); for (int k = 0; k < 3; k++) { c[k] += rim * hz[k]; img[y][x][k] = img[y][x][k] * (1 - cov) + c[k] * cov; } }
    if (rr > .99f && rr < 1.15f) { float g = expf(-(rr - .985f) / .022f) * powf(clampf((dx * LX + dy * LY) / rr * 1.1f + .14f, 0, 1), 1.2f) * sun; for (int k = 0; k < 3; k++) img[y][x][k] += g * hz[k]; } } }
static void moonb(float cx, float cy, float R, float rot) {
  #pragma omp parallel for schedule(dynamic, 16)
  for (int y = (int)fmaxf(0, cy - R - 1); y < (int)fminf(H, cy + R + 1); y++) for (int x = (int)fmaxf(0, cx - R - 1); x < (int)fminf(W, cx + R + 1); x++) { float dx = (x + .5f - cx) / R, dy = (y + .5f - cy) / R, r2 = dx * dx + dy * dy; if (r2 >= 1) continue; float z = sqrtf(1 - r2), U = atan2f(dx, z) / (2 * PI) + rot, V = .5f + asinf(dy) / PI, c[3], e[3], f_[3]; samp(&moon_, U, V, c); samp(&moon_, U + .0009f, V, e); samp(&moon_, U, V + .0012f, f_); float bx = (e[0] - c[0]) * 2.2f, by = (f_[0] - c[0]) * 2.2f, l = clampf((dx - bx) * LX + (dy - by) * LY + z * LZ, 0, 1), cov = clampf((1 - sqrtf(r2)) * R * .9f, 0, 1); for (int k = 0; k < 3; k++) img[y][x][k] = img[y][x][k] * (1 - cov) + (c[k] * l * 1.9f + .0015f) * cov; } }
static void asteroid(float cx, float cy, float R, float t, float eb) { float a = .6f + t * .16f, b = .35f + .10f * sinf(t * .1f), ca = cosf(a), sa = sinf(a), cb = cosf(b), sb = sinf(b);
  #define TO(X,Y,Z,o) { float y1 = (Y) * cb - (Z) * sb, z1 = (Y) * sb + (Z) * cb; o[0] = ((X) * ca + z1 * sa) / 1.22f; o[1] = y1 / .86f; o[2] = (-(X) * sa + z1 * ca) / .95f; }
  float ext = 1.5f;
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = (int)fmaxf(0, cy - R * ext); y < (int)fminf(H, cy + R * ext); y++) for (int x = (int)fmaxf(0, cx - R * ext); x < (int)fminf(W, cx + R * ext); x++) { float cov = 0, c[3] = {0, 0, 0}; for (int q = 0; q < 4; q++) { float X = (x + .25f + .5f * (q & 1) - cx) / R, Y = (y + .25f + .5f * (q >> 1) - cy) / R, z = ext, o[3], f = 1, pz = ext; if (X * X + Y * Y > ext * ext) continue; int hit = 0;
      #define F(X,Y,Z) ({ float o_[3]; TO(X, Y, Z, o_); sqrtf(o_[0] * o_[0] + o_[1] * o_[1] + o_[2] * o_[2]) - rs(rad_, o_[0], o_[1], o_[2]); })
      for (int i = 0; i < 70; i++) { f = F(X, Y, z); if (f < .0015f) { hit = 1; break; } pz = z; z -= fmaxf(f * .62f, .003f); if (z < -ext) break; } if (!hit) continue; (void)pz;
      float e = .006f, n0 = F(X + e, Y, z) - F(X - e, Y, z), n1 = F(X, Y + e, z) - F(X, Y - e, z), n2 = F(X, Y, z + e) - F(X, Y, z - e), l = 1 / sqrtf(n0 * n0 + n1 * n1 + n2 * n2 + 1e-9f); n0 *= l; n1 *= l; n2 *= l; float d = clampf(n0 * LX + n1 * LY + n2 * LZ, 0, 1);
      if (d > 0) { float s = .03f, sh = 1; for (int i = 0; i < 22 && s < 1.3f; i++) { float g = F(X + LX * s, Y + LY * s, z + LZ * s); sh = fminf(sh, .5f + g * 9 / s * .5f); if (g < -.004f) { sh = 0; break; } s += fmaxf(g * .7f, .025f); } d *= clampf(sh, 0, 1); }
      TO(X, Y, z, o); float al = rs(alb_, o[0], o[1], o[2]), ea = eb * clampf(n1 * .8f + .2f, 0, 1) * .10f; c[0] += al * (.40f * d + ea * .45f + .003f); c[1] += al * (.345f * d + ea * .7f + .003f); c[2] += al * (.30f * d + ea * 1.0f + .0035f); cov += .25f; }
    if (cov > 0) for (int k = 0; k < 3; k++) img[y][x][k] = img[y][x][k] * (1 - cov) + c[k] * .25f; } }
int main(int argc, char **argv) { char sc = argv[1][0]; float dur = atof(argv[2]); int st_ = argc > 3 ? atoi(argv[3]) : 1; { float l = sqrtf(LX * LX + LY * LY + LZ * LZ); LX /= l; LY /= l; LZ /= l; }
  day = load("earth_day.rgb", 4096, 2048, 3, 1); night_ = load("earth_night.rgb", 2048, 1024, 3, 1); cld = load("earth_clouds.g", 4096, 2048, 1, 0); spc = load("earth_spec.g", 2048, 1024, 1, 0); moon_ = load("moon.rgb", 4096, 2048, 3, 1); if (sc == 'a') rock();
  static uint8_t out[H][W][3]; int N = dur * FPS + .5f;
  for (int f = 0; f < N; f += st_) { float t = (float)f / FPS, q = t / dur; memset(img, 0, sizeof img);
    if (sc == 'a') { float D = 1 - q * .965f, R = fminf(46 / D, 1250); stars(-t * 1.5f, 0, 1); globe(560 + 60 * q, 1130 + R * .62f * sstep(.3f, 1, q) + 60 * q, R, .30f + t * .002f, t, 0, 0, 1);
      float mq = t / 6.5f; if (mq < 1.6f) { float mr = 250 * powf(1 + mq * .9f, 2.0f); moonb(960 + 1150 * powf(mq, 1.9f), 1330 + 330 * powf(mq, 1.7f), mr, .06f + t * .004f); }
      asteroid(430 + 60 * sstep(0, 1, q) + 6 * sinf(t * .6f), 850 + 8 * sinf(t * .43f) - 20 * q, 205 - 40 * sstep(.35f, 1, q), t, sstep(.4f, 1, q)); }
    else if (sc == 'b') { stars(t * 1.5f, 0, 1); globe(540, 1130, 405 + 14 * t, .72f + t * .003f, t, sstep(-.10f, .85f, q), sstep(0, .1f, q) * (1 - .7f * sstep(.3f, 1, q)), 1 - .62f * sstep(.35f, 1, q)); }
    else { stars(t * 1.5f, 0, 1); globe(540, 1130, 400 + 8 * t, .58f - t * .006f, t, 0, 0, 1); }
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += fminf(fmaxf(0, img[y * 4 + j][x * 4 + i][c] - .7f), 4); bl[y][x][c] = s / 16; }
    for (int p = 0; p < 3; p++) { int rd = 2 + p * 4; for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) s += bl[y][i + rd][c]; if (i - rd - 1 >= 0) s -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = s / (2 * rd + 1); } } for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) s += bt[i + rd][x][c]; if (i - rd - 1 >= 0) s -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = s / (2 * rd + 1); } } }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - .25f * (vx * vx + vy * vy), gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .014f; for (int c = 0; c < 3; c++) { float v = (img[y][x][c] + bl[y / 4][x / 4][c] * .6f) * vig; v = powf(clampf(1 - expf(-v * 1.3f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout); }
  return 0; }
