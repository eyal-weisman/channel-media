// "What if the Moon fell to Earth?" — vertical Short renderer v2 (1080x1920, 30 fps), raw RGB24 to stdout.
// Reads texture rasters from the current directory (made by make_moon_short.sh from scenes/space/):
//   earth_day.rgb 4096x2048 RGB, earth_night.rgb 2048x1024 RGB, earth_clouds.g 4096x2048 gray,
//   earth_spec.g 2048x1024 gray (water = white), moon.rgb 4096x2048 RGB, moon_bump.g 2048x1024 gray.
// Distance law shared with the ffmpeg counter: d(t) = 384400 * 0.046826^clip((t-2)/16,0,1) km (Roche limit ~18,000 km at t=18).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#define W 1080
#define H 1920
#ifndef SECS
#define SECS 36
#endif
#define FPS 30
#define NCH 700
#define NDU 16000
#define PI 3.14159265f

typedef struct { int w, h, c; float *p; } Tex;
static Tex load(const char *fn, int w, int h, int c, int srgb) {
  Tex t = {w, h, c, malloc(sizeof(float) * w * h * c)}; FILE *f = fopen(fn, "rb");
  if (!f) { fprintf(stderr, "missing %s\n", fn); exit(1); }
  uint8_t *b = malloc(w * h * c); if (fread(b, 1, w * h * c, f) != (size_t)(w * h * c)) { fprintf(stderr, "short %s\n", fn); exit(1); } fclose(f);
  for (int i = 0; i < w * h * c; i++) { float v = b[i] / 255.f; t.p[i] = srgb ? powf(v, 2.2f) : v; }
  free(b); return t;
}
static void samp(const Tex *t, float u, float v, float *o) { // bilinear, u wraps, v clamps
  u -= floorf(u); float x = u * t->w - 0.5f, y = v * t->h - 0.5f; if (y < 0) y = 0; if (y > t->h - 1.001f) y = t->h - 1.001f;
  int x0 = (int)floorf(x), y0 = (int)y; float fx = x - x0, fy = y - y0; int x1 = (x0 + 1) % t->w; x0 = (x0 + t->w) % t->w;
  for (int c = 0; c < t->c; c++) {
    float a = t->p[(y0 * t->w + x0) * t->c + c], b = t->p[(y0 * t->w + x1) * t->c + c];
    float d = t->p[((y0 + 1) * t->w + x0) * t->c + c], e = t->p[((y0 + 1) * t->w + x1) * t->c + c];
    o[c] = (a + (b - a) * fx) * (1 - fy) + (d + (e - d) * fx) * fy;
  }
}
static float img[H][W][3];
static float bl[H / 4][W / 4][3], bt[H / 4][W / 4][3];
static float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static float sstep(float a, float b, float x) { x = clampf((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
static uint32_t hsh(uint32_t x) { x ^= x >> 16; x *= 0x7feb352d; x ^= x >> 15; x *= 0x846ca68b; x ^= x >> 16; return x; }
static float h3(int x, int y, int z) { return (hsh(x * 73856093u ^ y * 19349663u ^ z * 83492791u) & 0xffffff) / 16777216.0f; }
static float vnoise(float x, float y, float z) {
  int xi = floorf(x), yi = floorf(y), zi = floorf(z); float fx = x - xi, fy = y - yi, fz = z - zi;
  fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
  float a = h3(xi, yi, zi), b = h3(xi + 1, yi, zi), c = h3(xi, yi + 1, zi), d = h3(xi + 1, yi + 1, zi);
  float e = h3(xi, yi, zi + 1), f = h3(xi + 1, yi, zi + 1), g = h3(xi, yi + 1, zi + 1), hh = h3(xi + 1, yi + 1, zi + 1);
  float l1 = a + (b - a) * fx, l2 = c + (d - c) * fx, l3 = e + (f - e) * fx, l4 = g + (hh - g) * fx;
  float m1 = l1 + (l2 - l1) * fy, m2 = l3 + (l4 - l3) * fy; return m1 + (m2 - m1) * fz;
}
static float fbm(float x, float y, float z, int o) { float s = 0, a = .5f; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); x *= 2.03f; y *= 2.03f; z *= 2.03f; a *= .5f; } return s; }
static float frand(uint32_t *s) { *s = hsh(*s + 0x9e3779b9u); return (*s & 0xffffff) / 16777216.0f; }
static void add(int x, int y, float r, float g, float b) { if (x < 0 || y < 0 || x >= W || y >= H) return; img[y][x][0] += r; img[y][x][1] += g; img[y][x][2] += b; }
static void splat(float px, float py, float rad, float r, float g, float b) {
  if (px < -50 || py < -50 || px > W + 50 || py > H + 50) return;
  int x0 = floorf(px - rad * 2), x1 = ceilf(px + rad * 2), y0 = floorf(py - rad * 2), y1 = ceilf(py + rad * 2);
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x - px, dy = y - py, w = expf(-(dx * dx + dy * dy) / (rad * rad)); add(x, y, r * w, g * w, b * w); }
}
static float LX, LY, LZ; // sun direction (from the upper left, slightly in front)
// camera: world point -> screen; world Earth centre = (540,1250), world Earth radius 250
static float Z = 1, SHX = 0, SHY = 0;
static const float ECX = 540, ECY = 1250, ER = 250;
static float sx(float wx) { return 540 + (wx - ECX) * Z + SHX; }
static float sy(float wy) { return 1200 + (wy - ECY) * Z + SHY; }

