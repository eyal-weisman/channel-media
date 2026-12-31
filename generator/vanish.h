// "What if the Sun vanished?" (short22): shot + extra pass for long/five_ways/scenes.c
// build: -DW=1080 -DH=1920 -DFPS_=30 -DSHOTS='"../../generator/vanish.h"' -DEXTRA
// Phase A (0-TD1, AU): calm view of the inner solar system from above. The Sun disappears at TV (no flash). The last sunlight
//   leaves as a ring at light speed; a planet goes dark when the ring passes it and, since gravity's change travels just as fast,
//   leaves its orbit along a straight line. Camera dives to Earth, dissolve.
// Phase B (TD0-end, Earth radii): Earth close-up, lit until TE (8 min 20 s), then dark: city lights, Jupiter still shining, ice
//   spreading over days, a year, 1000 years; slow pull back into the dark. vanish_cam.py repeats timing, camera and planets.
#define TV 0.8f    // the Sun vanishes
#define TE 14.5f   // its last light passes Earth
#define TD0 11.9f  // dissolve wide -> close-up
#define TD1 12.7f
#define TDV 10.6f  // dive starts
static const float QA[8] = {.387f, .723f, 1, 1.524f, 5.203f, 9.537f, 19.19f, 30.07f}, QN[8] = {.2f, 2.5f, 1.0f, -2.75f, -2.35f, -2.0f, 1.75f, 2.65f}, QR[8] = {12, 16, 17, 13, 22, 20, 16, 16};
static const float QC[8][3] = {{.55f, .50f, .45f}, {.95f, .80f, .50f}, {.25f, .50f, 1.0f}, {.95f, .40f, .20f}, {.85f, .65f, .45f}, {.90f, .78f, .50f}, {.55f, .85f, .92f}, {.28f, .42f, 1.0f}};
static float ee(float a, float b, float s) { float x = clampf((s - a) / (b - a), 0, 1); return x * x * x * (x * (x * 6 - 15) + 10); }
static float tfront(int i) { return TV + QA[i] * (TE - TV); }        // video time the front reaches planet i
static float shellR(float s) { return fmaxf(0, s - TV) / (TE - TV); } // AU
static float omg(int i) { return .05f * powf(QA[i], -.75f); }
static V planet(int i, float s) { float tp = tfront(i), a = QN[i] + omg(i) * fminf(s, tp); V p = v3(QA[i] * cosf(a), 0, QA[i] * sinf(a)); if (s <= tp) return p; return add3(p, mul(v3(-sinf(a), 0, cosf(a)), QA[i] * omg(i) * (s - tp))); }
// log10(days since the Sun vanished) for phase B, piecewise linear in video time; same table in vanish_cam.py
static const float LT[7] = {TE, 19.0f, 21.5f, 24.5f, 31.0f, 38.0f, 42.0f}, LV[7] = {-2.237f, -1.1f, 0, .85f, 2.563f, 5.563f, 5.9f};
static float ldays(float s) { if (s <= LT[0]) return LV[0]; for (int i = 0; i < 6; i++) if (s < LT[i + 1]) return LV[i] + (LV[i + 1] - LV[i]) * (s - LT[i]) / (LT[i + 1] - LT[i]); return LV[6]; }
static float cdist(float s) { return expf(logf(4.9f) + (logf(4.3f) - logf(4.9f)) * ee(1, TDV, s) + (logf(.03f) - logf(4.3f)) * ee(TDV + .3f, TD1, s)); }
static V ctar(float s) { return mul(planet(2, s), ee(TDV, TDV + 1.0f, s)); }
static void wcam(float s) { float cd = cdist(s), dv = ee(TDV, TD1, s), el = 1.0f - .45f * dv, az = .25f + .010f * s; V t = ctar(s); V o = add3(t, v3(cd * sinf(az) * cosf(el), cd * sinf(el), cd * cosf(az) * cosf(el))); cam(o, add3(t, v3(0, cd * .12f * (1 - dv), 0)), 40, 0); }
static void ecam(float s) { // phase B camera around Earth
  float u = s - TD0, pb = ee(31, 41.5f, s), d = expf(logf(44) + (logf(6.6f) - logf(44)) * ee(TD0, 13.9f, s)) - .9f * ee(1, 18, u) + 9 * pb * pb;
  float a = atan2f(KL.x, KL.z) + (58 - 8 * ee(0, 20, u)) * PI / 180, el = (12 + 6 * pb) * PI / 180; V o = mul(v3(sinf(a) * cosf(el), sinf(el), cosf(a) * cosf(el)), d);
  cam(o, v3(0, 0, 0), 40, 0); cam(o, add3(mul(R_, -.08f), mul(U_, .45f + .3f * pb)), 40, 0); }
