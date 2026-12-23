// "What if the Moon fell to Earth?" — procedural vertical Short (1080x1920, 30 fps).
// Raw RGB24 frames to stdout. -DSECS (default 36). Distance law shared with the ffmpeg counter:
// d(t) = 384400 * 0.046826^clip((t-2)/16,0,1) km  (reaches the Roche limit, ~18,000 km, at t=18).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#ifndef W
#define W 1080
#endif
#ifndef H
#define H 1920
#endif
#ifndef SECS
#define SECS 36
#endif
#define FPS 30
#define NP 14000
static float img[H][W][3];
static const float CX = 540, CY = 1250, R = 250;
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
  int x0 = floorf(px - rad * 2), x1 = ceilf(px + rad * 2), y0 = floorf(py - rad * 2), y1 = ceilf(py + rad * 2);
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x - px, dy = y - py, w = expf(-(dx * dx + dy * dy) / (rad * rad)); add(x, y, r * w, g * w, b * w); }
}
static const float LX = -0.80f, LY = -0.32f, LZ = 0.50f; // sun direction (normalized enough)
typedef struct { float ix, iy, vx, vy, a, th0, om, fill, size, shade, tf, fallk; } P;
static P ps[NP];
static float dist_km(float t) { return 384400.f * powf(0.046826f, clampf((t - 2) / 16, 0, 1)); }

