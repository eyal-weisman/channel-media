// "What if two neutron stars collided as close as the Sun?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Usage: nstar [first_frame end_frame]. Needs earth_day.rgb, earth_night.rgb, earth_clouds.g, earth_spec.g in the cwd.
// No cold open: video time = story time. One shot, Earth always in front.
// Inspiral 0-11.5 (real chirp: tau = 100*(1-t/11.5)^2.2 s, f = 12*(100/tau)^(3/8) orbits/s, a = 400*(tau/100)^(1/4) km; the picture is slowed down)
// -> merger flash, jets, kilonova cloud (ray-marched) -> Earth boils and melts -> debris hits at 26 and Earth breaks into Voronoi blocks.
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define TM 11.5f
#define TB 26.0f
#define TOT 33
#define NC 620
#define NP_ 9000
#define CW 360
#define CH 640
#define KCAM 7.0f
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static Tex day, night, cld, spc;
static float T, steam, melt, pairI, pcol[3], KL[3] = {-.55f, -.50f, .67f}, L[3], rot;
static float ct, st;
static float dot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static void norm3(float *a) { float l = sqrtf(dot3(a, a)) + 1e-9f; a[0] /= l; a[1] /= l; a[2] /= l; }
// colour of Earth's surface at unit normal n (x right, y down, z to the camera); nw = normal used for lighting
static void surf(const float *n, const float *nw, float vz, float *col) {
  float qx = n[0] * ct + n[1] * st, qy = -n[0] * st + n[1] * ct, lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, n[2]), U = lon / (2 * PI) + rot, V = .5f - lat / PI;
  float dc[3], nc[3], cl, sp; samp(&day, U, V, dc); samp(&night, U, V, nc); samp(&cld, U + T * .0006f, V, &cl); samp(&spc, U, V, &sp);
  float gx = cosf(lat) * sinf(U * 2 * PI), gz = cosf(lat) * cosf(U * 2 * PI), gy = sinf(lat);
  float k = dot3(nw, KL), p = dot3(nw, L), lk = clampf(k * .92f + .08f, 0, 1), lp = clampf(p * .85f + .15f, 0, 1); lk *= 1.3f - .3f * lk;
  float boil = 0; if (steam > 0) { float b1 = fbmo(gx * 4 + 3, gy * 4 - T * .10f, gz * 4, 6, .6f); boil = steam * .9f * sstep(.60f - .28f * steam * clampf(p + .3f, 0, 1), .88f - .12f * steam, b1 + .08f * sp); }
  cl = clampf(cl * .92f * (1 - .6f * melt) + boil * (1 - .8f * melt), 0, 1);
  float dry = steam * .75f; float land[3] = {.30f, .19f, .10f}; for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - dry * (1 - sp)) + land[c] * dry * (1 - sp);
  for (int c = 0; c < 3; c++) { float a = dc[c] * (1 - cl) + .60f * cl; col[c] = a * (lk * 1.75f + lp * pairI * pcol[c]); }
  float li = sstep(.004f, .07f, nc[0]) * .7f * sstep(.12f, -.12f, k) * sstep(.5f, .1f, lp * pairI) * (1 - .8f * cl) * (1 - steam); col[0] += li; col[1] += li * .7f; col[2] += li * .35f;
  if (melt > 0) { float m1 = fbmo(gx * 5 + 11, gy * 5, gz * 5, 6, .6f), ck = fabsf(fbmo(gx * 7 + 31, gy * 7, gz * 7, 6, .55f) - .5f), hot = melt * sstep(.80f - 1.35f * melt, 1.2f - 1.15f * melt, p + (m1 - .5f) * 1.1f), crust = sstep(.40f, .62f, m1);
    float em = hot * (.10f + .60f * (1 - crust) * (1 - crust) + 1.5f * sstep(.045f, 0, ck)); for (int c = 0; c < 3; c++) col[c] *= 1 - .82f * hot; col[0] += em * 1.35f; col[1] += em * .33f * (1 + .6f * hot); col[2] += em * .05f; }
  float rim = powf(1 - clampf(vz, 0, 1), 2.6f), rl = powf(clampf(k + .15f, 0, 1), 1.2f) * (1 - steam), rp = powf(clampf(p + .15f, 0, 1), 1.2f) * fminf(pairI, 2);
  col[0] += rim * (.10f * rl + rp * .30f * pcol[0]); col[1] += rim * (.28f * rl + rp * .32f * pcol[1]); col[2] += rim * (.75f * rl + rp * .42f * pcol[2]);
}
typedef struct { float s[3], v[3], ax[3], w, del, rad; int nn; short nb[90]; } Ch;
static Ch ch[NC];
static void rotv(const float *a, float c, float s, const float *v, float *o) { float d = dot3(a, v) * (1 - c); o[0] = v[0] * c + (a[1] * v[2] - a[2] * v[1]) * s + a[0] * d; o[1] = v[1] * c + (a[2] * v[0] - a[0] * v[2]) * s + a[1] * d; o[2] = v[2] * c + (a[0] * v[1] - a[1] * v[0]) * s + a[2] * d; }
static float cloud[CH][CW][4], zb[H][W];
static double phi(double t) { if (t > TM) t = TM; if (t < 0) return .7 * t * 2 * M_PI; double u = t / TM; return 2 * M_PI * (.7 * t + 4.8 * TM * u * u * u * u / 4); }
static void cs(const float c[CH][CW][4], float x, float y, float *o) { x = clampf(x / 3.f - .5f, 0, CW - 1.01f); y = clampf(y / 3.f - .5f, 0, CH - 1.01f); int a = x, b = y; float fx = x - a, fy = y - b; for (int k = 0; k < 4; k++) o[k] = (c[b][a][k] * (1 - fx) + c[b][a + 1][k] * fx) * (1 - fy) + (c[b + 1][a][k] * (1 - fx) + c[b + 1][a + 1][k] * fx) * fy; }
static float *sky;
static void mksky(void) { sky = calloc(4096 * 4096 * 3, 4); uint32_t s = 11; // flat 4096^2 star field
  #pragma omp parallel for
  for (int y = 0; y < 4096; y++) for (int x = 0; x < 4096; x++) { float b = ((x - 2048) * .55f + (y - 2048) * .83f + 250) / 900.f, band = expf(-b * b), n = fbmo(x / 420.f, y / 420.f, 4, 6, .6f), du = sstep(.46f, .62f, fbmo(x / 260.f + 9, y / 260.f, 6, 6, .62f)) * expf(-b * b * 3), m = band * (.004f + .05f * powf(sstep(.38f, .80f, n), 1.4f)) * (1 - .85f * du); float *p = sky + (y * 4096 + x) * 3; p[0] = m; p[1] = m * .80f; p[2] = m * .80f; }
  for (int i = 0; i < 16000; i++) { float px = frand(&s) * 4096, py = frand(&s) * 4096, m = .03f + 1.8f * powf(frand(&s), 14), t = frand(&s), rd = .75f + .5f * (m > .6f);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3; x <= px + 3; x++) { if (y < 0 || x < 0 || y > 4095 || x > 4095) continue; float dx = x + .5f - px, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 4096 + x) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } } }
