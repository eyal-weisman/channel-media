// Landscape 3D renderer for the long video "5 Ways Earth Could End" (1920x1080, raw RGB24 to stdout).
// Usage: scenes <shot> <seconds> [first_frame end_frame] [step]. Textures (made by render.py) are read from the cwd.
// Units: Earth radius = 1, Earth at the origin, y up. Every frame depends only on the shot and its local time s.
#ifndef W
#define W 1920
#define H 1080
#endif
#include "../../generator/space.h"
#undef FPS
#ifdef FPS_
#define FPS FPS_
#else
#define FPS 24
#endif
typedef struct { float x, y, z; } V;
static inline V v3(float x, float y, float z) { V a = {x, y, z}; return a; }
static inline V add3(V a, V b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V sub3(V a, V b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V mul(V a, float k) { return v3(a.x * k, a.y * k, a.z * k); }
static inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V cross(V a, V b) { return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static inline float len(V a) { return sqrtf(dot(a, a)); }
static inline V nrm(V a) { return mul(a, 1 / (len(a) + 1e-12f)); }
static inline V lerp3(V a, V b, float k) { return add3(mul(a, 1 - k), mul(b, k)); }
static float mixf(float a, float b, float k) { return a + (b - a) * k; }
static V rotv(V a, float an, V v) { float c = cosf(an), s = sinf(an); return add3(add3(mul(v, c), mul(cross(a, v), s)), mul(a, dot(a, v) * (1 - c))); }
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static Tex day, night, cld, spc, mtx, mbp, skt;
// ---- per-frame state (reset by defaults())
static V ro, F, R_, U_, KL, KC; static float foc, pix, T, shake;
static int eOn; static float eRot, flood, crack, ash, ice, steam, melt, lights, fill, thr, detail, eStr; static V eAx, tideAx, FL;
static int gOn; static V gP; static float gR, gGlow;
static int mOn; static V mP, mAx; static float mR, mStr, mCrack, mLit;
static int sOn; static V sP; static float sR, sHot, sWave; static V sHit;
static int hOn; static V hD; static float hK;
static float starG, bandG, exposure, rIn, rOut, rDen, rShade; static V rN;
static float jupB; static V jupD;
static int brk; static float bT; static V bL; // break-up: 1 Earth, 2 Moon
static int nOn; static V nP; static float nT, nS;
static float impN, impT, dustT, fadeIn, fadeOut; static int dustOn;
static void defaults(void) { ro = v3(0, 0, 4); KL = nrm(v3(-.6f, .25f, .75f)); KC = v3(1.9f, 1.9f, 1.9f); eOn = 1; eRot = .55f; flood = crack = ash = ice = steam = melt = fill = eStr = 0; lights = 1; thr = 2; detail = 1; eAx = tideAx = v3(0, 1, 0); FL = nrm(v3(.4f, .5f, .75f));
  gOn = mOn = sOn = hOn = 0; gR = 11; gGlow = .22f; mR = .27f; mStr = mCrack = 0; mLit = 1; mAx = v3(0, 1, 0); sHot = 1; sWave = -1; hK = 1; starG = .9f; bandG = 1; exposure = 1; rDen = 0; rIn = 1.5f; rOut = 2.9f; rShade = 1; rN = nrm(v3(.12f, 1, .22f)); jupB = 0; brk = 0; nOn = 0; nS = 1; impN = 0; dustOn = 0; fadeIn = fadeOut = 0; shake = 0; }
static void cam(V o, V ta, float fov, float roll) { ro = o; F = nrm(sub3(ta, o)); R_ = nrm(cross(F, v3(0, 1, 0))); U_ = cross(R_, F); V r = add3(mul(R_, cosf(roll)), mul(U_, sinf(roll))); U_ = sub3(mul(U_, cosf(roll)), mul(R_, sinf(roll))); R_ = r; foc = H * .5f / tanf(fov * PI / 360); pix = 1 / foc; }
static int proj(V p, float *x, float *y, float *sc) { V d = sub3(p, ro); float z = dot(d, F); if (z < .02f) return 0; *x = W * .5f + foc * dot(d, R_) / z; *y = H * .5f - foc * dot(d, U_) / z; *sc = foc / z; return 1; }
// ---- Earth surface
static void surf(V n, float vz, float *col) {
  const float ct = .917f, st = .399f; float qx = n.x * ct - n.y * st, qy = n.x * st + n.y * ct, lat = asinf(clampf(qy, -1, 1)), lon = atan2f(qx, n.z), U = lon / (2 * PI) + eRot, Vv = .5f - lat / PI, dc[3], nc[3], cl, sp;
  samp(&day, U, Vv, dc); samp(&night, U, Vv, nc); samp(&cld, U + T * .0006f, Vv, &cl); samp(&spc, U, Vv, &sp);
  float cu = cosf(lat), gx = cu * sinf(U * 2 * PI), gz = cu * cosf(U * 2 * PI), gy = sinf(lat);
  float k = dot(n, KL), lk = clampf(k * .95f + .05f, 0, 1); lk *= (1.3f - .3f * lk) * mixf(1, sstep(-.05f, .45f, k), steam); float on = 1 - sstep(thr - .015f, thr + .015f, k); lk *= on;
  if (detail > 0) { float h = fbmo(gx * 55, gy * 55, gz * 55, 4, .6f) - .5f; for (int c = 0; c < 3; c++) dc[c] *= 1 + h * .55f * detail * (1 - .6f * sp); cl = clampf(cl + (fbmo(gx * 38 + 5, gy * 38, gz * 38 + T * .01f, 4, .6f) - .5f) * .7f * detail * cl * (1.4f - cl), 0, 1); }
  float al = fabsf(dot(n, tideAx)), wet = sp;
  if (flood > 0) { if (sp < .5f) { float rr = flood * (.5f + .5f * al * al) * .20f, m = 0, s2; for (int i = 0; i < 8; i++) { float a = i * .785f + .3f; samp(&spc, U + cosf(a) * rr / (2 * PI) / fmaxf(cu, .2f), Vv + sinf(a) * rr / PI, &s2); m += s2; } m /= 8; wet = fmaxf(sp, sstep(.10f, .45f, m + (fbmo(gx * 9 + 2, gy * 9, gz * 9 + T * .02f, 4, .6f) - .5f) * .4f)); }
    float w2 = clampf(wet - sp, 0, 1), mud[3] = {.060f, .055f, .042f}, fo = fabsf(fbmo(gx * 16 + 5, gy * 16 + T * .04f, gz * 16, 5, .55f) - .5f); for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - w2) + mud[c] * w2 + flood * sstep(.03f, 0, fo) * w2 * (1 - w2 * .7f) * .5f; }
  float an = fbmo(gx * 3.2f + 9, gy * 3.2f - T * .02f, gz * 3.2f, 6, .6f), as = ash * sstep(.48f, .74f, an), frz = 0;
  if (ice > 0) { float nn = fbmo(gx * 4 + 3, gy * 4, gz * 4 + 7, 6, .62f), edge = 1.30f - 1.60f * ice + (nn - .5f) * .55f; frz = sstep(edge - .05f, edge + .10f, fabsf(gy) + .18f * (1 - sp) * ice);
    float inz = fbmo(gx * 14 + 2, gy * 14, gz * 14, 5, .6f), ck = sstep(.030f, .004f, fabsf(fbmo(gx * 11 + 4, gy * 11, gz * 11, 5, .55f) - .5f)) * sp, ic[3] = {.60f, .69f, .80f}; for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - frz) + (ic[c] * (.62f + .70f * inz) + .30f * dc[c]) * (1 - .45f * ck) * frz; cl *= 1 - .6f * ice; }
  if (steam > 0) { float b1 = fbmo(gx * 4 + 3, gy * 4 - T * .10f, gz * 4, 6, .6f), boil = steam * .9f * sstep(.60f - .28f * steam * clampf(k + .3f, 0, 1), .88f - .12f * steam, b1 + .08f * sp); cl = clampf(cl * (1 - .55f * melt) + boil * (1 - .8f * melt), 0, 1); float dry = steam * .75f * (1 - sp), ld[3] = {.30f, .19f, .10f}; for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - dry) + ld[c] * dry; }
  cl *= .92f; float kc[3] = {KC.x, KC.y, KC.z}, asc[3] = {.10f, .085f, .075f}, fl = clampf(dot(n, FL) * .8f + .2f, 0, 1) * fill, fc[3] = {.62f, .80f, 1.1f};
  for (int c = 0; c < 3; c++) { float a = dc[c] * (1 - cl) + .60f * cl; a = a * (1 - as) + asc[c] * as; col[c] = a * (lk * kc[c] + fl * fc[c]); }
  { V h = nrm(add3(KL, mul(F, -1))); float s = powf(clampf(dot(n, h), 0, 1), 60) * sp * (1 - cl) * (1 - frz) * (1 - steam) * .35f * on * (k > 0); for (int c = 0; c < 3; c++) col[c] += s * kc[c] * .5f; }
  float dark = fmaxf(sstep(.10f, -.15f, k), 1 - on), li = sstep(.004f, .07f, nc[0]) * .75f * dark * (1 - .8f * cl) * lights * (1 - .5f * frz) * (1 - steam); col[0] += li; col[1] += li * .7f; col[2] += li * .35f;
  if (crack > 0) { float c1 = fabsf(fbmo(gx * 4 + 31, gy * 4, gz * 4, 7, .55f) - .5f), c2 = fabsf(fbmo(gx * 15 + 3, gy * 15 + 8, gz * 15, 4, .55f) - .5f), m1 = fbmo(gx * 4 + 11, gy * 4, gz * 4, 5, .6f), re = crack * (.35f + .55f * al), w1 = .004f + .018f * re * sstep(.25f, .70f, m1);
    float em = (sstep(w1, 0, c1) * sstep(.12f, .5f, re) * 1.6f + sstep(.010f * re, 0, c2) * re * sstep(.45f, .65f, m1) * .7f + re * re * sstep(.70f, .86f, m1) * .7f) * (1 - .75f * frz) * (1 - .4f * cl); col[0] += em * .98f; col[1] += em * .34f; col[2] += em * .05f; }
  if (melt > 0) { float m1 = fbmo(gx * 5 + 11, gy * 5, gz * 5, 6, .6f), ck = fabsf(fbmo(gx * 7 + 31, gy * 7, gz * 7, 6, .55f) - .5f), hot = melt * sstep(.80f - 1.35f * melt, 1.2f - 1.15f * melt, k + (m1 - .5f) * 1.1f), cr = sstep(.40f, .62f, m1), em = hot * (.10f + .60f * (1 - cr) * (1 - cr) + 1.4f * sstep(.045f, 0, ck)); for (int c = 0; c < 3; c++) col[c] *= 1 - .82f * hot; col[0] += em * 1.35f; col[1] += em * .33f * (1 + .6f * hot); col[2] += em * .05f; }
  float rim = powf(1 - clampf(vz, 0, 1), 2.6f), rl = (powf(clampf(k + .18f, 0, 1), 1.2f) * on * (KC.x + KC.y) * .27f + .10f * fill) * (1 - .5f * ice) * (1 - .6f * melt); col[0] += rim * rl * .12f; col[1] += rim * rl * .30f; col[2] += rim * rl * .78f;
}
static void moonsurf(V n, float *o) { float lat = asinf(clampf(n.y, -1, 1)), lon = atan2f(n.x, n.z), u = lon / (2 * PI) + .5f, v = .5f - lat / PI, mc[3], b0, b1, b2; samp(&mtx, u, v, mc); samp(&mbp, u, v, &b0); samp(&mbp, u + .0012f, v, &b1); samp(&mbp, u, v + .0024f, &b2);
  V e = nrm(v3(n.z, 0, -n.x)), up = cross(n, e); V nn = nrm(add3(n, add3(mul(e, (b0 - b1) * 3.0f), mul(up, -(b0 - b2) * 3.0f)))); float h = fbmo(n.x * 60, n.y * 60, n.z * 60, 4, .6f) - .5f, l = powf(clampf(dot(nn, KL), 0, 1), .85f) * mLit, f = fill * .25f; float kc[3] = {KC.x, KC.y, KC.z}; for (int c = 0; c < 3; c++) o[c] = mc[c] * (1 + .5f * h) * (l * kc[c] * 1.15f + f);
  if (mCrack > 0) { float cn = fabsf(fbmo(n.x * 3 + 70, n.y * 3, n.z * 3, 6, .55f) - .5f), a = mCrack * sstep(.026f * mCrack, 0, cn); o[0] += a * 1.05f; o[1] += a * .40f; o[2] += a * .07f; } }