typedef struct { float ix, iy, vx, vy, a, th0, om, fill, size, alb, tf, fallk, tint; } P;
static P ch[NCH], du[NDU];
static float dist_km(float t) { return 384400.f * powf(0.046826f, clampf((t - 2) / 16, 0, 1)); }
static void rock(float px, float py, float r, float alb, float glow) { // shaded rock fragment
  int x0 = floorf(px - r - 1), x1 = ceilf(px + r + 1), y0 = floorf(py - r - 1), y1 = ceilf(py + r + 1);
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
    if (x < 0 || y < 0 || x >= W || y >= H) continue; float dx = (x + .5f - px) / r, dy = (y + .5f - py) / r, r2 = dx * dx + dy * dy;
    float sd = alb * 997.f, bump = vnoise(dx * 2.2f + sd, dy * 2.2f + sd * 1.3f, sd); r2 *= 0.8f + 3.0f * bump * bump;
    if (r2 > 1) continue; float nz = sqrtf(1 - r2), d = clampf(dx * LX + dy * LY + nz * LZ, 0, 1);
    float cov = clampf((1 - r2) * r * 0.8f, 0, 1); float v = alb * (0.45f + 1.1f * vnoise(dx * 3.5f + sd, dy * 3.5f, sd)) * (0.02f + 1.8f * d);
    float o[3] = {v + glow * 1.6f, v + glow * 0.55f, v * 1.03f + glow * 0.08f};
    for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + o[c] * cov;
  }
}

int main(int argc, char **argv) { // optional: moon <first_frame> <end_frame> (for parallel rendering)
  { float l = sqrtf(0.78f * 0.78f + 0.28f * 0.28f + 0.56f * 0.56f); LX = -0.78f / l; LY = -0.28f / l; LZ = 0.56f / l; }
  Tex day = load("earth_day.rgb", 4096, 2048, 3, 1), night = load("earth_night.rgb", 2048, 1024, 3, 1);
  Tex cld = load("earth_clouds.g", 4096, 2048, 1, 0), spc = load("earth_spec.g", 2048, 1024, 1, 0), mtx = load("moon.rgb", 4096, 2048, 3, 1), mbp = load("moon_bump.g", 2048, 1024, 1, 0);
  static uint8_t out[H][W][3];
  static float stars[H][W][3];
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
    uint32_t hv = hsh(x * 7919u + y * 104729u); float v = 0;
    if ((hv & 0xffff) < 60) v = powf(((hv >> 16) & 255) / 255.f, 4) * 0.9f + 0.012f;
    float band = expf(-powf((x * 0.6f - y * 0.35f + 200) / 260.f, 2)); float n = fbm(x * 0.006f, y * 0.006f, 1.7f, 5);
    float mw = 0.0f * band * n;
    stars[y][x][0] = v * (0.9f + 0.2f * ((hv >> 8) & 1)) + mw * 0.9f; stars[y][x][1] = v + mw * 0.85f; stars[y][x][2] = v * 1.1f + mw * 1.1f;
  }
  uint32_t seed = 4242; const float TB = 18.0f; int N = SECS * FPS;
  const float tilt = 0.41f, ct = cosf(tilt), st = sinf(tilt);
  #ifndef STEP