int main(void) {
  static uint8_t out[H][W][3];
  uint32_t seed = 12345;
  const float TB = 18.0f; int N = SECS * FPS;
  for (int f = 0; f < N; f++) {
    float t = (float)f / FPS;
    float d = dist_km(t), s = clampf((t - 2) / 16, 0, 1);
    float rs = 300 + 550 * logf(d / 18000.f) / logf(384400.f / 18000.f);
    float mx = CX + 30 * (1 - s), my = CY - rs, mr = 40 + 40 * s * s;
    float el = 1 + 0.45f * sstep(16.0f, TB, t);
    float heat = 0.6f * sstep(28.5f, 35.0f, t);
    float tide = t < TB ? 13.f * log10f(powf(384400.f / d, 3)) : 52.f * (1 - 0.5f * sstep(TB, 26, t));
    // background stars (nebula precomputed once)
    static float *neb = 0; if (!neb) { neb = malloc(sizeof(float) * W * H); for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) neb[y * W + x] = 0.035f * fbm(x * 0.004f, y * 0.004f, 3.1f, 3); }
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      uint32_t hv = hsh(x * 7919u + y * 104729u); float v = 0;
      if ((hv & 0xffff) < 70) v = 0.25f + 0.75f * ((hv >> 16) & 255) / 255.f * (0.85f + 0.15f * sinf(t * 2 + (hv & 63)));
      float nb = neb[y * W + x];
      img[y][x][0] = v + nb * 0.6f; img[y][x][1] = v + nb * 0.4f; img[y][x][2] = v + nb * 1.2f;
    }
    // Earth + tidal water bulge + atmosphere
    float rot = t * 0.12f, cr = cosf(rot), sr = sinf(rot);
    int bx0 = CX - R - 60, bx1 = CX + R + 60, by0 = CY - R - 60, by1 = CY + R + 60;
    for (int y = by0; y <= by1; y++) for (int x = bx0; x <= bx1; x++) {
      float dx = (x - CX) / R, dy = (y - CY) / R, r2 = dx * dx + dy * dy, r = sqrtf(r2);
      float cphi = r > 0 ? -dy / r : 0; // cos of angle to "up" (moon direction)
      float rw = 1 + tide / R * cphi * cphi;
      float col[3]; int have = 0;
      if (r2 < 1) {
        float nz = sqrtf(1 - r2), px = dx * cr - nz * sr, pz = dx * sr + nz * cr, py = dy;
        float n = fbm(px * 2.1f + 5, py * 2.1f, pz * 2.1f, 5);
        float lam = n - 0.52f;
        if (lam > 0) { float k = clampf(lam * 6, 0, 1); col[0] = 0.16f + 0.30f * k; col[1] = 0.32f + 0.08f * k; col[2] = 0.12f + 0.08f * k; }
        else { float k = clampf(-lam * 5, 0, 1); col[0] = 0.03f; col[1] = 0.17f - 0.07f * k; col[2] = 0.45f - 0.12f * k; }
        { float ice = sstep(0.80f, 0.90f, fabsf(py) + 0.08f * (n - 0.5f)); for (int c = 0; c < 3; c++) col[c] = col[c] * (1 - ice) + 0.85f * ice; }
        float cl = fbm(px * 3.5f + t * 0.03f, py * 5.f, pz * 3.5f + 9, 4);
        float ca = sstep(0.52f, 0.68f, cl) * 0.8f; for (int c = 0; c < 3; c++) col[c] = col[c] * (1 - ca) + 0.95f * ca;
        float diff = clampf(dx * LX + dy * LY + nz * LZ, 0, 1);
        float lit = 0.04f + 1.05f * diff; for (int c = 0; c < 3; c++) col[c] *= lit;
        if (heat > 0) { float lav = 0.4f + 0.6f * fbm(px * 6 + 3, py * 6, pz * 6 + t * 0.2f, 4); float hk = heat * (0.35f + 0.65f * lav);
          col[0] = col[0] * (1 - hk) + hk * 1.25f * lav; col[1] = col[1] * (1 - hk) + hk * 0.42f * lav * lav; col[2] = col[2] * (1 - hk) + hk * 0.06f; }
        have = 1;
      } else if (r < rw) { // raised ocean (exaggerated tidal bulge)
        float diff = clampf(dx / r * LX + dy / r * LY + 0.3f, 0, 1);
        col[0] = 0.10f * (0.3f + diff); col[1] = 0.38f * (0.3f + diff); col[2] = 0.85f * (0.3f + diff); have = 1;
      }
      if (have) for (int c = 0; c < 3; c++) img[y][x][c] = col[c];
      float rr = r / rw; if (rr > 0.97f && rr < 1.18f) { // atmosphere glow
        float g = expf(-powf((rr - 1.0f) / 0.05f, 2)) * 0.55f * (0.35f + 0.65f * clampf(dx * LX + dy * LY + 0.5f, 0, 1));
        img[y][x][0] += g * (0.3f + 0.9f * heat); img[y][x][1] += g * (0.6f - 0.3f * heat); img[y][x][2] += g * (1.2f - 1.0f * heat);
      }
    }
    // Moon (intact) before the Roche limit
    if (t < TB + 0.05f) {
      float ax = mr / sqrtf(el), ay = mr * el;
      for (int y = my - ay - 3; y <= my + ay + 3; y++) for (int x = mx - ax - 3; x <= mx + ax + 3; x++) {
        float dx = (x - mx) / ax, dy = (y - my) / ay, r2 = dx * dx + dy * dy; if (r2 >= 1 || x < 0 || y < 0 || x >= W || y >= H) continue;
        float nz = sqrtf(1 - r2); float n = fbm(dx * 2.5f + 20, dy * 2.5f, nz * 2.5f, 5);
        float cr2 = fbm(dx * 7 + 40, dy * 7, nz * 7, 3); float g = 0.42f + 0.35f * n - 0.18f * sstep(0.55f, 0.7f, cr2);
        float crack = 0; if (t > 16.8f) { float cn = fabsf(fbm(dx * 5 + 70, dy * 5, nz * 5, 4) - 0.5f); crack = sstep(16.8f, TB, t) * (cn < 0.012f ? 1 : 0); }
        float diff = clampf(dx * LX + dy * LY + nz * LZ, 0, 1); float v = g * (0.05f + 1.1f * diff) * (1 - crack);
        img[y][x][0] = v + crack * 1.2f; img[y][x][1] = v + crack * 0.55f; img[y][x][2] = v * 1.02f + crack * 0.1f;
        float edge = sstep(0.85f, 1.0f, r2); for (int c = 0; c < 3; c++) img[y][x][c] *= 1 - 0.3f * edge;
      }
    }
    // breakup: spawn fragments once
    if (f == (int)(TB * FPS)) {
      float ax = mr / sqrtf(el), ay = mr * el;
      for (int i = 0; i < NP; i++) { P *p = &ps[i]; float u, v; do { u = frand(&seed) * 2 - 1; v = frand(&seed) * 2 - 1; } while (u * u + v * v > 1);
        p->ix = mx + u * ax; p->iy = my + v * ay; float sp = 20 + 140 * frand(&seed), an = atan2f(v, u) + (frand(&seed) - .5f);
        p->vx = cosf(an) * sp; p->vy = sinf(an) * sp; p->a = 285 + 190 * powf(frand(&seed), 0.8f);
        p->th0 = -1.5708f + (frand(&seed) - .5f) * 0.6f; p->om = 1.5f * powf(300.f / p->a, 1.5f); p->fill = frand(&seed) * 6.2832f;
        p->size = 0.7f + 1.6f * powf(frand(&seed), 3); p->shade = 0.45f + 0.5f * frand(&seed);
        p->tf = frand(&seed) < 0.45f ? 28.5f + 6.5f * frand(&seed) : 999; p->fallk = 0.8f + 1.2f * frand(&seed); }
    }
    if (t >= TB) {
      float w = sstep(TB, 25.0f, t), fl = sstep(TB, 26.5f, t), tt = t - TB;
      for (int i = 0; i < NP; i++) { P *p = &ps[i];
        float a = p->a, glow = 0; int impacted = 0;
        if (t > p->tf) { a = R + (p->a - R) * expf(-(t - p->tf) * p->fallk); if (a < R * 1.25f) glow = sstep(R * 1.25f, R * 1.02f, a); if (a < R * 1.02f) impacted = 1; }
        float th = p->th0 + p->om * tt + p->fill * fl;
        float rx = CX + a * cosf(th), ry = CY + a * sinf(th) * 0.28f; int front = sinf(th) > 0;
        float ex = p->ix + p->vx * tt, ey = p->iy + p->vy * tt;
        float x = ex + (rx - ex) * w, y = ey + (ry - ey) * w;
        if (impacted) { float since = (t - p->tf) - (-logf(0.02f * R / (p->a - R)) / p->fallk);
          if (front && since < 0.35f) splat(x, y, 5 + 6 * since, 1.6f * (1 - since * 2.5f), 0.7f * (1 - since * 2.5f), 0.15f);
          continue; }
        if (w > 0.6f && !front) { float ddx = (x - CX) / R, ddy = (y - CY) / R; if (ddx * ddx + ddy * ddy < 1) continue; }
        float lit = 0.35f + 0.65f * clampf(-(x - CX) / 400.f * 0.6f + 0.6f, 0, 1);
        float b = p->shade * lit * 0.55f; splat(x, y, p->size, b + glow * 1.4f, b + glow * 0.55f, b * 1.03f + glow * 0.1f);
      }
      float fk = expf(-tt * 5.0f); if (fk > 0.01f) splat(mx, my, 90 + 400 * tt, 1.4f * fk, 1.1f * fk, 0.8f * fk);
    }
    // tone map + write
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) {
      float v = img[y][x][c]; v = v / (1 + 0.25f * v); v = clampf(v, 0, 1); out[y][x][c] = (uint8_t)(v * 255 + 0.5f);
    }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