static void giant(V n, float vz, float *col) { V a = nrm(v3(.28f, 1, .1f)); float sy = dot(n, a); V e = nrm(cross(a, v3(0, 0, 1))), g = cross(e, a); float lon = atan2f(dot(n, e), dot(n, g)) + T * .02f, cu = sqrtf(fmaxf(0, 1 - sy * sy)), cx = cu * cosf(lon), cz = cu * sinf(lon);
  float wq = fbmo(cx * 3 + 4, sy * 9, cz * 3, 5, .6f), sw = fbmo(cx * 7 + 1, sy * 22 + wq * 3, cz * 7, 7, .60f), b = sinf(sy * 17 + (wq - .5f) * 3.4f + (sw - .5f) * 2.4f), b2 = sinf(sy * 41 + (sw - .5f) * 6 + 1.3f), c0[3] = {.26f, .11f, .07f}, dk[3] = {.06f, .03f, .03f}, pl[3] = {.50f, .33f, .20f}, tl[3] = {.07f, .14f, .16f}, tb = powf(.5f + .5f * b, 1.6f), tp = sstep(.3f, .9f, .5f + .5f * b2) * .6f, tq = sstep(.60f, .78f, sw) * sstep(.2f, .6f, fabsf(sy)) * .7f;
  float k = dot(n, KL), lk = powf(clampf(k * 1.05f + .02f, 0, 1), 1.1f), ng = (.35f + .65f * sstep(.12f, -.5f, k)) * (.020f + .05f * sstep(.35f, .7f, sw)) * gGlow, fl = clampf(dot(n, FL) * .7f + .3f, 0, 1) * fill, rim = powf(1 - clampf(vz, 0, 1), 3), kc[3] = {KC.x, KC.y, KC.z}, rc[3] = {.35f, .24f, .16f};
  for (int c = 0; c < 3; c++) { float v = mixf(mixf(mixf(c0[c], pl[c], tb), dk[c], tp), tl[c], tq) * (.75f + .5f * sw); col[c] = v * (lk * kc[c] * .80f + fl) + rim * clampf(k + .25f, 0, 1) * rc[c] * kc[c] * .5f; } col[0] += ng; col[1] += ng * .20f; col[2] += ng * .05f; }
