// Space part of "What If a Teaspoon of Neutron Star Landed on Earth?": ray-traced Earth with a volumetric fireball and shock wall.
// blast <f0> <f1> [step]  -> raw RGB24 frames on stdout, 30 fps, video time = f/30. Textures as in PIPELINE.md, read from the cwd.
// gcc -O3 -march=native -ffast-math -DW=1080 -DH=1920 blast.c -o blast -fopenmp -lm
#ifndef W
#define W 1080
#define H 1920
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define PI 3.14159265f
#define S0 7.6f      // first frame in space (under the white-out)
#define SEND 29.6f   // the front closes at the far side
#define DEND 35.5f
typedef struct { float x, y, z; } V;
static inline V v3(float x, float y, float z) { V a = {x, y, z}; return a; }
static inline V add(V a, V b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V sub(V a, V b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V mul(V a, float k) { return v3(a.x * k, a.y * k, a.z * k); }
static inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V cross(V a, V b) { return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static inline float len(V a) { return sqrtf(dot(a, a)); }
static inline V nrm(V a) { return mul(a, 1 / (len(a) + 1e-12f)); }
static inline float cl(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static inline float ss(float a, float b, float x) { x = cl((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
static inline float mix(float a, float b, float k) { return a + (b - a) * k; }
static uint32_t hs(uint32_t x) { x ^= x >> 16; x *= 0x7feb352d; x ^= x >> 15; x *= 0x846ca68b; return x ^ x >> 16; }
static float rnd(uint32_t i) { return hs(i) / 4294967296.f; }
// ---- tileable 3-D fbm volume
#define N3 128
static float vol[N3][N3][N3];
static float lat(int x, int y, int z, int p) { x = (x % p + p) % p; y = (y % p + p) % p; z = (z % p + p) % p; return rnd(x + y * 131u + z * 17389u + p * 7919u); }
static void mkvol(void) {
  #pragma omp parallel for
  for (int z = 0; z < N3; z++) for (int y = 0; y < N3; y++) for (int x = 0; x < N3; x++) { float s = 0, a = 1, n = 0; for (int p = 4; p <= 64; p *= 2) { float fx = x * (float)p / N3, fy = y * (float)p / N3, fz = z * (float)p / N3; int X = fx, Y = fy, Z = fz; fx -= X; fy -= Y; fz -= Z; fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
      float c = 0; for (int i = 0; i < 8; i++) c += lat(X + (i & 1), Y + (i >> 1 & 1), Z + (i >> 2), p) * ((i & 1) ? fx : 1 - fx) * ((i >> 1 & 1) ? fy : 1 - fy) * ((i >> 2) ? fz : 1 - fz); s += a * c; n += a; a *= .52f; } vol[z][y][x] = s / n; } }
static inline float nz(V p) { p = mul(p, N3 / 4.f); float X = floorf(p.x), Y = floorf(p.y), Z = floorf(p.z), a = p.x - X, b = p.y - Y, c = p.z - Z; int x = (int)X & 127, y = (int)Y & 127, z = (int)Z & 127, x1 = (x + 1) & 127, y1 = (y + 1) & 127, z1 = (z + 1) & 127;
  #define L(z, y) (vol[z][y][x] * (1 - a) + vol[z][y][x1] * a)
  return (L(z, y) * (1 - b) + L(z, y1) * b) * (1 - c) + (L(z1, y) * (1 - b) + L(z1, y1) * b) * c; }
// detail across scales: 1 unit of p = one large blob
static inline float fb(V p) { return nz(p) * .68f + nz(add(mul(p, 5.3f), v3(1.7f, 9.2f, 4.1f))) * .32f; }
// ---- textures
typedef struct { int w, h, c; uint8_t *d; } Tex;
static Tex load(const char *f, int w, int h, int c) { Tex t = {w, h, c, malloc((size_t)w * h * c)}; FILE *p = fopen(f, "rb"); if (!p || fread(t.d, 1, (size_t)w * h * c, p) != (size_t)w * h * c) { fprintf(stderr, "bad texture %s\n", f); exit(1); } fclose(p); return t; }
static float LIN[256];
static void samp(const Tex *t, float u, float v, float *o, int lin) { u -= floorf(u); float x = u * t->w - .5f, y = cl(v, 0, 1) * t->h - .5f; int X = floorf(x), Y = floorf(y); float a = x - X, b = y - Y; int x0 = (X + t->w) % t->w, x1 = (X + 1) % t->w, y0 = Y < 0 ? 0 : Y, y1 = Y + 1 >= t->h ? t->h - 1 : Y + 1; if (y0 >= t->h) y0 = t->h - 1;
  for (int c = 0; c < t->c; c++) { 
    #define P(y, x) (lin ? LIN[t->d[((size_t)(y) * t->w + (x)) * t->c + c]] : t->d[((size_t)(y) * t->w + (x)) * t->c + c] / 255.f)
    o[c] = (P(y0, x0) * (1 - a) + P(y0, x1) * a) * (1 - b) + (P(y1, x0) * (1 - a) + P(y1, x1) * a) * b; } }
static Tex day, night, cld, spc;
static float img[H][W][3];
static V ro, F, R_, U_, KL, ip, e1, e2; static float foc, T, a_, wf, rf, hotF, Ifb, ashK, rainK; static V fc;
static V ll(float lon, float la) { lon *= PI / 180; la *= PI / 180; return v3(cosf(la) * sinf(lon), sinf(la), cosf(la) * cosf(lon)); }
static void uv(V n, float *u, float *v) { *u = atan2f(n.x, n.z) / (2 * PI) + .5f; *v = .5f - asinf(cl(n.y, -1, 1)) / PI; }
// black-body-like colour, k: 1.3 white-blue, 1 white, .6 orange, .3 dark red
static void bb(float k, float *c) { k = fmaxf(k, 0); c[0] = 3.2f * powf(k, 1.6f); c[1] = 2.6f * powf(k, 3.0f); c[2] = 2.6f * powf(k, 5.2f); }
static float frontw(float s) { float x = cl((s - S0) / (SEND - S0), 0, 1); return .045f + (PI - .045f) * powf(x, 1.22f); }
static void setup(float s) { T = s; a_ = s - S0; wf = frontw(s); ip = ll(171, -43); e1 = nrm(cross(v3(0, 1, 0), ip)); e2 = cross(ip, e1);
  { V cd = add(mul(e1, cosf(.6f)), mul(e2, -sinf(.6f))); KL = nrm(add(add(mul(ip, .66f), mul(cd, .10f)), mul(cross(ip, cd), .74f))); }
  rf = .06f + .27f * (1 - expf(-a_ / 3.4f)); hotF = 1.40f * expf(-a_ / 11) ; Ifb = 1.0f * expf(-a_ / 5.0f); fc = mul(ip, 1 + rf * .12f + .03f * ss(1, 9, a_)); ashK = ss(3, 12, a_); rainK = ss(7, 15, a_);
  // camera: great-circle move from above the site (tilted) to the far side
  float g = ss(3.5f, 23.5f, a_), ang = .62f + 2.30f * g, d = 1.62f + 2.55f * (1 - expf(-a_ / 2.6f)) - .55f * ss(12, 22, a_) + 1.5f * ss(21, 27.5f, a_);
  float az = .35f + .5f * g; V dir = add(mul(ip, cosf(ang)), mul(add(mul(e1, cosf(az)), mul(e2, -sinf(az))), sinf(ang))); ro = mul(dir, d);
  V look = mul(ip, .95f * (1 - ss(0, 6.5f, a_))), up = nrm(add(mul(ip, 1 - g * .6f), mul(v3(0, 1, 0), .25f + g))); F = nrm(sub(look, ro)); R_ = nrm(cross(F, up)); U_ = cross(R_, F); foc = H * .5f / tanf(21 * PI / 180);
  F = nrm(add(F, mul(U_, mix(mix(.05f, .15f, ss(.3f, 3, a_)), .055f, ss(9, 16, a_))))); R_ = nrm(cross(F, up)); U_ = cross(R_, F); }
static int proj(V p, float *x, float *y, float *k) { V d = sub(p, ro); float z = dot(d, F); if (z < .02f) return 0; *x = W * .5f + foc * dot(d, R_) / z; *y = H * .5f - foc * dot(d, U_) / z; *k = foc / z; return 1; }
static inline float ang(V n) { return acosf(cl(dot(n, ip), -1, 1)); }
// polar coordinates around the site for radial streaks: returns a point whose noise is stretched along the blast direction
static V streak(V n, float w, float st) { V t = nrm(sub(n, mul(ip, dot(n, ip)))); return add(mul(t, 2.2f), mul(ip, w * st)); }
// ---- surface colour at unit vector n
static void surf(V n, V d, float *col) { float u, v, dc[3], nc[3], c0, c1, sp; uv(n, &u, &v); samp(&day, u, v, dc, 1); samp(&night, u, v, nc, 1); samp(&spc, u, v, &sp, 0);
  float w = ang(n), k = dot(n, KL), nn = fb(mul(n, 2.5f)), rag = (nz(mul(n, 3.1f)) - .5f) * .055f * ss(.05f, .5f, wf), dw = w - wf - rag, be = ss(.006f, -.02f, dw);
  // clouds: shell slightly above, blown out by the front, pushed ahead of it
  V nc_ = n; { float t = .0045f / fmaxf(.12f, -dot(n, d)); nc_ = nrm(sub(n, mul(d, t))); } float cu, cv; uv(nc_, &cu, &cv); samp(&cld, cu, cv, &c0, 0); { V ns = nrm(add(n, mul(KL, .006f))); uv(ns, &cu, &cv); samp(&cld, cu, cv, &c1, 0); }
  float det = nz(mul(n, 22)) - .5f; c0 = cl(c0 + det * 1.1f * c0 * (1.3f - c0), 0, 1); c0 = c0 * c0 * (1.6f - .6f * c0); c1 = c1 * c1; 
  float sh = 1 - .55f * c1, lk = cl(k * 1.05f + .03f, 0, 1); lk *= 1.25f - .25f * lk; V tint = v3(1.95f, 1.95f * mix(.72f, 1, ss(0, .35f, k)), 1.95f * mix(.45f, 1, ss(0, .45f, k)));
  // light from the fireball
  V tc = sub(fc, n); float r2 = dot(tc, tc), fl = Ifb * cl(dot(n, nrm(tc)) + .10f, 0, 1) * .10f / (r2 + .006f) * 3.0f; fl = fminf(fl, 14); float fcx[3] = {1.0f, .80f, .58f};
  for (int i = 0; i < 3; i++) { float x = dc[i] * (1 + det * .5f * (1 - sp)); float lc = i == 0 ? tint.x : i == 1 ? tint.y : tint.z; col[i] = (x * sh * (1 - c0) + .70f * c0) * lk * lc + (x * (1 - c0) + .7f * c0) * fl * fcx[i]; }
  V h = nrm(sub(KL, d)); for (int i = 0; i < 3; i++) col[i] += (dc[i] * (1 - c0) + .6f * c0) * (i == 0 ? .020f : i == 1 ? .028f : .044f); float s_ = powf(cl(dot(n, h), 0, 1), 26) * sp * (1 - c0) * (k > 0) * (.16f + .30f * ss(.42f, .66f, nz(mul(n, 26)))); col[0] += s_ * .85f; col[1] += s_ * .72f; col[2] += s_ * .5f; { V hf = nrm(sub(nrm(tc), d)); float q = powf(cl(dot(n, hf), 0, 1), 50) * sp * (1 - c0) * fl * .5f; col[0] += q; col[1] += q * .75f; col[2] += q * .45f; }
  float li = ss(.006f, .13f, nc[0]) * ss(.08f, -.12f, k) * (1 - .8f * c0) * 2.4f; col[0] += li; col[1] += li * .66f; col[2] += li * .30f;
  if (be > 0) { // burned ground behind the front
    float age = cl((wf - w) / .55f, 0, 3.2f), st = nz(streak(n, w, 1.4f)), f1 = fabsf(nz(mul(n, 7)) - .5f) * 2, f2 = fabsf(nz(add(mul(n, 19), v3(3, 1, 7))) - .5f) * 2; float heat = expf(-age * 1.15f), f3 = nz(mul(n, 47)), em = heat * heat * (.25f + .7f * nn) + (.42f * powf(1 - f1, 11) + .40f * powf(1 - f2, 14)) * (.25f + .75f * heat) * ss(.35f, .62f, .5f * nn + .5f * f3) * 1.6f; em *= mix(1, .25f, sp); em += .50f * expf(-dw * dw / .0006f);
    float c[3]; bb(cl(em * .78f, 0, 1.15f), c); float g = .035f + .05f * st, steam = sp * ss(.0f, .12f, wf - w) * (.35f + .65f * ss(.40f, .62f, fb(add(mul(n, 4.5f), v3(0, -T * .03f, 0))))) ;
    for (int i = 0; i < 3; i++) { float lc = i == 0 ? tint.x : i == 1 ? tint.y : tint.z, b = g * (i == 0 ? 1.1f : i == 1 ? .95f : .85f) * lk * lc + c[i] * .62f; b = mix(b, .55f * lk * lc + c[i] * .30f + (i == 0 ? .05f : i == 1 ? .022f : .010f) * heat, steam * .75f); col[i] = mix(col[i], b, be); }
    // spreading ash layer with radial streaks, lit by the Sun, glowing from below in the gaps
    V sk = streak(n, w, 1.4f), dr = v3(T * .012f, 0, 0); 
    #define ASH(P, S) (.34f * nz(add(mul(P, 3.3f), dr)) + .22f * nz(add(mul(S, 3.4f), v3(3, 1, 2))) + .24f * nz(add(mul(P, 9.5f), v3(1, 5, -T * .02f))) + .13f * nz(mul(P, 29)) + .07f * nz(mul(P, 83)))
    float h0 = ASH(n, sk), cov = ashK * ss(.05f, .40f, wf - w) * ss(.435f, .515f, h0 + .035f * ashK * ss(.2f, 1.2f, wf - w));
    if (cov > 0) { V q = nrm(add(n, mul(KL, .006f))); float h1 = ASH(q, sk), sl = cl(.62f + (h0 - h1) * 16, .12f, 1.7f), up = .02f + .10f * ss(.56f, .44f, h0) * heat; for (int i = 0; i < 3; i++) { float lc = i == 0 ? tint.x : i == 1 ? tint.y : tint.z, al = i == 0 ? .115f : i == 1 ? .092f : .078f, a = al * lk * lc * sl * (.55f + 1.1f * h0) + up * (i == 0 ? 1.0f : i == 1 ? .26f : .05f) * (.3f + 1.4f * h0); col[i] = mix(col[i], a, cov * .95f); } } } }
// ---- volumes: fireball + shock wall. Returns density, writes emission
static inline float field(V p, float *em, float *al) { float r = len(p); V n = mul(p, 1 / r); float hgt = r - 1, d = 0; em[0] = em[1] = em[2] = 0; *al = .1f;
  V q = sub(p, fc); { float h_ = dot(q, ip); V s_ = sub(q, mul(ip, h_)); float fl_ = 1 - .30f * ss(5, 15, a_), wd = 1 + .55f * ss(3, 15, a_) + .55f * expf(-fmaxf(h_ + .12f * rf, 0) / (.16f * rf)); q = add(mul(s_, 1 / wd), mul(ip, h_ / (1.12f * fl_))); } float x = len(q) / rf; if (x < 1.7f) { V m = mul(q, 1 / rf); float roll = a_ * .05f, n1 = fb(add(mul(m, .85f), v3(.3f, -roll * 2.0f, roll))), n2 = nz(add(mul(m, 3.6f), v3(-roll * 1.5f, 2.2f, n1 * 1.4f))); float n3 = nz(mul(m, 11)); float s = 1.02f + (n1 - .5f) * 1.25f + (n2 - .5f) * .60f + (n3 - .5f) * .22f - x, den = ss(0, .09f + .35f * ss(6, 13, a_), s) * (1 - ss(8.5f, 14, a_)); if (den > 0) { d = den * 46 / rf * .22f; float k = hotF * (.36f + .95f * ss(.0f, .70f, s) + ((n2 - .5f) * 1.9f + (n3 - .5f) * .9f) * ss(.5f, 5, a_) - .20f * ss(0, 6, a_)); float c[3]; bb(cl(k, .0f, 1.5f), c); for (int i = 0; i < 3; i++) em[i] = c[i] * d * 1.15f; *al = .16f; } }
  float w = ang(n), wh = (.020f + .030f * ss(.05f, .6f, wf)) * (1 - .35f * ss(1.8f, 3.1f, wf)), rag = (nz(mul(n, 3.1f)) - .5f) * .055f * ss(.05f, .5f, wf), dw = (w - wf - rag); if (hgt < wh * 2.6f && dw < .03f && dw > -.20f) { V sc = add(mul(n, 7.5f), mul(ip, hgt * 16 - T * .25f)); float a = fb(sc), b = nz(add(mul(n, 31), mul(ip, hgt * 60 - T * .6f))); float prof = (dw > 0 ? expf(-dw * dw / .00012f) : expf(dw / .042f)), top = wh * (.55f + 1.5f * a) * (dw > -.03f ? 1 : .8f); float den = prof * ss(top, top * .35f, hgt) * ss(.34f, .60f, .6f * a + .4f * b + .16f * prof); if (den > .002f) { float d2 = den * 95, k = (.95f - .25f * ss(0, 14, a_)) * expf(-hgt / (wh * .55f)) * (dw > 0 ? 1 : expf(dw / .06f)) * (.55f + .9f * b); float c[3]; bb(cl(k, 0, 1.1f), c); for (int i = 0; i < 3; i++) em[i] += c[i] * d2 * .75f; *al = (*al * d + .50f * d2) / (d + d2); d += d2; } }
  return d; }
static int sph(V o, V d, float r, float *t0, float *t1) { float b = dot(o, d), c = dot(o, o) - r * r, D = b * b - c; if (D < 0) return 0; D = sqrtf(D); *t0 = -b - D; *t1 = -b + D; return *t1 > 0; }
static void ray(V d, float jit, float *o) { float t0, t1, u0, u1; int hit = sph(ro, d, 1, &t0, &t1) && t0 > 0; float bb_ = -dot(ro, d), ca = sqrtf(fmaxf(0, dot(ro, ro) - bb_ * bb_)); o[0] = o[1] = o[2] = 0;
  if (hit) surf(nrm(add(ro, mul(d, t0))), d, o);
  // atmosphere: thin exponential shell, Sun-lit, plus the heated sky later
  if (bb_ > 0) { V m = hit ? nrm(add(ro, mul(d, t0))) : nrm(add(ro, mul(d, bb_))); float hh = hit ? 0 : ca - 1, path = hit ? .10f + .9f * powf(1 - cl(-dot(m, d), 0, 1), 3.2f) : expf(-hh / .0125f) + .20f * expf(-hh / .035f), k = dot(m, KL), l = powf(cl(k * .9f + .22f, 0, 1), 1.3f), red = ss(.25f, -.05f, k), w = ang(m), be = ss(.02f, -.10f, w - wf); float g[3] = {mix(.13f, .62f, red), mix(.34f, .30f, red), mix(.95f, .22f, red)}, gone = 1 - .75f * be; float n = nz(mul(m, 5)), rr = rainK * (.35f + .9f * n) * .30f * (1 - be) + be * (.05f + .16f * expf(-fmaxf(0, wf - w) * 2.5f)) * (.5f + n); float hc[3] = {1.0f, .27f, .05f};
    for (int i = 0; i < 3; i++) o[i] += path * (g[i] * l * 1.15f * gone + hc[i] * rr * .55f); }
  // volumes
  if (sph(ro, d, 1.0f + fmaxf(.16f, 2.1f * rf), &u0, &u1)) { if (u0 < 0) u0 = 0; float end = hit ? t0 : u1, tr = 1, ac[3] = {0, 0, 0}, t = u0; int skip = 1; float fw = wf, step; V oc = sub(ro, fc); (void)skip; (void)fw; (void)oc;
    t += jit * .008f; for (int i = 0; i < 420 && t < end && tr > .01f; i++) { V p = add(ro, mul(d, t)); float r = len(p), hg = r - 1, x = len(sub(p, fc)) - rf * (2.7f + .6f * ss(3, 15, a_)), wd = 1e9f; if (hg < .16f) { float w = ang(mul(p, 1 / r)); wd = w > wf + .05f ? w - wf - .05f : w < wf - .22f ? wf - .22f - w : 0; wd = fmaxf(wd, hg - .13f); } else wd = hg - .13f; float far_ = fminf(x, wd); if (far_ > .006f) { t += fmaxf(.006f, far_ * .9f); continue; }
      step = wd < .006f ? .0055f : rf * .045f; float e[3], al, de = field(p, e, &al); if (de > 0) { float dt = expf(-de * step), sl = cl(dot(nrm(p), KL) + .15f, 0, 1) * 1.5f, sh = cl(.65f + .5f * dot(nrm(sub(p, fc)), KL), .2f, 1); float dfb = len(sub(p, fc)), fl = Ifb * .05f / (dfb * dfb + .004f); fl = fminf(fl, 6); for (int c = 0; c < 3; c++) { float s = e[c] / de + al * (sl * sh * (c == 2 ? .85f : 1) + fl * (c == 0 ? 1 : c == 1 ? .8f : .6f)); ac[c] += tr * (1 - dt) * s; } tr *= dt; } t += step; }
    for (int c = 0; c < 3; c++) o[c] = o[c] * tr + ac[c]; } }
static void splat(float X, float Y, float r, float cr, float cg, float cb) { if (X < -9 || Y < -9 || X > W + 9 || Y > H + 9) return; for (int y = Y - 2.4f * r; y <= Y + 2.4f * r + 1; y++) for (int x = X - 2.4f * r; x <= X + 2.4f * r + 1; x++) { if (x < 0 || y < 0 || x >= W || y >= H) continue; float dx = x - X, dy = y - Y, w = expf(-(dx * dx + dy * dy) / (r * r)); img[y][x][0] += cr * w; img[y][x][1] += cg * w; img[y][x][2] += cb * w; } }
static int hid(V p) { V d = sub(p, ro); float L = len(d), t0, t1; d = mul(d, 1 / L); return sph(ro, d, 1, &t0, &t1) && t0 > 0 && t0 < L - .002f; }
// debris thrown out of the crater on ballistic arcs, falling back all over the planet
static void debris(void) { int N = 26000; for (int i = 0; i < N; i++) { float h = rnd(i * 7 + 1), az = rnd(i * 7 + 2) * 2 * PI, D = .12f + 2.95f * powf(rnd(i * 7 + 3), .85f), t0 = 6.5f * rnd(i * 7 + 4) * rnd(i * 7 + 4), fly = 2.6f + 4.2f * D, ph = (a_ - t0) / fly; if (ph < 0 || ph > 1.03f) continue; V t = add(mul(e1, cosf(az)), mul(e2, sinf(az))); float ap = (.10f + .34f * D) * (.5f + .8f * h), X, Y, k; float br = powf(rnd(i * 7 + 5), 3); float ln = ph > .94f ? .018f : .007f, PX[2], PY[2]; int ok = 1; V pp[2];
    for (int q = 0; q < 2; q++) { float p_ = cl(ph - q * ln, 0, 1), w = D * p_; pp[q] = mul(add(mul(ip, cosf(w)), mul(t, sinf(w))), 1.004f + 4 * ap * p_ * (1 - p_)); if (hid(pp[q]) || !proj(pp[q], &PX[q], &PY[q], &k)) { ok = 0; break; } } if (!ok || ph > 1) continue;
    float L = hypotf(PX[1] - PX[0], PY[1] - PY[0]); int NS = cl(L / .9f, 2, 90); float hot = expf(-ph * 5) + ss(.93f, .985f, ph) * 2.2f, r = cl(k * .0011f * (.5f + br), .55f * W / 1080 + .25f, 2.0f), b0 = (.10f + .9f * br) * (hot + .04f) * .62f * fminf(1, .9f * NS / fmaxf(L, 1) + .3f);
    for (int q = 0; q < NS; q++) { float u = q / (float)NS, b = b0 * (1 - u) * (1 - u) * .8f; splat(mix(PX[0], PX[1], u), mix(PY[0], PY[1], u), r, b * 1.5f, b * (.55f + .2f * hot), b * (.16f + .12f * hot)); } } }
static uint8_t out[H][W][3]; static float bl[4][H / 2][W / 2][3], tm[H / 2][W / 2][3];
static void blur(float (*a)[W / 2][3], int w, int h, int r) { for (int p = 0; p < 3; p++) {
    #pragma omp parallel for
    for (int y = 0; y < h; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -r; i < w; i++) { if (i + r < w) s += a[y][i + r][c]; if (i - r - 1 >= 0) s -= a[y][i - r - 1][c]; if (i >= 0) tm[y][i][c] = s / (2 * r + 1); } }
    #pragma omp parallel for
    for (int x = 0; x < w; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -r; i < h; i++) { if (i + r < h) s += tm[i + r][x][c]; if (i - r - 1 >= 0) s -= tm[i - r - 1][x][c]; if (i >= 0) a[i][x][c] = s / (2 * r + 1); } } } }
static float aces(float x) { x *= .62f; return cl(x * (2.51f * x + .03f) / (x * (2.43f * x + .59f) + .14f), 0, 1); }
int main(int c, char **v) { int f0 = atoi(v[1]), f1 = atoi(v[2]), st = c > 3 ? atoi(v[3]) : 1; for (int i = 0; i < 256; i++) { float x = i / 255.f; LIN[i] = x < .04045f ? x / 12.92f : powf((x + .055f) / 1.055f, 2.4f); } mkvol();
  day = load("earth_day.rgb", 4096, 2048, 3); night = load("earth_night.rgb", 2048, 1024, 3); cld = load("earth_clouds.g", 4096, 2048, 1); spc = load("earth_spec.g", 2048, 1024, 1);
  for (int f = f0; f < f1; f += st) { setup(f / 30.f); memset(img, 0, sizeof img);
    for (int i = 0; i < 5200; i++) { float z = rnd(i * 5 + 90001) * 2 - 1, a = rnd(i * 5 + 90002) * 2 * PI, q = sqrtf(1 - z * z), X, Y, k, m = powf(rnd(i * 5 + 90003), 7); V p = add(ro, mul(v3(cosf(a) * q, z, sinf(a) * q), 100)); if (proj(p, &X, &Y, &k)) { float w = rnd(i * 5 + 90004), b = .04f + 1.3f * m; splat(X, Y, .62f + .5f * m, b * (1 + .2f * w), b, b * (1.3f - .4f * w)); } }
    #pragma omp parallel for schedule(dynamic, 6)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float j = rnd(x * 1973u + y * 9277u + f * 26699u), o[3]; V d = nrm(add(F, add(mul(R_, (x + .5f - W * .5f) / foc), mul(U_, (H * .5f - y - .5f) / foc)))); ray(d, j, o); float b = -dot(ro, d), ca = sqrtf(fmaxf(0, dot(ro, ro) - b * b)), px = b / foc, cov = b > 0 ? cl((1 - ca) / px + .5f, 0, 1) : 0; for (int i = 0; i < 3; i++) img[y][x][i] = img[y][x][i] * (1 - cov) * (1 / (1 + 6 * o[1])) + o[i]; }
    debris();
    #pragma omp parallel for
    for (int y = 0; y < H / 2; y++) for (int x = 0; x < W / 2; x++) for (int i = 0; i < 3; i++) { float s = 0; for (int q = 0; q < 4; q++) s += fminf(fmaxf(0, img[y * 2 + (q >> 1)][x * 2 + (q & 1)][i] - .75f), 5); bl[0][y][x][i] = s / 4; }
    int R[3] = {W / 270, W / 60, W / 16}; for (int k = 0; k < 3; k++) { if (k) memcpy(bl[k], bl[0], sizeof bl[0]); } for (int k = 0; k < 3; k++) blur(bl[k], W / 2, H / 2, R[k] < 1 ? 1 : R[k]);
    float white = 0, xw = expf(-a_ * 2.1f) * 60, fade = 1 - ss(DEND - 1.3f, DEND - .05f, T), expo = 1.05f - .15f * ss(0, 3, a_);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float vx = (x - W * .5f) / W, vy = (y - H * .5f) / H, vg = 1 - .38f * (vx * vx + vy * vy), top = 1 - .55f * ss(.34f * H, .09f * H, y); int X = x / 2, Y = y / 2; float g = ((hs(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .014f; for (int i = 0; i < 3; i++) { float b = bl[0][Y][X][i] * .30f + bl[1][Y][X][i] * .22f + bl[2][Y][X][i] * .20f, q = ((img[y][x][i] + b) * vg * top * expo * (1 + xw) + xw * xw * .0016f) * fade; q = aces(q); q = q <= .0031308f ? 12.92f * q : 1.055f * powf(q, 1 / 2.4f) - .055f; out[y][x][i] = cl((q + g * (.4f + q)) * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout); fflush(stdout); }
  return 0; }
