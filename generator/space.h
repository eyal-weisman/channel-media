// Shared helpers for space scenes (textures, noise, splats). Extracted from moon.c.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#ifndef W
#define W 1080
#define H 1920
#endif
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