static void suncol(float v, float *o) { v = clampf(v, 0, 1.6f); o[0] = .10f + 1.7f * v; o[1] = .01f + .75f * v * v; o[2] = .002f + .22f * v * v * v; }
// ---- light bending (Schwarzschild, camera at 25 rs), as in sunbh.c
#define NA 5000
#define NF 2600
#define DF .0046f
static float tab_[NA]; static const float DD = 25, AM = 1.25f;
static void build(void) {
  #pragma omp parallel for
  for (int i = 0; i < NA; i++) { float q = (i + .5f) / NA, al = AM * q * q; double u = 1 / DD, v = u / tan(al), h = DF; tab_[i] = -1;
    for (int k = 0; k < NF; k++) { if (u > 1) break; if (u <= 0) { tab_[i] = k * DF - u / v; break; }
      #define A(U) (-(U) + 1.5 * (U) * (U))
      double k1 = v, l1 = A(u), k2 = v + h / 2 * l1, l2 = A(u + h / 2 * k1), k3 = v + h / 2 * l2, l3 = A(u + h / 2 * k2), k4 = v + h * l3, l4 = A(u + h * k3); u += h / 6 * (k1 + 2 * k2 + 2 * k3 + k4); v += h / 6 * (l1 + 2 * l2 + 2 * l3 + l4); } } }
static float *sky;
static void mksky(void) { FILE *fp = fopen("sky.f32", "rb"); sky = calloc(8192L * 4096 * 3, 4); if (fp) { if (fread(sky, 4, 8192L * 4096 * 3, fp) == 8192L * 4096 * 3) { fclose(fp); return; } fclose(fp); } uint32_t s = 7;
  #pragma omp parallel for
  for (int y = 0; y < 4096; y++) for (int x = 0; x < 8192; x++) { float la = (.5f - (y + .5f) / 4096) * PI, lo = (x + .5f) / 8192 * 2 * PI, X = cosf(la) * cosf(lo), Y = sinf(la), Z = cosf(la) * sinf(lo), b = X * .35f + Y * .72f + Z * .60f, band = expf(-b * b * 26), n = fbmo(X * 4, Y * 4, Z * 4, 7, .6f), du = sstep(.46f, .62f, fbmo(X * 6 + 9, Y * 6, Z * 6, 7, .62f)) * expf(-b * b * 90), m = band * (.002f + .034f * powf(sstep(.40f, .80f, n), 1.6f)) * (1 - .88f * du); float *p = sky + (y * 8192L + x) * 3; p[0] = m; p[1] = m * .90f; p[2] = m * .95f; }
  for (int i = 0; i < 60000; i++) { float z = frand(&s) * 2 - 1, lo = frand(&s) * 2 * PI, la = asinf(z), X = cosf(la) * cosf(lo), Zz = cosf(la) * sinf(lo), b = X * .35f + z * .72f + Zz * .60f; if (frand(&s) > .30f + .7f * expf(-b * b * 14)) continue;
    float m = .018f + 1.9f * powf(frand(&s), 18), t = frand(&s), px = lo / (2 * PI) * 8192, py = (.5f - la / PI) * 4096, sx = 1 / fmaxf(cosf(la), .1f), rd = .62f + .45f * (m > .6f);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3 * sx; x <= px + 3 * sx; x++) { if (y < 0 || y > 4095) continue; float dx = (x + .5f - px) / sx, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 8192L + ((x + 8192) & 8191)) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } }
  char tmp[64]; sprintf(tmp, "sky.%d", (int)hsh((uint32_t)(size_t)sky)); fp = fopen(tmp, "wb"); if (fp) { fwrite(sky, 4, 8192L * 4096 * 3, fp); fclose(fp); rename(tmp, "sky.f32"); } }
// ---- Voronoi blocks (Earth or Moon)
#define NC 620
typedef struct { V s, v, ax; float w, del, rad, siz; int nn; short nb[60]; } Ch;
static Ch ch[NC]; static float jr[16000][8]; static float zb[H][W];
static void mkblocks(void) { uint32_t sd = 4242;
  for (int i = 0; i < NC; i++) for (int tr = 0; tr < 400; tr++) { V p; do p = v3(frand(&sd) * 2 - 1, frand(&sd) * 2 - 1, frand(&sd) * 2 - 1); while (dot(p, p) > .96f); float md = 9; for (int j = 0; j < i; j++) { V d = sub3(p, ch[j].s); md = fminf(md, dot(d, d)); } float need = .035f + .21f * powf(vnoise(p.x * 2 + 7, p.y * 2 + 3, p.z * 2), 1.6f); ch[i].s = p; if (md > need * need) break; }
  for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; c->siz = frand(&sd); c->v = v3(frand(&sd) - .5f, frand(&sd) - .5f, frand(&sd) - .5f); c->ax = nrm(v3(frand(&sd) - .5f, frand(&sd) - .5f, frand(&sd) - .5f)); c->w = .25f + 1.3f * frand(&sd) * frand(&sd); c->nn = 0; c->rad = .1f; static struct { float d; int j; } ps[NC], q; int m = 0; for (int j = 0; j < NC; j++) if (j != i) { V d = sub3(ch[j].s, c->s); ps[m].d = dot(d, d); ps[m++].j = j; } for (int a = 0; a < 60; a++) { int b = a; for (int z = a + 1; z < m; z++) if (ps[z].d < ps[b].d) b = z; q = ps[a]; ps[a] = ps[b]; ps[b] = q; c->nb[c->nn++] = ps[a].j; } }
  for (int i = 0; i < 400000; i++) { V p = v3(frand(&sd) * 2 - 1, frand(&sd) * 2 - 1, frand(&sd) * 2 - 1); if (dot(p, p) > 1) continue; int b = 0; float bd = 9; for (int j = 0; j < NC; j++) { V d = sub3(p, ch[j].s); float q = dot(d, d); if (q < bd) { bd = q; b = j; } } ch[b].rad = fmaxf(ch[b].rad, sqrtf(bd) + .03f); }
  for (int i = 0; i < 16000; i++) for (int k = 0; k < 8; k++) jr[i][k] = frand(&sd); }