#define STEP 1
#endif
  int f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N, spawned = 0;
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float t = (float)f / FPS;
    float d = dist_km(t), s = clampf((t - 2) / 16, 0, 1);
    Z = 1.0f + 0.34f * sstep(0, TB, t) - 0.32f * sstep(TB + 0.4f, 24, t) + 0.05f * sstep(27, 36, t);
    float shake = 6 * expf(-fmaxf(0, t - TB) * 2.5f) * (t > TB) + 1.5f * sstep(29, 31, t);
    SHX = shake * sinf(t * 53); SHY = shake * cosf(t * 41);
    float rs = 392 + 318 * logf(d / 18000.f) / logf(384400.f / 18000.f);
    float mwx = ECX + 25 * (1 - s), mwy = ECY - rs, mr = 46 + 23 * s * s;
    float el = 1 + 0.5f * sstep(16.0f, TB, t);
    float heat = 0.75f * sstep(29.0f, 35.5f, t);
    float tide = t < TB ? 7.f * log10f(powf(384400.f / d, 3)) : 28.f * (1 - 0.8f * sstep(TB, 25, t));
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] = stars[y][x][c];
    // ---- Earth
    float cx = sx(ECX), cy = sy(ECY), R = ER * Z, rot = 0.62f + t * 0.010f, crot = rot + t * 0.004f;
    int bx0 = cx - R * 1.25f, bx1 = cx + R * 1.25f, by0 = cy - R * 1.25f, by1 = cy + R * 1.25f;
    for (int y = by0; y <= by1; y++) for (int x = bx0; x <= bx1; x++) {
      if (x < 0 || y < 0 || x >= W || y >= H) continue;
      float dx = (x + .5f - cx) / R, dy = (y + .5f - cy) / R, r2 = dx * dx + dy * dy, r = sqrtf(r2);
      float cphi = r > 0 ? -dy / r : 0, rw = 1 + tide / ER * cphi * cphi;
      float col[3] = {0, 0, 0}; int have = 0; dx /= rw; dy /= rw; r2 = dx * dx + dy * dy;
      if (r2 < 1) {
        float nz = sqrtf(1 - r2);
        float qx = dx * ct + dy * st, qy = -dx * st + dy * ct; // axial tilt
        float lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, nz);
        float u = lon / (2 * PI) + rot, v = 0.5f - lat / PI;
        float dc[3], nc[3], cl, sp; samp(&day, u, v, dc); samp(&night, u, v, nc); samp(&cld, u + (crot - rot), v, &cl); samp(&spc, u, v, &sp);
        float ndl = dx * LX + dy * LY + nz * LZ; float lam = clampf(ndl * 0.9f + 0.1f, 0, 1); lam = lam * lam * (3 - 2 * lam) * 0.5f + lam * 0.5f;
        cl = clampf(cl, 0, 1) * 0.92f;
        for (int c = 0; c < 3; c++) col[c] = (dc[c] * (1 - cl) + 0.62f * cl) * lam * 1.9f;
        float hx = LX, hy = LY, hz = LZ + 1; float hl = sqrtf(hx * hx + hy * hy + hz * hz); float ndh = clampf((dx * hx + dy * hy + nz * hz) / hl, 0, 1);
        float spec = sp * (1 - cl) * powf(ndh, 30) * 0.10f * (ndl > 0);
        col[0] += spec * 0.9f; col[1] += spec * 0.85f; col[2] += spec * 0.75f;
        float lum = 0.3f * nc[0] + 0.6f * nc[1] + 0.1f * nc[2]; float lights = sstep(0.05f, 0.22f, nc[0]) * (0.25f + lum) * sstep(0.12f, -0.2f, ndl) * (1 - 0.85f * cl) * 3.5f;
        col[0] += lights * 1.0f; col[1] += lights * 0.72f; col[2] += lights * 0.38f;
        float rim = powf(1 - nz, 2.5f) * powf(clampf(ndl + 0.12f, 0, 1), 1.3f); // atmospheric scattering on the disc
        col[0] += rim * 0.10f; col[1] += rim * 0.28f; col[2] += rim * 0.75f;
        float term = expf(-powf(ndl / 0.05f, 2)) * 0.05f; col[0] += term * 0.35f * (1 - cl); col[1] += term * 0.12f; col[2] += term * 0.02f;
        if (heat > 0) {
          float px = dx * cosf(rot * 6) - nz * sinf(rot * 6);
          float lv = fbm(px * 5 + 3, dy * 5, nz * 5 + t * 0.15f, 5), cr = fabsf(fbm(px * 9 + 11, dy * 9, nz * 9, 4) - 0.5f);
          float hk = heat * sstep(0.48f, 0.62f, lv + 0.12f * heat);
          float em = hk * (0.10f + 1.1f * sstep(0.10f, 0.0f, cr) * lv);
          for (int c = 0; c < 3; c++) col[c] *= 1 - 0.8f * fminf(1, hk * 1.5f + heat * 0.3f);
          col[0] += em * 1.6f; col[1] += em * 0.34f; col[2] += em * 0.03f;
          float smoke = heat * 0.5f * sstep(0.4f, 0.7f, fbm(px * 3 + 40, dy * 3, nz * 3 + t * 0.1f, 4)); for (int c = 0; c < 3; c++) col[c] = col[c] * (1 - smoke) + 0.05f * smoke * lam;
        }
        have = 1;
      }
      if (have) for (int c = 0; c < 3; c++) img[y][x][c] = col[c];
      float rr = r / rw; if (rr > 0.985f && rr < 1.2f) { // atmosphere halo
        float g = expf(-(rr - 0.99f) / 0.022f) * (rr > 0.99f ? 1 : sstep(0.985f, 0.99f, rr)) * 0.8f;
        float ndl = (dx * LX + dy * LY) / rr; float lit = powf(clampf(ndl * 1.1f + 0.14f, 0, 1), 1.2f);
        float ora = expf(-powf((ndl + 0.05f) / 0.18f, 2));
        img[y][x][0] += g * (0.12f * lit + 0.5f * ora * lit + 0.6f * heat);
        img[y][x][1] += g * (0.35f * lit + 0.18f * ora * lit + 0.12f * heat);
        img[y][x][2] += g * (0.95f * lit + 0.02f * ora);
      }
    }
    // ---- Moon (intact) before the Roche limit
    float mx = sx(mwx), my = sy(mwy), msz = mr * Z;
    if (t < TB + 0.05f) {
      float ax = msz / sqrtf(el), ay = msz * el, crackk = sstep(16.6f, TB, t);
      for (int y = my - ay - 2; y <= my + ay + 2; y++) for (int x = mx - ax - 2; x <= mx + ax + 2; x++) {
        if (x < 0 || y < 0 || x >= W || y >= H) continue;
        float dx = (x + .5f - mx) / ax, dy = (y + .5f - my) / ay, r2 = dx * dx + dy * dy; if (r2 >= 1) continue;
        float nz = sqrtf(1 - r2), lat = asinf(clampf(-dy, -1, 1)), lon = atan2f(dx, nz);
        float mc[3]; samp(&mtx, lon / (2 * PI) + 0.5f, 0.5f - lat / PI, mc);
        float mu = lon / (2 * PI) + 0.5f, mv = 0.5f - lat / PI, b0, b1, b2; samp(&mbp, mu, mv, &b0); samp(&mbp, mu + 0.0015f, mv, &b1); samp(&mbp, mu, mv + 0.003f, &b2);
        float ndl = clampf(dx * LX + dy * LY + nz * LZ + ((b0 - b1) * LX + (b0 - b2) * LY) * 2.0f, 0, 1), lam = powf(ndl, 0.9f) * 2.0f;
        float cn = fabsf(fbm(dx * 4 + 70, dy * 4, nz * 4, 5) - 0.5f), crack = crackk * sstep(0.03f * crackk, 0.0f, cn);
        float cov = clampf((1 - r2) * msz * 0.7f, 0, 1);
        float o[3]; for (int c = 0; c < 3; c++) o[c] = mc[c] * lam * (1 - 0.7f * crack) + 0.0006f;
        o[0] += crack * 2.4f; o[1] += crack * 0.8f; o[2] += crack * 0.12f;
        float glowk = crackk * 0.25f * (1 - nz); o[0] += glowk; o[1] += glowk * 0.3f;
        for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + o[c] * cov;
      }
    }
    // ---- breakup: spawn fragments once (world coordinates)
    if (!spawned && t >= TB) { spawned = 1;
      float ax = mr / sqrtf(el), ay = mr * el;
      for (int k = 0; k < NCH + NDU; k++) { P *p = k < NCH ? &ch[k] : &du[k - NCH]; float u, v; do { u = frand(&seed) * 2 - 1; v = frand(&seed) * 2 - 1; } while (u * u + v * v > 1);
        p->ix = mwx + u * ax; p->iy = mwy + v * ay; float sp = (k < NCH ? 10 + 70 * frand(&seed) : 20 + 160 * frand(&seed)), an = atan2f(v, u) + (frand(&seed) - .5f) * 0.8f;
        sp *= 0.1f + 1.1f * sqrtf(u * u + v * v); p->vx = cosf(an) * sp; p->vy = sinf(an) * sp; p->a = 290 + 200 * powf(frand(&seed), 0.8f);
        p->th0 = -PI / 2 + (frand(&seed) - .5f) * 0.6f; p->om = 1.5f * powf(300.f / p->a, 1.5f); p->fill = frand(&seed) * 2 * PI;
        p->size = k < NCH ? 1.5f + 7.5f * powf(frand(&seed), 2.5f) : 0.6f + 1.2f * powf(frand(&seed), 3);
        p->alb = 0.10f + 0.14f * frand(&seed); p->tint = frand(&seed);
        p->tf = frand(&seed) < 0.5f ? 28.8f + 6.5f * frand(&seed) : 999; p->fallk = 0.7f + 1.2f * frand(&seed); }
    }
    if (t >= TB) {
      float w = sstep(TB, 25.0f, t), fl = sstep(TB, 26.5f, t), tt = t - TB;
      for (int k = 0; k < NDU + NCH; k++) { P *p = k < NDU ? &du[k] : &ch[k - NDU]; int chunk = k >= NDU;
        float a = p->a, glow = 0; int impacted = 0; float since = 0;
        if (t > p->tf) { a = ER + (p->a - ER) * expf(-(t - p->tf) * p->fallk); if (a < ER * 1.3f) glow = sstep(ER * 1.3f, ER * 1.02f, a);
          if (a < ER * 1.02f) { impacted = 1; since = (t - p->tf) - logf((p->a - ER) / (0.02f * ER)) / p->fallk; } }
        float th = p->th0 + p->om * tt + p->fill * fl;
        float rx = ECX + a * cosf(th), ry = ECY + a * sinf(th) * 0.26f; int front = sinf(th) > 0;
        if (t > p->tf) { float q = clampf((p->a - a) / (p->a - ER), 0, 1); q *= q; float h = (p->tint * 2 - 1) * 0.75f; ry += q * h * ER; rx = ECX + (rx - ECX) * (1 - q * (1 - sqrtf(1 - h * h))); }
        float ex = p->ix + p->vx * tt, ey = p->iy + p->vy * tt;
        float wx = ex + (rx - ex) * w, wy = ey + (ry - ey) * w; float X = sx(wx), Y = sy(wy);
        if (impacted) { if (front && since < 0.5f) { float k2 = 1 - since * 2; if (chunk || p->fill < 1.2f) splat(X, Y, (chunk ? 3 + p->size : 2) + 10 * since, 2.2f * k2, 0.9f * k2, 0.2f * k2); } continue; }
        if (w > 0.6f && !front) { float ddx = (X - cx) / R, ddy = (Y - cy) / R; if (ddx * ddx + ddy * ddy < 1.0f) continue; }
        if (glow > 0) { // entry streak
          float th2 = th - 0.06f; float a2 = a + 20; float X2 = sx(ECX + a2 * cosf(th2)), Y2 = sy(ECY + a2 * sinf(th2) * 0.26f);
          for (int q = 1; q <= 6; q++) { float u = q / 6.f; splat(X + (X2 - X) * u, Y + (Y2 - Y) * u, 1.6f, glow * 0.6f * (1 - u), glow * 0.22f * (1 - u), 0.02f); }
        }
        if (chunk) rock(X, Y, p->size * Z, p->alb, glow);
        else { float lit = 0.25f + 0.75f * clampf(-(wx - ECX) / 380.f * 0.7f + 0.55f, 0, 1); float b = p->alb * lit * (1.4f + p->tint);
          splat(X, Y, p->size, b + glow * 1.8f, b * 0.97f + glow * 0.6f, b * 0.95f + glow * 0.1f); }
      }
      float fk = expf(-tt * 9.0f); if (fk > 0.01f) { float rr = 60 + 260 * tt; int x0 = mx - rr * 3, x1 = mx + rr * 3, y0 = my - rr * 3, y1 = my + rr * 3;
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float q = ((x - mx) * (x - mx) + (y - my) * (y - my)) / (rr * rr); if (q > 9) continue; float w2 = expf(-q) * fk; add(x, y, 2.2f * w2, 1.5f * w2, 0.9f * w2); } }
    }
    // ---- bloom (quarter res)
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) {
      float sum = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { float v = img[y * 4 + j][x * 4 + i][c]; sum += fmaxf(0, v - 0.75f); }
      bl[y][x][c] = sum / 16;
    }
    for (int pass = 0; pass < 3; pass++) {
      int rad = 3 + pass * 3;
      for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s2 = 0; int n = 0; for (int i = -rad; i <= rad; i++) { int xx = x + i; if (xx < 0 || xx >= W / 4) continue; s2 += bl[y][xx][c]; n++; } bt[y][x][c] = s2 / n; }
      for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s2 = 0; int n = 0; for (int i = -rad; i <= rad; i++) { int yy = y + i; if (yy < 0 || yy >= H / 4) continue; s2 += bt[yy][x][c]; n++; } bl[y][x][c] = s2 / n; }
    }
    // ---- tone map, vignette, grain, write
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float fx = x / 4.f - 0.5f, fy = y / 4.f - 0.5f; int x0 = clampf(floorf(fx), 0, W / 4 - 2), y0 = clampf(floorf(fy), 0, H / 4 - 2);
      float ax = clampf(fx - x0, 0, 1), ay = clampf(fy - y0, 0, 1);
      float vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - 0.35f * (vx * vx + vy * vy);
      float gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - 0.5f) * 0.012f;
      for (int c = 0; c < 3; c++) {
        float b = (bl[y0][x0][c] * (1 - ax) + bl[y0][x0 + 1][c] * ax) * (1 - ay) + (bl[y0 + 1][x0][c] * (1 - ax) + bl[y0 + 1][x0 + 1][c] * ax) * ay;
        float v = (img[y][x][c] + b * 1.4f) * vig; v = 1 - expf(-v * 1.25f); v = powf(clampf(v, 0, 1), 1 / 2.2f) + gn;
        out[y][x][c] = (uint8_t)clampf(v * 255 + 0.5f, 0, 255);
      }
    }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