int main(int argc, char **argv) {
  day = load("earth_day.rgb", 4096, 2048, 3, 1); night = load("earth_night.rgb", 2048, 1024, 3, 1); cld = load("earth_clouds.g", 4096, 2048, 1, 0); spc = load("earth_spec.g", 2048, 1024, 1, 0);
  mksky(); Tex skt = {4096, 4096, 3, sky}; ct = cosf(.41f); st = sinf(.41f); norm3(KL);
  static uint8_t out[H][W][3]; int N = TOT * FPS, f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  uint32_t sd = 4242; L[0] = .15f; L[1] = .90f; L[2] = .40f; norm3(L);
  for (int i = 0; i < NC; i++) for (int tr = 0; tr < 400; tr++) { float p[3]; do { for (int c = 0; c < 3; c++) p[c] = frand(&sd) * 2 - 1; } while (dot3(p, p) > .96f); float md = 9; for (int j = 0; j < i; j++) { float d[3] = {p[0] - ch[j].s[0], p[1] - ch[j].s[1], p[2] - ch[j].s[2]}; md = fminf(md, dot3(d, d)); } float need = .035f + .21f * powf(vnoise(p[0] * 2 + 7, p[1] * 2 + 3, p[2] * 2), 1.6f); memcpy(ch[i].s, p, 12); if (md > need * need) break; }
  for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; float r = sqrtf(dot3(c->s, c->s)), k = dot3(c->s, L); for (int a = 0; a < 3; a++) { c->v[a] = c->s[a] * (1.0f + .5f * frand(&sd)) - L[a] * (.18f + .45f * frand(&sd)) + (frand(&sd) - .5f) * .55f; c->ax[a] = frand(&sd) - .5f; } norm3(c->ax);
    c->w = (.25f + 1.3f * frand(&sd) * frand(&sd)); c->del = .95f * (1 - k) * .5f + .35f * (1 - r); c->nn = 0; c->rad = .1f;
    typedef struct { float d; int j; } P; P ps[NC]; int m = 0; for (int j = 0; j < NC; j++) if (j != i) { float d[3] = {ch[j].s[0] - c->s[0], ch[j].s[1] - c->s[1], ch[j].s[2] - c->s[2]}; ps[m].d = dot3(d, d); ps[m++].j = j; }
    for (int a = 0; a < 60; a++) { int b = a; for (int q = a + 1; q < m; q++) if (ps[q].d < ps[b].d) b = q; P t = ps[a]; ps[a] = ps[b]; ps[b] = t; c->nb[c->nn++] = ps[a].j; } }
  // cell radius by sampling
  for (int i = 0; i < 400000; i++) { float p[3]; for (int c = 0; c < 3; c++) p[c] = frand(&sd) * 2 - 1; if (dot3(p, p) > 1) continue; int b = 0; float bd = 9; for (int j = 0; j < NC; j++) { float d[3] = {p[0] - ch[j].s[0], p[1] - ch[j].s[1], p[2] - ch[j].s[2]}, q = dot3(d, d); if (q < bd) { bd = q; b = j; } } ch[b].rad = fmaxf(ch[b].rad, sqrtf(bd) + .03f); }
  static float jr[NP_][8]; for (int i = 0; i < NP_; i++) for (int k = 0; k < 8; k++) jr[i][k] = frand(&sd);
  const float e1x = .87f, e1y = .50f, e2x = .50f, e2y = -.87f, sq = .42f; // orbit plane on screen; e2 = jet axis
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float t = T = (float)f / FPS, u = clampf(t / TM, 0, 1), q = t - TM, te = t - TB; int merged = q >= 0;
    steam = sstep(TM + .1f, TM + 5.0f, t); melt = sstep(TM + 3.0f, TB - .8f, t); rot = .60f - t * .010f;
    float fk = merged ? expf(-q * 1.5f) : 0, fk2 = te > 0 ? expf(-te * 2.2f) : 0, late = sstep(TM + 1, TB, t);
    pairI = merged ? 2.0f + 9 * expf(-q * 1.2f) + .4f * late - 1.5f * sstep(0, 2, te) : .10f + .75f * u * u; pcol[0] = merged ? .85f + .55f * late : .62f; pcol[1] = merged ? .92f - .22f * late : .80f; pcol[2] = merged ? 1.15f - .80f * late : 1.25f;
    float shake = 2.2f * sstep(7, TM, t) * !merged + 15 * expf(-fmaxf(q, 0) * 2.0f) * merged + 1.5f * late + 22 * fk2, shx = shake * sinf(t * 53), shy = shake * cosf(t * 41);
    float ex = 540 + shx, ey = 845 + 8 * sinf(t * .5f) + shy, R = 232 * (1 + .10f * sstep(0, TM, t) + .06f * late);
    float px = 610 + shx * .6f, py = 1425 + shy * .6f, sep = 132 + 235 * powf(1 - u, .55f), RS = 32 + 32 * u * u;
    memset(img, 0, sizeof img); double ph = phi(t);
    float tide = sstep(.80f, 1, u);
    float cr = merged ? 30 + 560 * powf(q / (TB - TM), .75f) + (te > 0 ? 420 * te + 60 * te * te : 0) : 0, cage = clampf(q / (TB - TM), 0, 1.4f), thin = 1 - .95f * sstep(.3f, 3.2f, te);
    float s0x = px + (cosf(ph) * e1x + sinf(ph) * sq * e2x) * sep * .5f, s0y = py + (cosf(ph) * e1y + sinf(ph) * sq * e2y) * sep * .5f, s1x = 2 * px - s0x, s1y = 2 * py - s0y;
    // ---- sky: lensing by both stars + gravitational-wave ripples (visible, greatly exaggerated)
    #pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float X = x + .5f, Y = y + .5f, ox = 0, oy = 0, dim = 1; if (!merged) { float te2 = RS * 1.7f; te2 *= te2; for (int k = 0; k < 2; k++) { float dx = X - (k ? s1x : s0x), dy = Y - (k ? s1y : s0y), d2 = dx * dx + dy * dy + 40; ox -= dx * te2 / d2; oy -= dy * te2 / d2; } }
      float dx = X - px, dy = Y - py, a = dx * e1x + dy * e1y, b = (dx * e2x + dy * e2y) / sq, r = sqrtf(a * a + b * b) + 1, tr = t - r / 620.f, wv = 0;
      if (tr < TM + .05f && r > 60) { float th = atan2f(b, a), A = (.25f + .75f * powf(clampf(tr / TM, 0, 1), 2)) * sstep(60, 200, r) * expf(-r / 900.f) * sstep(TM + .05f, TM - .1f, tr); float c = cosf(2 * th - 2 * (float)fmod(phi(tr), 2 * M_PI)); wv = A * c; ox += dx / r * wv * 16; oy += dy / r * wv * 16; float g = powf(.5f + .5f * c, 5) * A * (.17f - .07f * clampf(tr / TM, 0, 1)); img[y][x][0] += g * .45f; img[y][x][1] += g * .75f; img[y][x][2] += g * 1.25f; }
      float c3[3]; samp(&skt, (X + ox + 1500 - t * 5) / 4096, (Y + oy + 1000) / 4096, c3); dim = 1 - .75f * sstep(TM, TM + 3, t); for (int c = 0; c < 3; c++) img[y][x][c] += c3[c] * dim * 1.2f;
    }
    // ---- the two stars (motion-blurred), glow, tidal streams
    if (!merged) { int ns = STEP == 1 ? 5 : 2;
      for (int sb = 0; sb < ns; sb++) { double pp = phi(t + sb * .6 / FPS / ns); int ord = sinf(pp) > 0; // far one first
        for (int k = 0; k < 2; k++) { int w = ord ? k : 1 - k; float sg = w ? -1 : 1, dp = -sg * sinf(pp), cx = px + sg * (cosf(pp) * e1x + sinf(pp) * sq * e2x) * sep * .5f, cy = py + sg * (cosf(pp) * e1y + sinf(pp) * sq * e2y) * sep * .5f, rs = RS * (1 + .10f * dp);
          float tx = px - cx, ty = py - cy, tl = sqrtf(tx * tx + ty * ty) + 1e-3f; tx /= tl; ty /= tl;
          #pragma omp parallel for
          for (int y = (int)fmaxf(0, cy - rs * 9); y < (int)fminf(H, cy + rs * 9); y++) for (int x = (int)fmaxf(0, cx - rs * 9); x < (int)fminf(W, cx + rs * 9); x++) { float dx = x + .5f - cx, dy = y + .5f - cy, al = dx * tx + dy * ty, ac = -dx * ty + dy * tx; float se = 1 + .42f * tide * (al > 0 ? 1.35f : .8f); al /= se; ac *= 1 + .18f * tide; float d = sqrtf(al * al + ac * ac) / rs;
            float g = (.50f * expf(-(d - 1) * 2.6f) + .10f * expf(-(d - 1) * .62f)) * (d > 1 ? 1 : 0) * sstep(9, 6, d) * (.75f + .9f * u); img[y][x][0] += g * .55f / ns; img[y][x][1] += g * .80f / ns; img[y][x][2] += g * 1.35f / ns;
            if (d < 1.03f) { float nz = sqrtf(fmaxf(0, 1 - d * d)), nx = al / rs, ny = ac / rs, n = fbmo(nx * 3.2f + w * 9, ny * 3.2f + t * .3f, nz * 3.2f, 5, .6f), ck = sstep(.05f, 0, fabsf(fbmo(nx * 5 + 3, ny * 5 + w * 7, nz * 5 + t * .4f, 4, .55f) - .5f)); float v = .45f + 1.5f * (n - .3f) + .5f * powf(1 - nz, 2) + ck * (.35f + 1.0f * tide), cov = clampf((1.0f - d) * rs + .5f, 0, 1) / ns; float c3[3] = {v * (.62f + .5f * tide), v * .86f, v * 1.35f}; for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + c3[c] * 1.25f * cov; } } } }
      if (tide > 0) for (int i = 0; i < 7000; i++) { float *j = jr[i], sg = i & 1 ? 1 : -1, lag = j[0] * 5.2f * tide, rr = sep * (.62f + lag * .20f + .07f * (j[1] - .5f) * (1 + lag)), an = ph - lag + (j[2] - .5f) * .35f, a = cosf(an) * rr * sg, b = sinf(an) * rr * sg * sq; float br = tide * (.10f + .5f * j[3] * j[3]) * expf(-lag * .35f); splat(px + a * e1x + b * e2x, py + a * e1y + b * e2y, 1.3f + 1.6f * j[4], br * 1.0f, br * .75f, br * .95f); }
    } else {
      // ---- jets along the orbit axis
      float jl = 2600 * sstep(.05f, 1.1f, q), ja = sstep(.05f, .4f, q) * (.30f + .9f * expf(-q * .16f));
      #pragma omp parallel for
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x + .5f - px, dy = y + .5f - py, al = dx * e2x + dy * e2y, ac = dx * e1x + dy * e1y, m = fabsf(al); if (m > jl) continue; float wd = 7 + m * .050f, p = ac / wd; if (fabsf(p) > 5) continue;
        float n = fbmo(ac / wd * 1.1f + 4, al / 90.f - (al > 0 ? 1 : -1) * t * 9, 3, 4, .6f), core = expf(-p * p * 2.2f), hal = expf(-fabsf(p) * 1.3f), g = ja * (core * (.55f + 1.3f * n) + .30f * hal * (.4f + n)) * expf(-m / 1700.f) * sstep(0, 60, jl - m); img[y][x][0] += g * .62f; img[y][x][1] += g * .72f; img[y][x][2] += g * 1.45f; }
      // ---- kilonova cloud, ray-marched at 1/3 size
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = 0; y < CH; y++) for (int x = 0; x < CW; x++) { float dx = (x * 3 + 1.5f - px) / cr, dy = (y * 3 + 1.5f - py) / cr, d2 = dx * dx + dy * dy, *o = cloud[y][x]; o[0] = o[1] = o[2] = 0; o[3] = 1; if (d2 > 1.35f) continue; float zm = sqrtf(1.36f - d2); const int S = 26; float ds = 2 * zm / S, jt = (hsh(x * 7919u + y * 104729u) & 255) / 255.f;
        for (int s = 0; s < S && o[3] > .02f; s++) { float z = zm - (s + jt) * ds, r = sqrtf(d2 + z * z), n0 = fbmo(dx * 2.3f + 3, dy * 2.3f + 1, z * 2.3f + t * .03f, 3, .55f), re = r / (.78f + .50f * n0); if (re > 1) continue;
          float n = fbmo(dx * 5.5f + n0 * 2 + 7, dy * 5.5f + n0 * 1.4f, z * 5.5f - t * .05f, 5, .62f), fil = powf(sstep(.40f, .74f, n), 1.6f), sh = expf(-powf((re - .84f) / .13f, 2)), den = sstep(1, .93f, re) * (sh * 1.5f + .30f) * (.03f + 2.4f * fil) * thin;
          float hot = clampf(1.10f - re * .85f - cage * .38f + 1.5f * (n - .52f), 0, 1); // blue-white core -> gold -> red
          float cr_ = 1.30f, cg = .13f + .85f * hot, cb = .03f + 1.25f * hot * hot * hot; if (hot > .72f) cr_ = 1.30f - (hot - .72f) * 1.5f;
          float a = 1 - expf(-den * ds * 5.5f), e = (.16f + 1.15f * hot * hot + .25f * hot) * (1.35f - .35f * cage) * a * o[3]; o[0] += cr_ * e; o[1] += cg * e; o[2] += cb * e; o[3] *= 1 - a; } }
      #pragma omp parallel for
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float o[4]; cs(cloud, x + .5f, y + .5f, o); float dx = x + .5f - px, dy = y + .5f - py, d = sqrtf(dx * dx + dy * dy); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (.25f + .75f * o[3]) + o[c]; 
        float g = (.75f * expf(-d / (50 + cr * .16f)) * (1.2f - .6f * cage) + .10f * expf(-d / (cr * .9f + 60))) * (.25f + .75f * thin); img[y][x][0] += g * pcol[0]; img[y][x][1] += g * pcol[1] * .9f; img[y][x][2] += g * pcol[2] * .9f; }
    }
    // ---- vapour torn off Earth, blown away from the blast
    float tail = sstep(TM + 1.5f, TM + 9, t) * (1 - .6f * sstep(.5f, 3, te));
    if (tail > 0) { float ux = -L[0], uy = -L[1], ul = hypotf(ux, uy); ux /= ul; uy /= ul;
      #pragma omp parallel for
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = (x - ex) / R, dy = (y - ey) / R, a = dx * ux + dy * uy, b = -dx * uy + dy * ux; if (a < -1.1f) continue; float wd = 1.02f + .24f * fmaxf(a, 0), p = b / wd; if (fabsf(p) > 1.6f) continue;
        float body = expf(-powf(fabsf(p), 4) * 1.4f) * expf(-fmaxf(a, 0) * .55f) * sstep(-1, .5f, a), s = fbmo(b * 3.4f + 5, a * .8f - t * 2.6f, 3, 5, .6f), s2 = fbmo(b * 9 + 5, a - t * 3.8f, 8, 4, .6f), v = tail * body * sstep(.32f, .78f, s * .65f + s2 * .35f) * .85f, hot = melt * (1 - sstep(0, 2.6f, a));
        img[y][x][0] += v * (.80f + .75f * hot); img[y][x][1] += v * (.60f - .10f * hot); img[y][x][2] += v * (.50f - .38f * hot); } }
    // ---- Earth
    if (te <= 0) {
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = (int)(ey - R * 1.4f); y < (int)(ey + R * 1.4f); y++) for (int x = (int)fmaxf(0, ex - R * 1.4f); x < (int)fminf(W, ex + R * 1.4f); x++) { float X = (x + .5f - ex) / R, Y = (y + .5f - ey) / R, d[3] = {X, Y, -KCAM}; norm3(d); float b = KCAM * d[2], disc = b * b - (KCAM * KCAM - 1), rr = sqrtf(X * X + Y * Y), lim = 1 / sqrtf(1 - 1 / (KCAM * KCAM));
        if (disc > 0) { float s = -b - sqrtf(disc), n[3] = {d[0] * s, d[1] * s, KCAM + d[2] * s}, col[3], vz = -dot3(n, d); surf(n, n, vz, col); float cov = clampf((lim - rr) * R, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov; }
        float rn = rr / lim; if (rn > .985f && rn < 1.35f) { float nk = (X * KL[0] + Y * KL[1]) / rr, np = (X * L[0] + Y * L[1]) / rr, g = expf(-(rn - .985f) / (.022f + .05f * steam)), gk = g * powf(clampf(nk * 1.1f + .14f, 0, 1), 1.2f) * (1 - steam), gp = g * powf(clampf(np * 1.0f + .2f, 0, 1), 1.2f) * fminf(pairI, 2.5f) * .6f; img[y][x][0] += gk * .12f + gp * pcol[0]; img[y][x][1] += gk * .35f + gp * pcol[1] * .75f; img[y][x][2] += gk * .85f + gp * pcol[2] * .8f; } }
    } else {
      { float w = R * (1.0f + .55f * te), am = 1.4f * expf(-te * .75f); // hot gas between the blocks
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = (x - ex) / w, dy = (y - ey) / w, d2 = dx * dx + dy * dy; if (d2 > 6) continue; float n = fbmo(dx * 2.5f + 3, dy * 2.5f + te * .3f, 5, 5, .6f), g = am * expf(-d2 * 1.5f) * (.25f + 1.5f * sstep(.35f, .7f, n)); img[y][x][0] += g * 1.3f; img[y][x][1] += g * .42f; img[y][x][2] += g * .08f; } }
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) zb[y][x] = -99;
      static float cp[NC][3], cc[NC], cs_[NC]; for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; float s = fmaxf(0, te - c->del), dsp = .08f * s + .085f * powf(s, 1.8f); for (int a = 0; a < 3; a++) cp[i][a] = c->s[a] + c->v[a] * dsp; float an = c->w * powf(s, 1.3f) * .55f; cc[i] = cosf(an); cs_[i] = -sinf(an); }
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = 0; y < H; y++) for (int i = 0; i < NC; i++) { Ch *c = &ch[i]; float zz = KCAM - cp[i][2]; if (zz < .8f) continue; float ps = KCAM / zz * R, sx = ex + cp[i][0] * ps, sy = ey + cp[i][1] * ps, sr = c->rad * ps * 1.1f; if (fabsf(y + .5f - sy) > sr) continue; int xa = (int)fmaxf(0, sx - sr), xb = (int)fminf(W - 1, sx + sr);
        for (int x = xa; x <= xb; x++) { float dw[3] = {(x + .5f - ex) / R, (y + .5f - ey) / R, -KCAM}, ow[3] = {-cp[i][0], -cp[i][1], KCAM - cp[i][2]}, o[3], d[3]; norm3(dw); rotv(c->ax, cc[i], cs_[i], ow, o); rotv(c->ax, cc[i], cs_[i], dw, d); for (int a = 0; a < 3; a++) o[a] += c->s[a]; // chunk-local = original Earth coordinates
          float b = dot3(o, d), q0 = dot3(o, o) - 1, disc = b * b - q0; if (disc < 0) continue; float sd_ = sqrtf(disc), t0 = -b - sd_, t1 = -b + sd_; int hit = -1; 
          for (int k = 0; k < c->nn && t0 < t1; k++) { float *sj = ch[c->nb[k]].s, n[3] = {sj[0] - c->s[0], sj[1] - c->s[1], sj[2] - c->s[2]}, md[3] = {(sj[0] + c->s[0]) * .5f - o[0], (sj[1] + c->s[1]) * .5f - o[1], (sj[2] + c->s[2]) * .5f - o[2]}, dn = dot3(d, n), h = dot3(md, n); if (fabsf(dn) < 1e-7f) { if (h < 0) t1 = -1; continue; } float tt = h / dn; if (dn < 0) { if (tt > t0) { t0 = tt; hit = k; } } else if (tt < t1) t1 = tt; }
          if (t0 >= t1 || t0 < 0) continue; float zw = KCAM + dw[2] * t0; if (zw < zb[y][x]) continue; float p[3] = {o[0] + d[0] * t0, o[1] + d[1] * t0, o[2] + d[2] * t0}, col[3], nl[3], nw[3];
          if (hit < 0) { memcpy(nl, p, 12); rotv(c->ax, cc[i], -cs_[i], nl, nw); surf(nl, nw, -dot3(nw, dw), col); }
          else { float *sj = ch[c->nb[hit]].s; for (int a = 0; a < 3; a++) nl[a] = sj[a] - c->s[a]; norm3(nl); rotv(c->ax, cc[i], -cs_[i], nl, nw); { float g0 = fbmo(p[0] * 13, p[1] * 13, p[2] * 13, 4, .6f); nl[0] += 2.6f * (fbmo(p[0] * 13 + .25f, p[1] * 13, p[2] * 13, 4, .6f) - g0) * -3; nl[1] += 2.6f * (fbmo(p[0] * 13, p[1] * 13 + .25f, p[2] * 13, 4, .6f) - g0) * -3; nl[2] += 2.6f * (fbmo(p[0] * 13, p[1] * 13, p[2] * 13 + .25f, 4, .6f) - g0) * -3; norm3(nl); } rotv(c->ax, cc[i], -cs_[i], nl, nw); float r = sqrtf(dot3(p, p)), n = fbmo(p[0] * 9 + 3, p[1] * 9, p[2] * 9, 5, .6f), ck = sstep(.06f, 0, fabsf(fbmo(p[0] * 7 + 20, p[1] * 7, p[2] * 7, 5, .55f) - .5f)), age = fmaxf(0, te - c->del); float h = clampf(1.28f - r * .98f + (n - .5f) * 1.5f - age * .06f, 0, 1.15f) * sstep(1.0f, .93f, r + (n - .5f) * .06f); float lp = clampf(dot3(nw, L) * .8f + .2f, 0, 1), lk = clampf(dot3(nw, KL), 0, 1), em = .10f * h + .95f * h * h * h + ck * 1.1f * h, rk = .05f + .10f * n; 
            col[0] = em * 1.35f + rk * (lk + lp * pairI * pcol[0]) * .8f; col[1] = em * (.14f + .50f * h) + rk * .8f * (lk + lp * pairI * pcol[1]) * .8f; col[2] = em * (.01f + .28f * h * h * h) + rk * .65f * (lk + lp * pairI * pcol[2]) * .8f; }
          zb[y][x] = zw; for (int a = 0; a < 3; a++) img[y][x][a] = col[a]; } }
      for (int i = 0; i < NP_; i++) { float *j = jr[i], z = j[0] * 2 - 1, a = j[1] * 2 * PI, rr = sqrtf(1 - z * z), d[3] = {cosf(a) * rr, sinf(a) * rr, z}, s = te - .9f * (1 - dot3(d, L)) * .5f; if (s < 0) continue; float sp = .25f + 1.5f * j[2] * j[2], ds = .25f * s + .30f * powf(s, 1.6f), p[3]; for (int c = 0; c < 3; c++) p[c] = d[c] * (.9f + sp * ds) - L[c] * .35f * ds * j[3]; float zz = KCAM - p[2]; if (zz < 1) continue; float ps = KCAM / zz * R, X = ex + p[0] * ps, Y = ey + p[1] * ps; if (X < 0 || Y < 0 || X >= W || Y >= H || zb[(int)Y][(int)X] > p[2]) continue; float br = (.25f + .9f * j[4]) * expf(-s * .22f), sz = (.9f + 2.6f * j[5] * j[5] * j[5]) * KCAM / zz; splat(X, Y, sz, br * 1.4f, br * (.35f + .35f * j[6]), br * .08f); }
    }
    // ---- blast front rolling over Earth, flashes
    if (te > -1.2f) { float a = sstep(-1.2f, .6f, te) * .7f * (1 - sstep(.8f, 3, te));
      #pragma omp parallel for
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float o[4]; cs(cloud, x + .5f, y + .5f, o); float k = a * (1 - o[3]) * sstep(560, 1050, y + 0.f + 120 * te * 0); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - k * .55f) + o[c] * k * .55f; } }
    if (fk > .01f || fk2 > .01f) { float w = 260 + 1500 * fmaxf(q, 0), w2 = R * (1.0f + 2.2f * fmaxf(te, 0));
      #pragma omp parallel for
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x - px, dy = y - py, g = 4.5f * fk * fk * expf(-(dx * dx + dy * dy) / (w * w)) + .9f * powf(fk, 5); float hx = x - (ex + L[0] * R * .9f), hy = y - (ey + L[1] * R * .9f), h = 2.6f * fk2 * expf(-(hx * hx + hy * hy) / (w2 * w2)); img[y][x][0] += g * .95f + h * 1.1f; img[y][x][1] += g + h * .75f; img[y][x][2] += g * 1.15f + h * .40f; } }
    // ---- bloom + tone map
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += fminf(fmaxf(0, img[y * 4 + j][x * 4 + i][c] - .8f), 3); bl[y][x][c] = s / 16; }
    for (int p = 0; p < 3; p++) { int rd = 3 + p * 4;
      for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) s += bl[y][i + rd][c]; if (i - rd - 1 >= 0) s -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = s / (2 * rd + 1); } }
      for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) s += bt[i + rd][x][c]; if (i - rd - 1 >= 0) s -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = s / (2 * rd + 1); } } }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float fx = clampf(x / 4.f - .375f, 0, W / 4 - 1.01f), fy = clampf(y / 4.f - .375f, 0, H / 4 - 1.01f); int x0 = fx, y0 = fy; float ax = fx - x0, ay = fy - y0, vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - .3f * (vx * vx + vy * vy);
      float gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .012f;
      for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax) + bl[y0][x0 + 1][c] * ax) * (1 - ay) + (bl[y0 + 1][x0][c] * (1 - ax) + bl[y0 + 1][x0 + 1][c] * ax) * ay;
        float v = (img[y][x][c] + b * 1.1f) * vig; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