static void blocks(V C, float R, int moon) { // bT = seconds since the break-up began, bL = direction the blast comes from (unit)
  static V cp[NC]; static float an[NC];
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) zb[y][x] = 1e9f;
  for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; float r = len(c->s), k = dot(c->s, bL), del = (moon ? .5f * (1 - r) : .95f * (1 - k) * .5f + .35f * (1 - r)), s = fmaxf(0, bT - del), dsp = moon ? .05f * s + .022f * powf(s, 1.7f) : .08f * s + .085f * powf(s, 1.8f); V v = add3(add3(mul(c->s, 1 + .5f * c->siz), mul(bL, moon ? 1.5f * k : -(.18f + .45f * c->siz))), mul(c->v, .55f)); cp[i] = add3(c->s, mul(v, dsp)); if (moon) cp[i].z *= 1.22f; an[i] = c->w * powf(s, 1.3f) * (moon ? .22f : .55f); }
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; V wc = add3(C, mul(cp[i], R)); float sx, sy, sc; if (!proj(wc, &sx, &sy, &sc)) continue; float sr = c->rad * R * sc * 1.15f + 1; if (fabsf(y + .5f - sy) > sr) continue; int xa = fmaxf(0, sx - sr), xb = fminf(W - 1, sx + sr);
    for (int x = xa; x <= xb; x++) { V dw = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))), o = add3(rotv(c->ax, -an[i], mul(sub3(ro, wc), 1 / R)), c->s), d = rotv(c->ax, -an[i], dw); float b = dot(o, d), disc = b * b - dot(o, o) + 1; if (disc < 0) continue; float sd = sqrtf(disc), t0 = -b - sd, t1 = -b + sd; int hit = -1;
      for (int k = 0; k < c->nn && t0 < t1; k++) { V sj = ch[c->nb[k]].s, n = sub3(sj, c->s), md = sub3(mul(add3(sj, c->s), .5f), o); float dn = dot(d, n), h = dot(md, n); if (fabsf(dn) < 1e-7f) { if (h < 0) t1 = -1; continue; } float tt = h / dn; if (dn < 0) { if (tt > t0) { t0 = tt; hit = k; } } else if (tt < t1) t1 = tt; }
      if (t0 >= t1 || t0 < 0 || t0 * R >= zb[y][x]) continue; V p = add3(o, mul(d, t0)); float col[3];
      if (hit < 0) { V nw = rotv(c->ax, an[i], p); if (moon) { moonsurf(p, col); float cn = fabsf(fbmo(p.x * 3 + 70, p.y * 3, p.z * 3, 6, .55f) - .5f), ca = mCrack * sstep(.026f, 0, cn); float l = clampf(dot(nw, KL), 0, 1), l0 = clampf(dot(p, KL), .08f, 1); float mc[3]; samp(&mtx, atan2f(p.x, p.z) / (2 * PI) + .5f, .5f - asinf(clampf(p.y, -1, 1)) / PI, mc); for (int a = 0; a < 3; a++) col[a] = col[a] * fminf(l / l0, 2) + mc[a] * (fill * 1.1f + l * .5f); col[0] += ca * 1.0f; col[1] += ca * .38f; col[2] += ca * .06f; } else surf(p, -dot(nw, dw), col); }
      else { float em_ = 0; V nl = nrm(sub3(ch[c->nb[hit]].s, c->s)); float g0 = fbmo(p.x * 13, p.y * 13, p.z * 13, 4, .6f); nl = nrm(add3(nl, mul(v3(fbmo(p.x * 13 + .25f, p.y * 13, p.z * 13, 4, .6f) - g0, fbmo(p.x * 13, p.y * 13 + .25f, p.z * 13, 4, .6f) - g0, fbmo(p.x * 13, p.y * 13, p.z * 13 + .25f, 4, .6f) - g0), -6))); V nw = rotv(c->ax, an[i], nl); float r = len(p), n = fbmo(p.x * 9 + 3, p.y * 9, p.z * 9, 5, .6f), ck = sstep(.06f, 0, fabsf(fbmo(p.x * 7 + 20, p.y * 7, p.z * 7, 5, .55f) - .5f)), h = clampf(1.28f - r * .98f + (n - .5f) * 1.5f - bT * .06f, 0, 1.15f) * sstep(1.0f, .93f, r + (n - .5f) * .06f) * (moon ? .55f : 1), l = clampf(dot(nw, KL) * .9f + .1f, 0, 1), em = .10f * h + .95f * h * h * h + ck * 1.1f * h, rk = (moon ? .14f : .05f) + .10f * n; if (moon) em_ = rk * fill * 1.2f; col[0] = em * 1.35f + rk * l * KC.x; col[1] = em * (.14f + .5f * h) + rk * .9f * l * KC.y; col[2] = em * (.01f + .28f * h * h * h) + rk * .8f * l * KC.z; for (int a = 0; a < 3; a++) col[a] += em_; }
      zb[y][x] = t0 * R; img[y][x][0] = col[0]; img[y][x][1] = col[1]; img[y][x][2] = col[2]; } } }
