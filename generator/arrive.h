// "What if a giant star replaced our Sun?" (short21 v3): calm view of the solar system, the giant glides in and swallows the planets one by one,
// pull back to Uranus and Neptune, slow dive, dissolve to Earth inside the star. No flashes, no cuts. arrive_cam.py repeats timing, camera, planets.
#define FLASH3 0.f
#define setshot gshot
#define extra gextra
#include "giant.h"
#undef setshot
#undef extra
#define TA 16.0f   // the star has replaced the Sun
#define TD0 28.4f  // dissolve to Earth
#define TD1 30.0f
#define RG 10.f
static const float QA[8] = {.39f, .72f, 1, 1.524f, 5.203f, 9.537f, 19.19f, 30.07f}, QN[8] = {.9f, 2.6f, .75f, -2.75f, -2.35f, -2.0f, 1.75f, 2.65f}, QR[8] = {3.6f, 5, 6.5f, 5, 14, 12, 10, 10};
static const float QC[8][3] = {{.55f, .50f, .45f}, {.95f, .80f, .50f}, {.25f, .50f, 1.0f}, {.95f, .40f, .20f}, {.85f, .65f, .45f}, {.90f, .78f, .50f}, {.55f, .85f, .92f}, {.28f, .42f, 1.0f}};
static float ee(float a, float b, float s) { float x = clampf((s - a) / (b - a), 0, 1); return x * x * x * (x * (x * 6 - 15) + 10); }
static float ds(float s) { static const float t[4] = {0, 5.5f, 11, TA}, v[4] = {31, 12.2f, 8.7f, 0}, m[4] = {-3, -1.0f, -.9f, 0}; s = clampf(s, 0, TA); int i = s < t[1] ? 0 : s < t[2] ? 1 : 2; float h = t[i + 1] - t[i], x = (s - t[i]) / h, x2 = x * x, x3 = x2 * x; return (2 * x3 - 3 * x2 + 1) * v[i] + (x3 - 2 * x2 + x) * h * m[i] + (-2 * x3 + 3 * x2) * v[i + 1] + (x3 - x2) * h * m[i + 1]; }
static V sc(float s) { return mul(nrm(v3(.35f, 0, -1)), ds(s)); }
static V planet(int i, float s) { float a = QN[i] + .10f * s * powf(QA[i], -.75f); return v3(QA[i] * cosf(a), 0, QA[i] * sinf(a)); }
static void wcam(float s) { float l = logf(10.5f) + (logf(52) - logf(10.5f)) * ee(9.5f, 15.5f, s) + (logf(150) - logf(52)) * ee(20, 23.3f, s) + (logf(10.9f) - logf(150)) * ee(24.7f, 30.0f, s), cd = expf(l), dv = ee(25, 29.8f, s), el = .66f * (1 - dv) + .12f * dv, az = .20f + .008f * s; V o = v3(cd * sinf(az) * cosf(el), cd * sinf(el), cd * cosf(az) * cosf(el)); cam(o, v3(0, cd * .13f * (1 - dv), 0), 40, 0); }
static int setshot(const char *nm, float s, float D) { if (s >= TD0) { gshot(nm, T3 + (s - TD0) * 1.5f, D); shake = 0; eOn = 1; return 1; } PH = 2; eOn = 0; shake = 0; starG = .9f; wcam(s); return 1; }
static void ball(float X, float Y, float r, const float *c, float lx, float ly, float hot) { for (int y = Y - r - 2; y <= Y + r + 2; y++) for (int x = X - r - 2; x <= X + r + 2; x++) { if (x < 0 || y < 0 || x >= W || y >= H) continue; float dx = (x - X) / r, dy = (y - Y) / r, d2 = dx * dx + dy * dy, cov = clampf((1 - sqrtf(d2)) * r + .5f, 0, 1); if (cov <= 0) continue; float nz = sqrtf(fmaxf(0, 1 - d2)), l = .22f + 1.0f * clampf(dx * lx * .8f + dy * ly * .8f + nz * .6f, 0, 1); for (int i = 0; i < 3; i++) { float v = c[i] * l * (1 - hot * (i == 0 ? 0 : i == 1 ? .45f : .7f)) * 1.1f; img[y][x][i] = img[y][x][i] * (1 - cov) + v * cov; } } }
static int blocked(V q, V C, float R) { if (len(sub3(q, C)) < R) return 1; V d = sub3(q, ro); float L = len(d), t, c; return rsph(ro, mul(d, 1 / L), C, R, &t, &c) && t < L; }
static void wide(float s) { V C = sc(s); float R = RG;
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float *im = img[y][x], c[3], ts, cl;
    if (rsph(ro, d, C, R, &ts, &cl)) { V n = nrm(sub3(add3(ro, mul(d, ts)), C)); float vz = clampf(-dot(n, d), 0, 1), k = clampf((R - cl) / (pix * ts) + .5f, 0, 1); starsurf(n, vz, 0, 6, c); for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - k) + c[i] * k; } else glow(cl, R, 0, im, d); }
  float X, Y, k, SX_ = 0, SY_ = 0; proj(v3(0, 0, 0), &SX_, &SY_, &k); float px = 1.f / (len(ro) * pix), fo = 1 - ee(25, 26.5f, s);
  for (int p = 0; p < 8; p++) { int NS = 5000; float b = .22f * fo * clampf(QA[p] * px / 40, .25f, 1); for (int i = 0; i < NS; i++) { float an = i * 2 * PI / NS; V q = v3(QA[p] * cosf(an), 0, QA[p] * sinf(an)); if (blocked(q, C, R)) continue; if (proj(q, &X, &Y, &k)) { float den = fminf(1, QA[p] * px * 2 * PI / NS); splat(X, Y, 1.2f, b * den * .55f, b * den * .75f, b * den); } } }
  float dSun = len(C) - R, sun = sstep(-.3f, .8f, dSun); // our Sun, until the giant's edge covers it
  if (sun > 0) { splat(SX_, SY_, 9 + 60 / (len(ro) * .1f) * .25f, 3.2f * sun, 2.9f * sun, 2.2f * sun); splat(SX_, SY_, 42, .55f * sun, .46f * sun, .30f * sun); for (int y = fmaxf(0, SY_ - 420); y < fminf(H, SY_ + 420); y++) for (int x = fmaxf(0, SX_ - 420); x < fminf(W, SX_ + 420); x++) { float dd = sqrtf((x - SX_) * (x - SX_) + (y - SY_) * (y - SY_)), g = (.16f * expf(-dd / 75) - .16f * expf(-420 / 75.f)) * sun; if (g > 0) { img[y][x][0] += g; img[y][x][1] += g * .82f; img[y][x][2] += g * .55f; } } }
  for (int p = 0; p < 8; p++) { V q = planet(p, s); float e = len(sub3(q, C)) - R; if (blocked(q, C, R)) { if (e < 0 && e > -.42f && proj(q, &X, &Y, &k)) { float f = 1 - clampf(-e / .42f, 0, 1); splat(X, Y, 10 + 16 * (1 - f), 1.5f * f, .75f * f, .25f * f); } continue; } if (!proj(q, &X, &Y, &k)) continue;
    float hot = sstep(8, 0, e), gx, gy, gk; proj(C, &gx, &gy, &gk); float lx = (sun > .5f ? SX_ : gx) - X, ly = (sun > .5f ? SY_ : gy) - Y, l = sqrtf(lx * lx + ly * ly) + 1e-3f, r = QR[p] * clampf(1.25f - .25f * s / 10, 1, 1.25f) * (p < 6 ? 1 : 1.1f) * fmaxf(.02f, fo);
    if (p == 5) for (int i = 0; i < 700; i++) { float an = i * 2 * PI / 700, rr = r * (1.55f + .5f * (i & 3) / 3.f); splat(X + rr * cosf(an), Y + rr * .42f * sinf(an), .8f, .16f, .13f, .09f); }
    ball(X, Y, r, QC[p], lx / l, ly / l, hot); if (p == 2) splat(X, Y, 16, .05f, .12f, .30f); }
}
static void sunring(float s) { float k_ = ee(16.6f, 17.2f, s) * (1 - ee(19.6f, 20.2f, s)), X, Y, k; if (k_ <= 0 || !proj(v3(3, 12, -6), &X, &Y, &k)) return; splat(X, Y, .6f, .7f * k_, .65f * k_, .5f * k_); for (int i = 0; i < 360; i++) splat(X + 26 * cosf(i * PI / 180), Y + 26 * sinf(i * PI / 180), .9f, .07f * k_, .07f * k_, .07f * k_); }
static float keep[H][W][3];
static void extra(void) { float s = T; if (s < TD0) { wide(s); sunring(s); }
  else { T = s + 0; phase3(); if (s < TD1) { memcpy(keep, img, sizeof img); memset(img, 0, sizeof img); wcam(s); wide(s); float m = ee(TD0, TD1, s);
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - m) + keep[y][x][c] * m; } }
  for (int y = 0; y < 640; y++) { float q = 1 - .62f * sstep(640, 180, y); for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] *= q; } }