#define JX 905.f
#define JY 1690.f
static int setshot(const char *nm, float s, float D) { (void)nm; (void)D; shake = 0;
  if (s < TD0) { eOn = 0; starG = .9f; wcam(s); return 1; }
  float off = 1 - sstep(TE, TE + .8f, s), ld = ldays(s);
  KL = nrm(v3(-.55f, .30f, .78f)); KC = mul(v3(1.9f, 1.9f, 1.9f), off); FL = nrm(v3(.75f, .45f, .5f)); fill = (.022f + .04f * sstep(1.0f, 3.0f, ld)) * (1 - off); thr = 2 - 4 * sstep(TE + .25f, TE + 1.1f, s);
  ice = .95f * sstep(.3f, 2.6f, ld) * (.25f + .75f * sstep(1.2f, 2.6f, ld)) + .05f * sstep(2.6f, 5.5f, ld);
  lights = 1.1f * (1 - .75f * sstep(.6f, 2.6f, ld)) * (1 - .8f * sstep(2.6f, 4.5f, ld)); starG = 1.0f + .5f * (1 - off);
  mOn = 1; mR = .27f; ecam(14.0f); mP = add3(ro, mul(nrm(add3(F, add3(mul(R_, (890 - W * .5f) * pix), mul(U_, (H * .5f - 700) * pix)))), len(ro) + 2.5f)); ecam(s);
  jupD = nrm(add3(F, add3(mul(R_, (JX - W * .5f) * pix), mul(U_, (H * .5f - JY) * pix)))); jupB = .55f * sstep(TD1, TD1 + .6f, s) * (1 - sstep(19.6f, 20.4f, s));
  eRot = .62f + s * .0016f; fadeOut = 1.4f; return 1; }
