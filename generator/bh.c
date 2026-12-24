// "What if a black hole swallowed Earth?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Light around the hole is traced with the Schwarzschild photon equation u'' = -u + 1.5 u^2 (rs = 1), tabulated by viewing angle.
// Story time t: distance = 1e7 km*(1-t/23.5)^1.73. Video = 3.2 s climax + 0.5 s rewind + story.
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define TOT 41.3f
#define COLD 3.2f
#define OF 3.7f
#define CS 22.3f    // cold open starts at this story time
#define TC 31.2f    // cut to the safe Earth
#define NA 5000
#define NF 2400
#define DF 0.0046f
#define NS 60000
static float LX, LY, LZ;
static float tab[NA][NF], pinf[NA]; static short pend[NA];
static const float D = 30, AM = 1.25f;
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static void build(void) {
  #pragma omp parallel for
  for (int i = 0; i < NA; i++) { float q = (i + .5f) / NA, al = AM * q * q; double u = 1 / D, v = u / tan(al), h = DF; int k = 0; pinf[i] = -1;
    for (; k < NF; k++) { tab[i][k] = u; if (u > 1) break; if (u <= 0) { pinf[i] = k * DF; break; }
      #define A(U) (-(U) + 1.5 * (U) * (U))
      double k1 = v, l1 = A(u), k2 = v + h / 2 * l1, l2 = A(u + h / 2 * k1), k3 = v + h / 2 * l2, l3 = A(u + h / 2 * k2), k4 = v + h * l3, l4 = A(u + h * k3); u += h / 6 * (k1 + 2 * k2 + 2 * k3 + k4); v += h / 6 * (l1 + 2 * l2 + 2 * l3 + l4); }
    pend[i] = k; }
}
static float *sky; // 4096x2048 rgb
static void mksky(void) { sky = calloc(4096 * 2048 * 3, 4); uint32_t s = 7;
  #pragma omp parallel for
  for (int y = 0; y < 2048; y++) for (int x = 0; x < 4096; x++) { float la = (.5f - (y + .5f) / 2048) * PI, lo = (x + .5f) / 4096 * 2 * PI, X = cosf(la) * cosf(lo), Y = sinf(la), Z = cosf(la) * sinf(lo);
    float b = X * .35f + Y * .72f + Z * .60f, band = expf(-b * b * 26), n = fbmo(X * 4, Y * 4, Z * 4, 6, .6f), du = sstep(.46f, .62f, fbmo(X * 6 + 9, Y * 6, Z * 6, 6, .62f)) * expf(-b * b * 90), m = band * (.006f + .085f * powf(sstep(.38f, .80f, n), 1.4f)) * (1 - .85f * du); float *p = sky + (y * 4096 + x) * 3; p[0] = m * 1.0f + .0015f; p[1] = m * .84f + .0015f; p[2] = m * .74f + .0025f; }
  for (int i = 0; i < 52000; i++) { float z = frand(&s) * 2 - 1, lo = frand(&s) * 2 * PI, la = asinf(z), X = cosf(la) * cosf(lo), Zz = cosf(la) * sinf(lo), b = X * .35f + z * .72f + Zz * .60f; if (frand(&s) > .30f + .7f * expf(-b * b * 14)) continue;
    float m = .018f + 1.9f * powf(frand(&s), 18), t = frand(&s), px = lo / (2 * PI) * 4096, py = (.5f - la / PI) * 2048, sx = 1 / fmaxf(cosf(la), .1f), rd = .55f + .30f * (m > 1);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3 * sx; x <= px + 3 * sx; x++) { if (y < 0 || y > 2047) continue; float dx = (x + .5f - px) / sx, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 4096 + ((x + 4096) & 4095)) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } } }
static void heatcol(float T, float I, float *o) { // glowing gas: orange -> white
  T = clampf(T, 0, 1.8f); o[0] += I * (1.0f); o[1] += I * clampf(.16f + .55f * T, 0, 1.05f); o[2] += I * clampf(-.12f + .52f * T, 0.01f, 1.25f); }