static int hidden(V p) { if (!eOn) return 0; V d = sub3(p, ro); float L = len(d); d = mul(d, 1 / L); float b = dot(ro, d), disc = b * b - dot(ro, ro) + 1; if (disc < 0) return 0; float t = -b - sqrtf(disc); return t > 0 && t < L; }
static int nOne; static float orbR, orbA; static V orbC; static int orbOn;
// ---- neutron stars: screen-space effects around the projected pair (from nstar.c). nT = time, merger at 0; nS = scale
static double nphi(double t) { double TM = 11.5, x = t + TM; if (x > TM) x = TM; if (x < 0) return .7 * x * 2 * M_PI; double u = x / TM; return 2 * M_PI * (.7 * x + 4.8 * TM * u * u * u * u / 4); }
#define CW (W / 3)
#define CH_ (H / 3)
static float cloud[CH_][CW][4];
static void cs(float x, float y, float *o) { x = clampf(x / 3.f - .5f, 0, CW - 1.01f); y = clampf(y / 3.f - .5f, 0, CH_ - 1.01f); int a = x, b = y; float fx = x - a, fy = y - b; for (int k = 0; k < 4; k++) o[k] = (cloud[b][a][k] * (1 - fx) + cloud[b][a + 1][k] * fx) * (1 - fy) + (cloud[b + 1][a][k] * (1 - fx) + cloud[b + 1][a + 1][k] * fx) * fy; }
static float npx, npy; static const float e1x = .94f, e1y = .34f, e2x = .34f, e2y = -.94f, sq = .40f;
static void nstars(void) { float t = nT + 11.5f, q = nT, u = clampf(t / 11.5f, 0, 1), sc; if (!proj(nP, &npx, &npy, &sc)) return; float px = npx, py = npy, sep = nOne ? 0 : nS * (132 + 235 * powf(1 - u, .55f)), RS = nS * (32 + 32 * u * u), tide = sstep(.80f, 1, u); double ph = nphi(nT);
  if (q < 0) { int ns = 5;
    if (!nOne)
    #pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x + .5f - px, dy = y + .5f - py, a = dx * e1x + dy * e1y, b = (dx * e2x + dy * e2y) / sq, r = sqrtf(a * a + b * b) + 1, tr = nT - r / 700.f; if (r < 60 * nS) continue; float th = atan2f(b, a), A = (.25f + .75f * powf(clampf(tr / 11.5f + 1, 0, 1), 2)) * sstep(60 * nS, 200 * nS, r) * expf(-r / (1000 * nS)), g = powf(.5f + .5f * cosf(2 * th - 2 * (float)fmod(nphi(tr), 2 * M_PI)), 5) * A * .13f; img[y][x][0] += g * .45f; img[y][x][1] += g * .75f; img[y][x][2] += g * 1.25f; }
    for (int sb = 0; sb < ns; sb++) { double pp = nphi(nT + sb * .6 / FPS / ns); int ord = sin(pp) > 0; for (int k = nOne; k < 2; k++) { int w = ord ? k : 1 - k; float sg = w ? -1 : 1, dp = -sg * sinf(pp), cx = px + sg * (cosf(pp) * e1x + sinf(pp) * sq * e2x) * sep * .5f, cy = py + sg * (cosf(pp) * e1y + sinf(pp) * sq * e2y) * sep * .5f, rs = RS * (1 + .10f * dp), tx = px - cx, ty = py - cy, tl = sqrtf(tx * tx + ty * ty) + 1e-3f; tx /= tl; ty /= tl; if (nOne) { tx = 1; ty = 0; }
      #pragma omp parallel for
      for (int y = (int)fmaxf(0, cy - rs * 9); y < (int)fminf(H, cy + rs * 9); y++) for (int x = (int)fmaxf(0, cx - rs * 9); x < (int)fminf(W, cx + rs * 9); x++) { float dx = x + .5f - cx, dy = y + .5f - cy, al = dx * tx + dy * ty, ac = -dx * ty + dy * tx, se = 1 + .42f * tide * (al > 0 ? 1.35f : .8f); al /= se; ac *= 1 + .18f * tide; float d = sqrtf(al * al + ac * ac) / rs, g = (.50f * expf(-(d - 1) * 2.6f) + (nOne ? .035f : .10f) * expf(-(d - 1) * .62f)) * (d > 1) * sstep(9, 6, d) * (.75f + .9f * u); img[y][x][0] += g * .55f / ns; img[y][x][1] += g * .80f / ns; img[y][x][2] += g * 1.35f / ns;
        if (d < 1.03f) { float nz = sqrtf(fmaxf(0, 1 - d * d)), nx = al / rs, ny = ac / rs, n = fbmo(nx * 3.2f + w * 9, ny * 3.2f + t * .3f, nz * 3.2f, 6, .6f), ck = sstep(.05f, 0, fabsf(fbmo(nx * 5 + 3, ny * 5 + w * 7, nz * 5 + t * .4f, 5, .55f) - .5f)), v = .45f + 1.5f * (n - .3f) + .5f * powf(1 - nz, 2) + ck * (.35f + tide), cov = clampf((1 - d) * rs + .5f, 0, 1) / ns, c3[3] = {v * (.62f + .5f * tide), v * .86f, v * 1.35f}; for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + c3[c] * 1.25f * cov; } } } }
    if (tide > 0) for (int i = 0; i < 7000; i++) { float *j = jr[i], sg = i & 1 ? 1 : -1, lag = j[0] * 5.2f * tide, rr = sep * (.62f + lag * .20f + .07f * (j[1] - .5f) * (1 + lag)), an = ph - lag + (j[2] - .5f) * .35f, a = cosf(an) * rr * sg, b = sinf(an) * rr * sg * sq, br = tide * (.10f + .5f * j[3] * j[3]) * expf(-lag * .35f); splat(px + a * e1x + b * e2x, py + a * e1y + b * e2y, 1.3f + 1.6f * j[4], br, br * .75f, br * .95f); }
  } else { float cr = nS * (30 + 560 * powf(q / 14.5f, .75f)), cage = clampf(q / 14.5f, 0, 1.4f), jl = 2600 * sstep(.05f, 1.1f, q), ja = sstep(.05f, .4f, q) * (.30f + .9f * expf(-q * .16f)), pc[3] = {.95f, .85f, .95f};
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x + .5f - px, dy = y + .5f - py, al = dx * e2x + dy * e2y, ac = dx * e1x + dy * e1y, m = fabsf(al), wd = (7 + m * .05f) * nS, p = ac / wd; if (m > jl || fabsf(p) > 5) continue; float n = fbmo(p * 1.1f + 4, al / 90.f - (al > 0 ? 1 : -1) * t * 9, 3, 4, .6f), g = ja * (expf(-p * p * 2.2f) * (.55f + 1.3f * n) + .30f * expf(-fabsf(p) * 1.3f) * (.4f + n)) * expf(-m / 1700.f) * sstep(0, 60, jl - m); img[y][x][0] += g * .62f; img[y][x][1] += g * .72f; img[y][x][2] += g * 1.45f; }
    #pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < CH_; y++) for (int x = 0; x < CW; x++) { float dx = (x * 3 + 1.5f - px) / cr, dy = (y * 3 + 1.5f - py) / cr, d2 = dx * dx + dy * dy, *o = cloud[y][x]; o[0] = o[1] = o[2] = 0; o[3] = 1; if (d2 > 1.35f) continue; float zm = sqrtf(1.36f - d2); const int S = 26; float ds = 2 * zm / S, jt = (hsh(x * 7919u + y * 104729u) & 255) / 255.f;
      for (int s = 0; s < S && o[3] > .02f; s++) { float z = zm - (s + jt) * ds, r = sqrtf(d2 + z * z), n0 = fbmo(dx * 2.3f + 3, dy * 2.3f + 1, z * 2.3f + t * .03f, 3, .55f), re = r / (.78f + .50f * n0); if (re > 1) continue; float n = fbmo(dx * 5.5f + n0 * 2 + 7, dy * 5.5f + n0 * 1.4f, z * 5.5f - t * .05f, 5, .62f), fil = powf(sstep(.40f, .74f, n), 1.6f), sh = expf(-powf((re - .84f) / .13f, 2)), den = sstep(1, .93f, re) * (sh * 1.5f + .30f) * (.03f + 2.4f * fil), hot = clampf(1.10f - re * .85f - cage * .38f + 1.5f * (n - .52f), 0, 1), c0 = 1.30f, cg = .10f + .78f * hot, cb = .02f + .85f * hot * hot * hot; if (hot > .72f) c0 = 1.30f - (hot - .72f) * 1.5f; float a = 1 - expf(-den * ds * 5.5f), e = (.10f + 1.0f * hot * hot + .22f * hot) * (1.35f - .35f * cage) * a * o[3]; o[0] += c0 * e; o[1] += cg * e; o[2] += cb * e; o[3] *= 1 - a; } }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float o[4]; cs(x + .5f, y + .5f, o); float dx = x + .5f - px, dy = y + .5f - py, d = sqrtf(dx * dx + dy * dy), g = .75f * expf(-d / (50 * nS + cr * .16f)) * (1.2f - .6f * cage) + .035f * expf(-d / (cr * .9f + 60)); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (.25f + .75f * o[3]) + o[c] + g * pc[c]; } } }