static void ball(float X, float Y, float r, const float *c, float lx, float ly, float lit) { for (int y = Y - r - 2; y <= Y + r + 2; y++) for (int x = X - r - 2; x <= X + r + 2; x++) { if (x < 0 || y < 0 || x >= W || y >= H) continue; float dx = (x - X) / r, dy = (y - Y) / r, d2 = dx * dx + dy * dy, cov = clampf((1 - sqrtf(d2)) * r + .5f, 0, 1); if (cov <= 0) continue; float nz = sqrtf(fmaxf(0, 1 - d2)), l = .10f + 1.1f * clampf(dx * lx * .8f + dy * ly * .8f + nz * .45f, 0, 1); l = l * lit + (1 - lit) * (.035f + .05f * powf(1 - nz, 3)); for (int i = 0; i < 3; i++) { float v = c[i] * l * 1.1f + (1 - lit) * .012f * (i == 2); img[y][x][i] = img[y][x][i] * (1 - cov) + v * cov; } } }
static void sglow(float X, float Y, float r, float cr, float cg, float cb) { for (int y = Y - 2 * r; y <= Y + 2 * r; y++) for (int x = X - 2 * r; x <= X + 2 * r; x++) { if (x < 0 || y < 0 || x >= W || y >= H) continue; float d2 = ((x - X) * (x - X) + (y - Y) * (y - Y)) / (r * r), w = expf(-d2) - expf(-4.f); if (w <= 0) continue; img[y][x][0] += cr * w; img[y][x][1] += cg * w; img[y][x][2] += cb * w; } }
static void wide(float s) { float X, Y, k, SX_, SY_; proj(v3(0, 0, 0), &SX_, &SY_, &k); float px = 1.f / (len(ro) * pix), rs = shellR(s), fo = 1 - ee(TDV, TDV + 1.2f, s);
  // orbits (fade during the dive)
  for (int p = 0; p < 6; p++) { int NS = 5000; float b = .20f * fo * clampf(QA[p] * px / 40, .25f, 1); for (int i = 0; i < NS; i++) { float an = i * 2 * PI / NS; V q = v3(QA[p] * cosf(an), 0, QA[p] * sinf(an)); if (proj(q, &X, &Y, &k)) { float den = fminf(1, QA[p] * px * 2 * PI / NS); splat(X, Y, 1.2f, b * den * .55f, b * den * .75f, b * den); } } }
  // the Sun, gone at TV: shrinks and dims, no flash
  float sun = 1 - ee(TV - .1f, TV + .45f, s), sz = .35f + .65f * sun;
  if (sun > 0) { splat(SX_, SY_, 10 * sz, 3.2f * sun, 2.9f * sun, 2.2f * sun); sglow(SX_, SY_, 44 * sz, .55f * sun, .46f * sun, .30f * sun); for (int y = fmaxf(0, SY_ - 420); y < fminf(H, SY_ + 420); y++) for (int x = fmaxf(0, SX_ - 420); x < fminf(W, SX_ + 420); x++) { float dd = sqrtf((x - SX_) * (x - SX_) + (y - SY_) * (y - SY_)), g = (.16f * expf(-dd / (75 * sz)) - .16f * expf(-420 / (75 * sz))) * sun; if (g > 0) { img[y][x][0] += g; img[y][x][1] += g * .82f; img[y][x][2] += g * .55f; } } }
  // the last sunlight: a thin warm ring moving out at light speed, with a soft trailing edge outside it (still lit space)
  if (s > TV && rs < 8) { int NS = 6000; float a0 = sstep(TV, TV + .5f, s) * fo; for (int i = 0; i < NS; i++) { float an = i * 2 * PI / NS; for (int j = 0; j < 2; j++) { float r = rs; V q = v3(r * cosf(an), 0, r * sinf(an)); if (!proj(q, &X, &Y, &k)) continue; float den = fminf(1, r * px * 2 * PI / NS), b = a0 * den * (j == 0 ? .30f : .07f); splat(X, Y, j ? 2.2f : 1.1f, b * 1.0f, b * .82f, b * .55f); } } }
  for (int p = 0; p < 6; p++) { V q = planet(p, s); if (!proj(q, &X, &Y, &k)) continue; float lit = 1 - sstep(tfront(p) - .05f, tfront(p) + .35f, s); float lx = SX_ - X, ly = SY_ - Y, l = sqrtf(lx * lx + ly * ly) + 1e-3f, r = QR[p];
    if (p == 2) r *= fmaxf(1, .45f / len(sub3(q, ro))); if (r > 60) r = 60;
    if (p == 5) for (int i = 0; i < 700; i++) { float an = i * 2 * PI / 700, rr = r * (1.55f + .5f * (i & 3) / 3.f); splat(X + rr * cosf(an), Y + rr * .42f * sinf(an), .8f, .16f * lit, .13f * lit, .09f * lit); }
    ball(X, Y, r, QC[p], lx / l, ly / l, lit); if (p == 2) sglow(X, Y, fminf(r * 2.2f, 36), .05f * lit, .12f * lit, .30f * lit); }
}
static float keep[H][W][3];
static void extra(void) { float s = T;
  if (s < TD0) wide(s);
  else if (s < TD1) { memcpy(keep, img, sizeof img); memset(img, 0, sizeof img); V r0 = ro, f0 = F, r_ = R_, u0 = U_; float fo = foc, pi = pix; wcam(s);
    // stars for the wide view
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float la = asinf(clampf(d.y, -1, 1)), lo = atan2f(d.z, d.x), c[3]; samp(&skt, lo / (2 * PI), .5f - la / PI, c); for (int i = 0; i < 3; i++) img[y][x][i] = c[i] * .9f; }
    wide(s); float m = ee(TD0, TD1, s);
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - m) + keep[y][x][c] * m;
    ro = r0; F = f0; R_ = r_; U_ = u0; foc = fo; pix = pi; }
  for (int y = 0; y < 640; y++) { float q = 1 - .62f * sstep(640, 180, y); for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] *= q; } }