static uint64_t rs_ = 88172645463325252ull; static float rnd(void) { rs_ ^= rs_ << 13; rs_ ^= rs_ >> 7; rs_ ^= rs_ << 17; return (float)((rs_ * 2685821657736338717ull) >> 40) / 16777216.f; }
static float gau(void) { return sqrtf(-2 * logf(rnd() + 1e-6f)) * cosf(2 * PI * rnd()); }
typedef struct { float tr, a, dphi, off, sz, br, sp, z; } S_;
static S_ st_[NS];
int main(int argc, char **argv) {
  Tex day = load("earth_day.rgb", 4096, 2048, 3, 1), night = load("earth_night.rgb", 2048, 1024, 3, 1);
  Tex cld = load("earth_clouds.g", 4096, 2048, 1, 0), spc = load("earth_spec.g", 2048, 1024, 1, 0);
  build(); mksky(); Tex skt = {4096, 2048, 3, sky};
  static uint8_t out[H][W][3]; static float acc[H][W][3];
  int N = (int)(TOT * FPS + .5f), f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  uint32_t seed = 31; for (int i = 0; i < NS; i++) { S_ *p = &st_[i]; p->tr = 20.2f + 7.0f * powf(rnd(), .8f); p->a = rnd(); p->off = clampf(gau() * .36f, -1, 1); p->sz = rnd(); float cl = vnoise(p->tr * 5, p->off * 3, 4) * vnoise(p->tr * 14, p->off * 6, 9); p->br = (.15f + 3.2f * cl) * (.4f + .9f * rnd()); p->sp = 3.0f + 1.6f * rnd(); p->dphi = rnd(); p->z = gau() * .4f; }
  { float l = sqrtf(.72f * .72f + .42f * .42f + .56f * .56f); LX = -.72f / l; LY = .10f / l; LZ = .60f / l; l = sqrtf(LX * LX + LY * LY + LZ * LZ); LX /= l; LY /= l; LZ /= l; }
  const float ct = cosf(.41f), st = sinf(.41f);
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float tv0 = (float)f / FPS; int sub = (tv0 < COLD && STEP == 1) ? 2 : 1; memset(acc, 0, sizeof acc); float tshow = 0, mR = 0, mX = 0, mY = 0;
    for (int sb = 0; sb < sub; sb++) {
    float tv = tv0 + sb * .5f / FPS / 1.0f, t = tv < COLD ? CS + tv : tv < OF ? (CS + COLD) * powf(1 - (tv - COLD) / (OF - COLD), 1.6f) : tv - OF; tshow = t;
    int safe = t >= TC; float ts = safe ? t - TC : t, tf = safe ? 0 : t;
    float pull = sstep(0, 23, tf), disk = sstep(22.0f, 27.0f, tf) * (1 - .55f * sstep(29, 31.2f, tf)), rend = sstep(16.5f, 22.5f, tf), emit = clampf((tf - 20.2f) / 7.0f, 0, 1), crack = sstep(12.5f, 21, tf), surge = sstep(5, 17, tf);
    float SR = 34 + 92 * powf(pull, 1.5f) + 10 * sstep(24, 31, tf);     // shadow radius, px
    float shake = safe ? 0 : 1.2f * surge + 5 * rend * (1 - sstep(27, 29, tf)); float shx = shake * sinf(t * 47), shy = shake * cosf(t * 39);
    float bx = 540 + 16 * sinf(t * .21f) + shx, by = 830 + shy, foc = SR * D / 2.6f; mR = safe ? 0 : SR; mX = bx; mY = by;
    float inc = (83.5f - 7 * sstep(20, 31, tf)) * PI / 180, roll = .10f + .05f * sinf(t * .13f);
    float yaw = 1.05f + t * .012f;
    // disk normal in camera frame (x right, y up, z toward camera)
    float nx0 = 0, ny0 = sinf(inc), nz0 = cosf(inc), nx = nx0 * cosf(roll) - ny0 * sinf(roll), ny = nx0 * sinf(roll) + ny0 * cosf(roll), nz = nz0;
    float e1x = 0, e1y = 0, e1z = 1; // hole -> camera
    // disk azimuth basis
    float ax = 1 - nx * nx, ay = -nx * ny, az = -nx * nz, al_ = sqrtf(ax * ax + ay * ay + az * az); ax /= al_; ay /= al_; az /= al_; float cx_ = ny * az - nz * ay, cy_ = nz * ax - nx * az, cz_ = nx * ay - ny * ax;
    memset(img, 0, sizeof img);
    if (!safe) {
    #pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float X = x + .5f - bx, Y = -(y + .5f - by), rr = sqrtf(X * X + Y * Y) + 1e-4f, al = atanf(rr / foc), e2x = X / rr, e2y = Y / rr;
      float fi = sqrtf(fminf(al / AM, .9998f)) * NA - .5f; int i = clampf(fi, 0, NA - 2); float w = clampf(fi - i, 0, 1), c[3] = {0, 0, 0}, tr = 1;
      if (disk > .001f) { float A = e1x * nx + e1y * ny + e1z * nz, B = e2x * nx + e2y * ny, p0 = atan2f(-A, B); if (p0 < 0) p0 += PI; 
        for (int k = 0; k < 3 && tr > .02f; k++) { float ph = p0 + k * PI, kk = ph / DF; int j = kk; int same = pend[i] > j + 1 && pend[i + 1] > j + 1; if (pend[i] <= j + 1 && pend[i + 1] <= j + 1) break; if (j + 1 >= NF) break;
          float wj = kk - j, u0 = tab[i][j] + (tab[i][j + 1] - tab[i][j]) * wj, u1 = tab[i + 1][j] + (tab[i + 1][j + 1] - tab[i + 1][j]) * wj, u = same ? u0 + (u1 - u0) * w : pend[i] > j + 1 ? u0 : u1; if (u < 1 / 14.f) continue; float r = 1 / u;
          float rin = 2.6f, rout = 6.0f + 5.2f * sstep(22, 28, tf); if (r < rin || r > rout) continue;
          float qx = cosf(ph) * e1x + sinf(ph) * e2x, qy = cosf(ph) * e1y + sinf(ph) * e2y, qz = cosf(ph), ca = qx * ax + qy * ay + qz * az, sa = qx * cx_ + qy * cy_ + qz * cz_;
          float om = 5.2f * powf(r, -1.5f), v = 0; for (int q = 0; q < 2; q++) { float cyc = 5, pt = t / cyc + q * .5f, fr = pt - floorf(pt), T = (fr - .5f) * cyc, an = om * T * 2.2f, cA = ca * cosf(an) + sa * sinf(an), sA = sa * cosf(an) - ca * sinf(an), wt = 1 - fabsf(2 * fr - 1); v += wt * fbmo(cA * r * .55f + 7 * q, sA * r * .55f, r * 2.3f, 6, .62f); }
          float ed = sstep(rin, rin + .7f, r) * sstep(rout, rout - 3.2f, r), dens = ed * sstep(.30f, .62f, v + .10f * sinf(r * 5.1f) * .5f) ;
          float beta = sqrtf(.5f / (r - 1)), los = (-sa * ax + ca * cx_) * 0; { float vx = -sa * ax + ca * cx_, vy = -sa * ay + ca * cy_, vz = -sa * az + ca * cz_; (void)vx; (void)vy; los = beta * vz * 1.0f; }
          float g = sqrtf(fmaxf(1 - 1.5f / r, .02f)) / (1 - los), T = 1.75f * powf(rin / r, .75f) * g, I = disk * dens * 3.5f * powf(rin / r, 1.6f) * powf(g, 2.6f) * (.45f + 1.1f * v); float o[3] = {0, 0, 0}; heatcol(T, I, o);
          for (int z = 0; z < 3; z++) c[z] += tr * o[z]; tr *= 1 - .8f * dens * disk; } }
      if (pinf[i] > 0 || pinf[i + 1] > 0) { int esc = pinf[i] > 0 && pinf[i + 1] > 0; float p = esc ? pinf[i] + (pinf[i + 1] - pinf[i]) * w : pinf[i] > 0 ? pinf[i] : pinf[i + 1]; float cp = cosf(p), sp = sinf(p), dx = sp * e2x, dy = sp * e2y, dz = cp;
        float vx = dx * cosf(yaw) + dz * sinf(yaw), vz = -dx * sinf(yaw) + dz * cosf(yaw), s3[3]; samp(&skt, atan2f(vz, vx) / (2 * PI) + 1, .5f - asinf(clampf(dy, -1, 1)) / PI, s3); float dm = 1 - .45f * disk; if (!esc) dm *= pinf[i] > 0 ? 1 - w : w; for (int z = 0; z < 3; z++) c[z] += tr * dm * s3[z]; }
      for (int z = 0; z < 3; z++) img[y][x][z] = c[z];
    } } else {
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float X = (x - 540) / 1300.f, Y = -(y - 960) / 1300.f, l = 1 / sqrtf(X * X + Y * Y + 1), dx = X * l, dy = Y * l, dz = -l, ya = yaw + ts * .004f, vx = dx * cosf(ya) + dz * sinf(ya), vz = -dx * sinf(ya) + dz * cosf(ya); samp(&skt, atan2f(vz, vx) / (2 * PI) + 1, .5f - asinf(dy) / PI, img[y][x]); } }
    // ---- Earth
    float ex = 540 + shx - 6 * sinf(t * .3f), ey = safe ? 980 + 6 * sinf(ts * .5f) : 1370 - 70 * sstep(4, 21, tf) - 50 * emit + shy, R = (safe ? 285 : 250) * (1 + (safe ? .03f * ts / 6 : .05f * sstep(0, 14, tf)));
    R *= 1 - .22f * emit; if (emit > .97f) R = 0; float level = 1.25f - 2.75f * emit, el = 1 + .05f * surge + .26f * rend * rend + .10f * emit, inv = powf(el, -.45f), tide = safe ? 0 : .10f * surge;
    float dgl = disk * .9f; // warm light from the disk on top
    if (R > 3) {
      // air and water lifted off toward the hole
      float lift = surge * (1 - .6f * rend) * .5f * sstep(.22f, 0, emit); if (lift > .01f && !safe) {
        float top = ey - R * el * .70f, len = top - by - SR; 
        #pragma omp parallel for
        for (int y = (int)fmaxf(0, by); y < (int)top; y++) for (int x = 200; x < 880; x++) { float q = (top - y) / fmaxf(len, 1); if (q > 1.05f) continue; float hw = R * .55f * powf(1 - fminf(q, 1), 1.3f) + 9, mid = ex + (bx - ex) * q + 24 * sinf(q * 4 + t * .8f) * q, a = (x - mid) / hw; if (fabsf(a) > 1.8f) continue; float v = expf(-a * a * 1.6f) * sstep(.30f, .75f, fbmo(a * 2.2f, q * 3 + t * 1.3f, 2, 5, .62f)) * lift * (1 - .55f * q)  * sstep(0, .5f + .5f * surge, 1.05f - q + surge - .4f); img[y][x][0] += v * (.50f + .7f * rend); img[y][x][1] += v * (.62f - .1f * rend); img[y][x][2] += v * (.78f - .5f * rend); }
      }
    }
    if (R > 3) {
      float rot = (safe ? .56f : .60f) - t * .006f;
      #pragma omp parallel for schedule(dynamic, 16)
      for (int y = (int)fmaxf(0, ey - R * el * 1.5f); y < (int)fminf(H, ey + R * el * 1.4f); y++) for (int x = (int)fmaxf(0, ex - R * 1.35f); x < (int)fminf(W, ex + R * 1.35f); x++) {
        float dy = (y + .5f - ey) / (R * el), tip = clampf(-dy, 0, 1.3f), nar = inv * (1 - .20f * rend * powf(tip, 1.6f)), dx = (x + .5f - ex) / (R * nar), r2 = dx * dx + dy * dy, rr = sqrtf(r2), up = -dy / fmaxf(rr, .001f), rw = 1 + tide * up * up, col[3] = {0, 0, 0}; 
        dx /= rw; dy /= rw; r2 = dx * dx + dy * dy; rr = sqrtf(r2);
        if (r2 < 1) {
          float z = sqrtf(1 - r2), qx = dx * ct + dy * st, qy = -dx * st + dy * ct, lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, z), U = lon / (2 * PI) + rot, V = .5f - lat / PI, dc[3], nc[3], cl, sp; samp(&day, U, V, dc); samp(&night, U, V, nc); samp(&cld, U + t * .0008f, V, &cl); samp(&spc, U, V, &sp);
          float gx = cosf(lat) * sinf(U * 2 * PI), gz = cosf(lat) * cosf(U * 2 * PI), gy = sinf(lat), ndl = dx * LX + dy * LY + z * LZ, lam = clampf(ndl * .92f + .08f, 0, 1); lam *= 1.3f - .3f * lam;
          float nu = clampf(-dy, 0, 1); cl = clampf(cl * .92f, 0, 1);
          float fl = surge * sstep(.50f, .75f, fbmo(gx * 5, gy * 5 + t * .05f, gz * 5, 5, .6f) + .22f * nu - .10f) * (1 - sp); float wat[3] = {.05f, .13f, .22f}; for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - fl) + wat[c] * fl;
          for (int c = 0; c < 3; c++) col[c] = (dc[c] * (1 - cl) + .60f * cl) * lam * 1.9f;
          float lights = sstep(.05f, .22f, nc[0]) * .9f * sstep(.1f, -.15f, ndl) * (1 - .85f * cl) * (1 - crack); col[0] += lights; col[1] += lights * .7f; col[2] += lights * .35f;
          float wrm = dgl * clampf(nu * .9f + .1f * z, 0, 1); col[0] += dc[0] * wrm * 1.6f + wrm * .05f; col[1] += dc[1] * wrm * .9f + wrm * .02f; col[2] += dc[2] * wrm * .5f;
          if (crack > 0) { float wx = fbmo(gx * 3, gy * 3, gz * 3, 4, .55f) * 1.4f, c1 = fabsf(fbmo(gx * 3.2f + 31 + wx, gy * 3.2f, gz * 3.2f + wx, 6, .55f) - .5f), c2 = fabsf(fbmo(gx * 8 + 3, gy * 8 + wx, gz * 8, 5, .55f) - .5f), wd = .004f + .030f * crack * crack * (.35f + nu) + .05f * rend * nu;
            float hot = crack * sstep(1.0f - 1.25f * crack, 1.25f - 1.1f * crack, nu * .8f + .35f + .3f * (wx - .7f)), em = hot * (sstep(wd, wd * .15f, c1) + .7f * rend * sstep(wd * .8f, 0, c2)), mol = rend * sstep(1.0f - .9f * rend, 1.5f - .9f * rend, nu + .5f * wx - .2f);
            for (int c = 0; c < 3; c++) col[c] *= 1 - .6f * hot * crack; float cr = .55f + .9f * sstep(.62f, .40f, fbmo(gx * 9, gy * 9, gz * 9, 5, .6f)); em = em * 1.7f + mol * cr * .32f; col[0] += em * 1.25f; col[1] += em * (.30f + .12f * em); col[2] += em * .05f; }
          float rim = powf(1 - z, 2.6f) * powf(clampf(ndl + .15f, 0, 1), 1.2f) * (1 - .6f * rend); col[0] += rim * .10f; col[1] += rim * .28f; col[2] += rim * .75f;
          float cov = clampf((1 - rr) * R * .9f, 0, 1);
          if (emit > 0) { float ch = .55f * fbmo(gx * 3.1f + 60, gy * 3.1f, gz * 3.1f, 2, .5f) + .45f * fbmo(gx * 9 + 20, gy * 9, gz * 9, 5, .6f), val = -dy + (ch - .5f) * 2.1f, gone = sstep(level - .012f, level + .012f, val), edge = sstep(level - .20f, level, val); edge *= edge; col[0] += edge * 1.9f; col[1] += edge * (.35f + .35f * edge); col[2] += edge * .08f; cov *= 1 - gone; }
          for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov;
        }
        if (rr > .985f && rr < 1.3f) { float ndr = (dx * LX + dy * LY) / rr, g = expf(-(rr - .985f) / .022f) * powf(clampf(ndr * 1.1f + .14f, 0, 1), 1.2f) * (1 - .8f * rend) * (-dy < level - .25f); float h = (-dy < level - .25f) * rend * expf(-(rr - .985f) / .06f) * clampf(up, 0, 1) * .5f; img[y][x][0] += g * .12f + h; img[y][x][1] += g * .35f + h * .3f; img[y][x][2] += g * .85f + h * .05f; }
      }
    }
    // ---- stream of debris spiralling into the disk
    if (!safe && tf > 20.2f) { float pxr = SR / 2.6f, ytop = ey - R * el * clampf(level - .15f, -.8f, .9f), cr = cosf(roll), sr = sinf(roll), ti = cosf(inc) + .10f;
      for (int i = 0; i < NS; i++) { S_ *p = &st_[i]; float q = (tf - p->tr) / p->sp; if (q <= 0 || q >= 1) continue;
        float x[2], y[2], T = 0, I = 0; int front = 1; float rad = 0;
        for (int k = 0; k < 2; k++) { float qq = fmaxf(q - k * .010f, 0), h = powf(qq, 1.35f), r0 = (ytop - by) / pxr, r = r0 + (2.7f + 2.2f * p->a * (1 - h) - r0) * (1 - powf(1 - h, 1.5f)); r = fmaxf(r, 2.6f); float an = PI / 2 + 2 * PI * (1.15f + .5f * p->a) * powf(h, 1.25f) , flat = sstep(.05f, .42f, qq), wdt = p->off * (R * .55f * (1 - sstep(0, .22f, qq)) + 30 + 46 * flat * p->a) + 34 * flat * (1 - .6f * h) * (vnoise(p->tr * 2.2f, h * 7, 3) - .5f) + 16 * flat * (vnoise(p->tr * 9, h * 22, 8 + p->a * 3) - .5f);
          float X = r * pxr * cosf(an), Y = r * pxr * sinf(an), yf = ti + (1 - ti) * (1 - flat); X += wdt * sinf(an) ; Y += -wdt * cosf(an) * flat; float ys = Y * yf + p->z * 16 * flat; x[k] = bx + X * (1 - flat + flat * cr) + (1 - flat) * (ex - bx) * (1 - h) + ys * sr * flat; y[k] = by + ys * (1 - flat + flat * cr) - X * sr * flat; if (!k) { rad = r; front = sinf(an) > 0; T = .12f + .30f * p->dphi * p->dphi + .95f * powf(h, 1.2f); I = p->br * (.10f + .50f * h) * sstep(0, .03f, q) * sstep(1, .93f, q); } }
        if (!front) { float d = hypotf(x[0] - bx, y[0] - by); if (d < SR * 1.05f) continue; }
        float o[3] = {0, 0, 0}, ka = p->sz > .93f ? .8f : .085f; heatcol(T, I, o); (void)rad;
        for (int k = 0; k < 3; k++) { float w = k / 2.f; splat(x[0] + (x[1] - x[0]) * w, y[0] + (y[1] - y[0]) * w, p->sz > .93f ? 1.1f : 2.2f + 4.2f * p->sz * p->sz, o[0] * ka, o[1] * ka, o[2] * ka); } }
      for (int i = 0; i < 520; i++) { S_ *p = &st_[i * 11]; float q = (tf - p->tr + .4f) / (p->sp * .55f); if (q <= 0 || q >= 1 || R < 30) continue; float L0 = clampf(1.25f - 2.75f * clampf((p->tr - .4f - 20.2f) / 7.0f, 0, 1), -.95f, .92f), sz = (2.5f + 24 * powf(p->sz, 3.2f)) * (1 - .65f * q), qq = powf(q, 1.7f), X = ex + p->off * R * sqrtf(1 - L0 * L0) * (1 - .85f * qq) + (bx - ex) * qq, Y = ey - R * el * L0 - qq * (ey - R * el * L0 - by - SR * 1.5f); // solid blocks torn off
        for (int yy = Y - sz * 1.4f; yy <= Y + sz * 1.4f; yy++) for (int xx = X - sz * 1.4f; xx <= X + sz * 1.4f; xx++) { if (xx < 0 || yy < 0 || xx >= W || yy >= H) continue; float dx = (xx + .5f - X) / sz, dy = (yy + .5f - Y) / sz, sd = i * 3.7f, b = vnoise(dx * 1.9f + sd, dy * 1.9f + t * .8f, sd), r2 = (dx * dx + dy * dy) * (.75f + 1.9f * b * b); if (r2 > 1) continue; float z = sqrtf(1 - r2), n2 = fbmo(dx * 2.6f + sd, dy * 2.6f, z * 2 + sd, 4, .6f), l = clampf(dx * LX + dy * LY + z * LZ + (n2 - .5f) * .9f, 0, 1), cov = clampf((1 - r2) * sz * .7f, 0, 1) * sstep(0, .08f, q) * sstep(1, .85f, q), hot = sstep(.40f, .27f, n2) * (.8f + 1.2f * q); float o[3] = {.085f * l * (.4f + 1.3f * n2) + hot * 1.3f + .10f * clampf(-dy, 0, 1), .066f * l * (.4f + 1.3f * n2) + hot * .30f + .04f * clampf(-dy, 0, 1), .052f * l * (.4f + 1.3f * n2) + hot * .03f}; for (int c = 0; c < 3; c++) img[yy][xx][c] = img[yy][xx][c] * (1 - cov) + o[c] * cov; } }
    }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) acc[y][x][c] += img[y][x][c] / sub;
    }
    // ---- bloom + tone map
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += fminf(fmaxf(0, acc[y * 4 + j][x * 4 + i][c] - .7f), 4); bl[y][x][c] = s / 16; }
    for (int p = 0; p < 3; p++) { int rd = 2 + p * 5;
      for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) s += bl[y][i + rd][c]; if (i - rd - 1 >= 0) s -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = s / (2 * rd + 1); } }
      for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) s += bt[i + rd][x][c]; if (i - rd - 1 >= 0) s -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = s / (2 * rd + 1); } } }
    float fade = tv0 > OF ? sstep(0, .40f, fabsf(tshow - TC)) : 1;
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float fx = clampf(x / 4.f - .375f, 0, W / 4 - 1.01f), fy = clampf(y / 4.f - .375f, 0, H / 4 - 1.01f); int x0 = fx, y0 = fy; float ax2 = fx - x0, ay2 = fy - y0, vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - .3f * (vx * vx + vy * vy), gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .014f;
      for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax2) + bl[y0][x0 + 1][c] * ax2) * (1 - ay2) + (bl[y0 + 1][x0][c] * (1 - ax2) + bl[y0 + 1][x0 + 1][c] * ax2) * ay2; if (mR > 0) b *= 1 - .85f * sstep(mR * 1.02f, mR * .80f, hypotf(x - mX, y - mY)); float v = (acc[y][x][c] + b * 1.0f) * vig * fade; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