#ifndef SHOTS
#define SHOTS "shots.h"
#endif
#include SHOTS
static void frame(void) {
  float shx = shake * sinf(T * 47) * pix, shy = shake * cosf(T * 39) * pix; F = nrm(add3(F, add3(mul(R_, shx), mul(U_, shy)))); R_ = nrm(sub3(R_, mul(F, dot(R_, F)))); U_ = cross(R_, F);
  V sd = {0}; float sa = 0; if (sOn) { V d = sub3(sP, ro); float L = len(d); sd = mul(d, 1 / L); sa = asinf(clampf(sR / L, 0, .9999f)); }
  // ---- sky, Sun
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))), d0 = d; float cap = 0, *o = img[y][x], sc[3];
    if (hOn) { float ca = clampf(dot(d, hD), -1, 1), al = acosf(ca); if (al < AM) { V pp = nrm(sub3(d, mul(hD, ca))); float q = sqrtf(al / AM) * NA - .5f; int i0 = clampf(q, 0, NA - 2); float fr = clampf(q - i0, 0, 1), P0 = tab_[i0], P1 = tab_[i0 + 1], P; if (P0 < 0 || P1 < 0) { cap = P0 < 0 && P1 < 0 ? 1 : (P0 < 0 ? 1 - fr : fr); P = P0 < 0 ? P1 : P0; if (P < 0) P = PI - al; } else P = P0 + (P1 - P0) * fr; float Pe = (PI - al) + hK * (P - (PI - al)); d = add3(mul(hD, -cosf(Pe)), mul(pp, sinf(Pe))); } }
    float la = asinf(clampf(d.y, -1, 1)), lo = atan2f(d.z, d.x); samp(&skt, lo / (2 * PI), .5f - la / PI, sc); float g = starG * (1 - cap * hK); o[0] = sc[0] * g; o[1] = sc[1] * g; o[2] = sc[2] * g;
    if (jupB > 0) { float a = acosf(clampf(dot(d0, jupD), -1, 1)) / pix, w = jupB * (2.2f * expf(-a * a / 9) + .25f * expf(-a / 14)); o[0] += w; o[1] += w * .88f; o[2] += w * .7f; }
    if (sOn) { float al = acosf(clampf(dot(d0, sd), -1, 1)), px = (al - sa) / pix, SR = sa / pix; V e = nrm(sub3(d0, mul(sd, dot(d0, sd)))), rr = nrm(cross(sd, v3(0, 1, 0))), uu = cross(rr, sd); float qx = dot(e, rr), qy = dot(e, uu), an = atan2f(qy, qx), hb = 40 + SR * .25f, arc = an * (SR + 40) / 90.f;
      if (px < 1) { float b = dot(sub3(ro, sP), d0), disc = b * b - dot(sub3(ro, sP), sub3(ro, sP)) + sR * sR; V n = disc > 0 ? mul(sub3(add3(ro, mul(d0, -b - sqrtf(disc))), sP), 1 / sR) : nrm(sub3(add3(ro, mul(d0, -b)), sP)); float nz = clampf(-dot(n, d0), 0, 1), c3[3], v, big = sstep(40, 180, SR); if (SR > 40) { float Fq = 5, wx = fbmo(n.x * Fq + 3, n.y * Fq, n.z * Fq + T * .05f, 4, .5f), nn = fbmo(n.x * Fq + wx * 1.6f, n.y * Fq + wx * 1.3f, n.z * Fq + T * .07f, 9, .72f), fil = fabsf(fbmo(n.x * 9 + 20, n.y * 9 + wx * 2, n.z * 9 + T * .03f, 5, .55f) - .5f), sp = .8f * sstep(.70f, .78f, fbmo(n.x * 9 + 13, n.y * 9 + 4, n.z * 9 + 2, 3, .5f)); v = (.30f + 2.1f * (nn - .36f)) * (.55f + .45f * sqrtf(nz)) + .10f * sstep(.05f, 0, fil); v *= 1 - .75f * sp; v = v * v * 1.1f + .10f + .35f * powf(1 - nz, 3); if (sWave >= 0) { float w = len(sub3(n, sHit)); v += .9f * expf(-powf((w - sWave * .05f) / .012f, 2)) * expf(-sWave * .5f) + 1.8f * expf(-w * w / .0025f) * expf(-sWave * .9f); } } else v = 1.35f; v = mixf(1.35f, v, big); suncol(v * sHot, c3); c3[1] += (1 - big) * .9f; c3[2] += (1 - big) * .7f; float cov = clampf(.5f - px, 0, 1); for (int c = 0; c < 3; c++) o[c] = o[c] * (1 - cov) + c3[c] * cov; }
      if (px > -1) { float h = px / hb, gl = .55f * expf(-h * 2.6f) + .22f * expf(-h * .8f) * (1 - .62f * sstep(150, 700, SR)), pr = 0; if (SR > 100) { float k = sstep(100, 420, SR), s = fbmo(arc * 1.1f, h * 1.2f - T * .10f, 4, 5, .6f), fl = px < 260 ? fbmo(arc * 2.6f + 7 + fbmo(arc, px / 60 - T * .2f, 2, 3, .5f) * 1.6f, px / 46.f - T * .45f, 9, 5, .6f) : 0; gl *= 1 - k * .45f + k * 1.1f * (s - .3f); pr = k * sstep(.50f, .72f, fl) * expf(-px / 60) * 1.3f; } gl *= sHot; o[0] += gl + pr * 1.5f; o[1] += gl * mixf(.80f, .45f, sstep(30, 200, SR)) + pr * .42f; o[2] += gl * mixf(.62f, .16f, sstep(30, 200, SR)) + pr * .06f; } } }
  if (nOn) nstars();
  // ---- bodies, far to near
  int ord[3] = {0, 1, 2}; V P[3] = {gP, mP, v3(0, 0, 0)}; float Rr[3] = {gR, mR, 1}; int On[3] = {gOn, mOn && brk != 2, eOn && brk != 1}; for (int i = 0; i < 2; i++) for (int j = 0; j < 2 - i; j++) if (len(sub3(P[ord[j]], ro)) < len(sub3(P[ord[j + 1]], ro))) { int q = ord[j]; ord[j] = ord[j + 1]; ord[j + 1] = q; }
  for (int bi = 0; bi < 3; bi++) { int id = ord[bi]; if (!On[id]) continue; V C = P[id]; float r = Rr[id], str = id == 2 ? eStr : id == 1 ? mStr : 0; V ax = id == 2 ? eAx : mAx; float bx, by, bs, reach = 1e9f; int vis = proj(C, &bx, &by, &bs); if (vis && len(sub3(C, ro)) > r * 1.6f) reach = r * bs * 2.2f + 40; else bx = W / 2, by = H / 2;
    #pragma omp parallel for schedule(dynamic, 8)
    for (int y = (int)fmaxf(0, by - reach); y < (int)fminf(H, by + reach); y++) for (int x = (int)fmaxf(0, bx - reach); x < (int)fminf(W, bx + reach); x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))), o = mul(sub3(ro, C), 1 / r), d2 = d;
      if (str != 0) { float sa_ = 1 / (1 + str), sc_ = 1 / (1 - .5f * str); float a = dot(o, ax), b = dot(d, ax); o = add3(mul(o, sc_), mul(ax, a * (sa_ - sc_))); d2 = nrm(add3(mul(d, sc_), mul(ax, b * (sa_ - sc_)))); }
      float b = dot(o, d2), oo = dot(o, o), c2 = fmaxf(0, oo - b * b), bb = sqrtf(c2), px = pix * fmaxf(-b, .05f); if (b > 0 && oo > 1) continue; float *im = img[y][x], cov = clampf((1 - bb) / px + .5f, 0, 1);
      if (cov > 0) { float disc = fmaxf(0, 1 - c2), t = -b - sqrtf(disc); V n = nrm(add3(o, mul(d2, t))); float vz = clampf(-dot(n, d2), 0, 1), col[3]; if (id == 0) giant(n, vz, col); else if (id == 1) moonsurf(n, col); else surf(n, vz, col); for (int c = 0; c < 3; c++) im[c] = im[c] * (1 - cov) + col[c] * cov; }
      if (id != 1 && bb > .93f && bb < 1.9f) { V n = nrm(add3(o, mul(d2, -b))); float k = dot(n, KL), hh = fmaxf(0, bb - 1), in_ = powf(sstep(.93f, 1.0f, bb), 3); if (id == 2) { float w = .020f + .045f * steam, on = thr > 1 ? 1 : 1 - sstep(thr - .1f, thr + .1f, k), g = expf(-hh / w) * (powf(clampf(k * 1.1f + .18f, 0, 1), 1.2f) * on * (KC.x + KC.y + KC.z) * .17f + .10f * fill) * (1 - .55f * ice) * (1 - .8f * melt) * sstep(.85f, .2f, hh) * in_, ho = expf(-hh / .03f) * melt * .5f * in_; im[0] += g * .14f * (KC.x / (KC.z + .01f)) + ho; im[1] += g * .37f + ho * .25f; im[2] += g * .90f + ho * .04f; } else { float g = in_ * expf(-hh / .02f) * powf(clampf(k + .25f, 0, 1), 1.3f) * KC.x * .16f; im[0] += g; im[1] += g * .7f; im[2] += g * .5f; } } } }
  if (brk == 1) { V hc = v3(0, 0, 0); float sx, sy, sc; if (proj(hc, &sx, &sy, &sc)) { float w = sc * (1 + .55f * bT), am = 1.4f * expf(-bT * .75f);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = (x - sx) / w, dy = (y - sy) / w, d2 = dx * dx + dy * dy; if (d2 > 6) continue; float n = fbmo(dx * 2.5f + 3, dy * 2.5f + bT * .3f, 5, 5, .6f), g = am * expf(-d2 * 1.5f) * (.25f + 1.5f * sstep(.35f, .7f, n)); img[y][x][0] += g * 1.3f; img[y][x][1] += g * .42f; img[y][x][2] += g * .08f; } }
    blocks(v3(0, 0, 0), 1, 0);
    for (int i = 0; i < 9000; i++) { float *j = jr[i], z = j[0] * 2 - 1, a = j[1] * 2 * PI, rr = sqrtf(1 - z * z); V d = v3(cosf(a) * rr, sinf(a) * rr, z); float s = bT - .9f * (1 - dot(d, bL)) * .5f; if (s < 0) continue; float sp = .25f + 1.5f * j[2] * j[2], ds = .25f * s + .30f * powf(s, 1.6f); V p = sub3(mul(d, .9f + sp * ds), mul(bL, .35f * ds * j[3])); float X, Y, k; if (!proj(p, &X, &Y, &k) || X < 0 || Y < 0 || X >= W || Y >= H || zb[(int)Y][(int)X] < len(sub3(p, ro))) continue; float br = (.25f + .9f * j[4]) * expf(-s * .22f), sz = .9f + 2.6f * j[5] * j[5] * j[5]; splat(X, Y, sz, br * 1.4f, br * (.35f + .35f * j[6]), br * .08f); } }
  if (brk == 2) blocks(mP, mR, 1);
  // ---- ring (smooth disc + rocks)
  if (rDen > 0) {
    #pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float dn = dot(d, rN); if (fabsf(dn) < 1e-4f) continue; float t = -dot(ro, rN) / dn; if (t < 0) continue; V p = add3(ro, mul(d, t)); float r = len(p); if (r < rIn || r > rOut) continue; if (hidden(p)) continue; float fr = fbmo(r * 14, 2, 1, 5, .7f), an = atan2f(p.z, p.x), cl = fbmo(r * 5, an * 2.2f - T * .25f * powf(r, -1.5f), 3, 4, .6f), a = rDen * sstep(rIn, rIn + .12f, r) * sstep(rOut, rOut - .5f, r) * clampf(.10f + 2.0f * (fr - .30f), 0, 1) * (.45f + 1.1f * cl); a = clampf(a * (.55f + .25f / fmaxf(fabsf(dn), .15f)), 0, .92f); float k = dot(p, KL), sh = 1; V pr = sub3(p, mul(KL, k)); if (k < 0) sh = .04f + .96f * sstep(.97f, 1.03f, len(pr)); float l = sh * (.35f + .65f * fabsf(dot(rN, KL))) * .30f * (.8f + .5f * fr) * rShade; img[y][x][0] = img[y][x][0] * (1 - a) + a * l * KC.x * 1.0f; img[y][x][1] = img[y][x][1] * (1 - a) + a * l * KC.y * .93f; img[y][x][2] = img[y][x][2] * (1 - a) + a * l * KC.z * .85f; } }
  if (dustOn) { V e = nrm(cross(rN, v3(0, 0, 1))), g = cross(rN, e); for (int i = 0; i < 16000; i++) { float *j = jr[i], a = rIn + (rOut - rIn) * j[0], om = .55f * powf(a, -1.5f), spread = dustOn == 1 ? sstep(0, 14, dustT) : 1, th = -.9f + (j[1] - .5f) * .35f + om * dustT * 1.6f + spread * j[2] * 2 * PI; V rp = add3(mul(e, a * cosf(th)), mul(g, a * sinf(th))); rp = add3(rp, mul(rN, (j[3] - .5f) * .05f)); V p = rp; if (dustOn == 1) { V b0 = add3(mP, mul(nrm(v3(j[4] - .5f, j[5] - .5f, j[6] - .5f)), mR * (1 + .25f * dustT * j[7]))); p = lerp3(b0, rp, sstep(.5f, 9 + 6 * j[7], dustT)); } if (hidden(p)) continue; float X, Y, k; if (!proj(p, &X, &Y, &k)) continue; float kk = dot(p, KL), sh = kk < 0 && len(sub3(p, mul(KL, kk))) < 1 ? .05f : 1, b = (.05f + .55f * j[4] * j[4]) * sh * KC.x * .5f * (dustOn == 1 ? sstep(0, 1.5f, dustT) : rDen), sz = fmaxf(.7f, k * .0035f * (.3f + 2.2f * j[5] * j[5] * j[5] * j[5])); splat(X, Y, fminf(sz, 9), b, b * .95f, b * .88f); } }
  if (orbOn) { V q = add3(orbC, v3(orbR * cosf(orbA), 0, orbR * sinf(orbA))); float X, Y, k; for (int i = 0; i < 2600; i++) { float a = i * 2 * PI / 2600, lag = fmodf(orbA - a + 4 * PI, 2 * PI), b = .10f + .75f * expf(-lag * 1.1f); V p = add3(orbC, v3(orbR * cosf(a), 0, orbR * sinf(a))); if (sOn) { V dd = nrm(sub3(p, ro)); float bb = dot(sub3(ro, sP), dd), dc = bb * bb - dot(sub3(ro, sP), sub3(ro, sP)) + sR * sR; if (dc > 0 && -bb - sqrtf(dc) < len(sub3(p, ro))) continue; } if (proj(p, &X, &Y, &k)) splat(X, Y, 1.3f, b * .30f, b * .55f, b * .95f); } if (proj(q, &X, &Y, &k)) { splat(X, Y, 7, 1.1f, 1.7f, 2.6f); splat(X, Y, 24, .10f, .20f, .38f); } }
  // ---- impacts on Earth
  if (impN > 0) for (int i = 0; i < (int)impN; i++) { float *j = jr[i], per = 7 + 5 * j[0], ph = fmodf(impT + j[1] * per, per), z = j[2] * 2 - 1, cyc = floorf((impT + j[1] * per) / per); z = fmodf(z + 1 + cyc * .377f, 2) - 1; float a = (j[3] + cyc * .618f) * 2 * PI, rr = sqrtf(1 - z * z), X, Y, k; V n = v3(cosf(a) * rr, z, sinf(a) * rr); if (dot(n, nrm(sub3(ro, n))) < .05f) { if (ph > .6f || hidden(mul(n, 1.05f))) continue; } float big = powf(j[4], 5);
    if (ph < .7f) { V dv = nrm(add3(n, mul(cross(rN, n), 1.6f))); float h = (.7f - ph) * .8f; for (int q = 0; q < 30; q++) { V p = add3(mul(n, 1), mul(dv, h + q * .006f)); if (hidden(p) || !proj(p, &X, &Y, &k)) continue; float b = (.45f + 1.2f * big) * (1 - q / 30.f); splat(X, Y, fmaxf(.8f, k * (.0022f + .006f * big)), b * 1.3f, b * .75f, b * .35f); } }
    else if (!hidden(mul(n, 1.004f)) && proj(mul(n, 1.004f), &X, &Y, &k)) { float s = ph - .7f, b = 2.2f * expf(-s * 2.5f) + .5f * expf(-s * .45f), sz = k * (.0028f + .012f * big) * (1 + .7f * fminf(s, 1.5f)), g = expf(-s * 3); splat(X, Y, clampf(sz, .8f, 16), b * 1.3f, b * (.34f + .6f * g), b * (.05f + .5f * g)); splat(X, Y, clampf(sz * 3.2f, 1, 46), b * .16f, b * .05f, b * .008f); } }
#ifdef EXTRA
  extra();
#endif
}
int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: scenes shot seconds [f0 f1 step]\n"); return 1; }
  day = load("earth_day.rgb", 4096, 2048, 3, 1); night = load("earth_night.rgb", 2048, 1024, 3, 1); cld = load("earth_clouds.g", 4096, 2048, 1, 0); spc = load("earth_spec.g", 2048, 1024, 1, 0); mtx = load("moon.rgb", 4096, 2048, 3, 1); mbp = load("moon_bump.g", 2048, 1024, 1, 0);
  build(); mksky(); skt = (Tex){8192, 4096, 3, sky}; mkblocks(); static uint8_t out[H][W][3]; float D = atof(argv[2]); int N = (int)(D * FPS + .5f), f0 = argc > 4 ? atoi(argv[3]) : 0, f1 = argc > 4 ? atoi(argv[4]) : N, stp = argc > 5 ? atoi(argv[5]) : 1;
  for (int f = f0; f < f1 && f < N; f += stp) { float s = (float)f / FPS; T = s; defaults(); if (!setshot(argv[1], s, D)) { fprintf(stderr, "no shot %s\n", argv[1]); return 1; } memset(img, 0, sizeof img); frame();
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float a = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) a += fminf(fmaxf(0, img[y * 4 + j][x * 4 + i][c] - .8f), 3); bl[y][x][c] = a / 16; }
    for (int p = 0; p < 3; p++) { int rd = 3 + p * 4;
      for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float a = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) a += bl[y][i + rd][c]; if (i - rd - 1 >= 0) a -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = a / (2 * rd + 1); } }
      for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float a = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) a += bt[i + rd][x][c]; if (i - rd - 1 >= 0) a -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = a / (2 * rd + 1); } } }
    float fd = 1; if (fadeIn > 0) fd *= sstep(0, fadeIn, s); if (fadeOut > 0) fd *= sstep(D, D - fadeOut, s);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float fx = clampf(x / 4.f - .375f, 0, W / 4 - 1.01f), fy = clampf(y / 4.f - .375f, 0, H / 4 - 1.01f); int x0 = fx, y0 = fy; float ax = fx - x0, ay = fy - y0, vx = (x - W * .5f) / (W > H ? 1350.f : 760.f), vy = (y - H * .5f) / (W > H ? 860.f : 1250.f), vig = (1 - .3f * (vx * vx + vy * vy)) * exposure, gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .012f;
      for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax) + bl[y0][x0 + 1][c] * ax) * (1 - ay) + (bl[y0 + 1][x0][c] * (1 - ax) + bl[y0 + 1][x0 + 1][c] * ax) * ay, v = (img[y][x][c] + b * 1.1f) * vig; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) * fd + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout); }
  return 0; }
