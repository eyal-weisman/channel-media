// "What if a black hole swallowed Earth?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Light around the hole is traced with the Schwarzschild photon equation u'' = -u + 1.5 u^2 (rs = 1), tabulated by viewing angle.
// v2: the planet is drawn out into a solid molten teardrop; the stream follows integrated orbits (Paczynski-Wiita gravity + drag)
// and is stored as a density map of the disk plane, so the traced light bends it like the disk.
// Story time t: distance = 1e7 km*(1-t/23.5)^1.73. Video = 3.2 s climax + 0.5 s rewind + story.
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define TOT 41.3f
#define COLD 3.2f
#define OF 3.7f
#define CS 24.0f    // cold open starts at this story time
#define TC 31.2f    // cut to the safe Earth
#define NA 5000
#define NF 2400
#define DF 0.0046f
#define NS 420000
#define PN 2048
#define PR 18.f
#define KT 64
#define AT 260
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
static void mksky(void) { sky = calloc(8192 * 4096 * 3, 4); uint32_t s = 7;
  #pragma omp parallel for
  for (int y = 0; y < 4096; y++) for (int x = 0; x < 8192; x++) { float la = (.5f - (y + .5f) / 4096) * PI, lo = (x + .5f) / 8192 * 2 * PI, X = cosf(la) * cosf(lo), Y = sinf(la), Z = cosf(la) * sinf(lo);
    float b = X * .35f + Y * .72f + Z * .60f, band = expf(-b * b * 26), n = fbmo(X * 4, Y * 4, Z * 4, 6, .6f), du = sstep(.46f, .62f, fbmo(X * 6 + 9, Y * 6, Z * 6, 6, .62f)) * expf(-b * b * 90), m = band * (.006f + .085f * powf(sstep(.38f, .80f, n), 1.4f)) * (1 - .85f * du); float *p = sky + (y * 8192 + x) * 3; p[0] = m * 1.0f + .0015f; p[1] = m * .84f + .0015f; p[2] = m * .74f + .0025f; }
  for (int i = 0; i < 52000; i++) { float z = frand(&s) * 2 - 1, lo = frand(&s) * 2 * PI, la = asinf(z), X = cosf(la) * cosf(lo), Zz = cosf(la) * sinf(lo), b = X * .35f + z * .72f + Zz * .60f; if (frand(&s) > .30f + .7f * expf(-b * b * 14)) continue;
    float m = .018f + 1.9f * powf(frand(&s), 18), t = frand(&s), px = lo / (2 * PI) * 8192, py = (.5f - la / PI) * 4096, sx = 1 / fmaxf(cosf(la), .1f), rd = .62f + .45f * (m > .6f);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3 * sx; x <= px + 3 * sx; x++) { if (y < 0 || y > 4095) continue; float dx = (x + .5f - px) / sx, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 8192 + ((x + 8192) & 8191)) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } } }
static void heatcol(float T, float I, float *o) { // glowing gas: orange -> white
  T = clampf(T, 0, 1.8f); o[0] += I * (1.0f); o[1] += I * clampf(.15f + .47f * T, 0, .93f); o[2] += I * clampf(-.13f + .46f * T, 0.01f, 1.0f); }
static uint64_t rs_ = 88172645463325252ull; static float rnd(void) { rs_ ^= rs_ << 13; rs_ ^= rs_ >> 7; rs_ ^= rs_ << 17; return (float)((rs_ * 2685821657736338717ull) >> 40) / 16777216.f; }
static float gau(void) { return sqrtf(-2 * logf(rnd() + 1e-6f)) * cosf(2 * PI * rnd()); }
typedef struct { float tr, a, dphi, off, sz, br, sp, z; } S_;
static S_ st_[NS];
static float pm[PN][PN][2]; static float orb[KT][AT][2]; // in-plane density / density*heat ; r, angle of the orbit family
static void orbits(void) { for (int k = 0; k < KT; k++) { double L = 2.28 + .42 * k / (KT - 1), r = 13, x = 0, y = -r, vx = L / r, vy = .29; const int M = 40;
  for (int a = 0; a < AT; a++) { r = hypot(x, y); orb[k][a][0] = r; double th = atan2(y, x); if (a) { double pv = orb[k][a - 1][1]; while (th < pv - PI) th += 2 * PI; } orb[k][a][1] = th;
    for (int m = 0; m < M && r > 1.6; m++) { double dt = 1.0 / M; r = hypot(x, y); double g = .5 / ((r - 1) * (r - 1)), vc = sqrt(g * r), dr = r < 12 ? (1 - r / 12) / 17 : 0; vx += dt * (-g * x / r - dr * (vx + y / r * vc)) ; vy += dt * (-g * y / r - dr * (vy - x / r * vc)); double ls = r < 9 ? dt / 420 : 0; vx *= 1 - ls; vy *= 1 - ls; x += dt * vx; y += dt * vy; } } } }
int main(int argc, char **argv) {
  Tex day = load("earth_day.rgb", 4096, 2048, 3, 1), night = load("earth_night.rgb", 2048, 1024, 3, 1);
  Tex cld = load("earth_clouds.g", 4096, 2048, 1, 0), spc = load("earth_spec.g", 2048, 1024, 1, 0);
  build(); orbits(); mksky(); Tex skt = {8192, 4096, 3, sky};
  static uint8_t out[H][W][3]; static float acc[H][W][3];
  int N = (int)(TOT * FPS + .5f), f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  for (int i = 0; i < NS; i++) { S_ *p = &st_[i]; p->tr = 19.6f + 7.6f * powf(rnd(), .85f); p->a = rnd(); p->off = clampf(gau() * .42f, -1.1f, 1.1f); p->sz = rnd(); float cl = vnoise(p->tr * 4, p->off * 3, 4) * vnoise(p->tr * 13, p->off * 7, 9) + .5f * vnoise(p->tr * 31, p->off * 12, 2) * vnoise(p->tr * 9, 3, 1); p->br = .10f + 3.4f * cl * cl * 1.5f; p->sp = 24 + 3 * rnd(); p->dphi = rnd(); p->z = gau(); }
  { float l = sqrtf(.72f * .72f + .42f * .42f + .56f * .56f); LX = -.72f / l; LY = .10f / l; LZ = .60f / l; l = sqrtf(LX * LX + LY * LY + LZ * LZ); LX /= l; LY /= l; LZ /= l; }
  const float ct = cosf(.41f), st = sinf(.41f);
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float tv0 = (float)f / FPS; int sub = (STEP == 1 && (tv0 < COLD || (tv0 > OF + 20.5f && tv0 < OF + 27))) ? 2 : 1; memset(acc, 0, sizeof acc); float tshow = 0, mR = 0, mX = 0, mY = 0;
    for (int sb = 0; sb < sub; sb++) {
    float tv = tv0 + sb * .5f / FPS / 1.0f, t = tv < COLD ? CS + tv : tv < OF ? (CS + COLD) * powf(1 - (tv - COLD) / (OF - COLD), 1.6f) : tv - OF; tshow = t;
    int safe = t >= TC; float ts = safe ? t - TC : t, tf = safe ? 0 : t;
    float pull = sstep(0, 23, tf), disk = sstep(22.0f, 27.0f, tf) * (1 - .55f * sstep(29, 31.2f, tf)), rend = sstep(16.5f, 22.5f, tf), emit = clampf((tf - 20.2f) / 7.0f, 0, 1), crack = sstep(12.5f, 21, tf), surge = sstep(5, 17, tf);
    float SR = 34 + 92 * powf(pull, 1.5f) + 10 * sstep(24, 31, tf);     // shadow radius, px
    float shake = safe ? 0 : .6f * surge + 1.4f * rend * (1 - sstep(27, 29, tf)); float shx = shake * (sinf(t * 17) + .5f * sinf(t * 29 + 1)), shy = shake * (cosf(t * 14) + .5f * sinf(t * 25));
    float bx = 540 + 16 * sinf(t * .21f) + shx, by = 830 + shy, foc = SR * D / 2.6f; mR = safe ? 0 : SR; mX = bx; mY = by;
    float inc = (71 + 9 * sstep(25.5f, 31, tf)) * PI / 180, roll = .10f + .05f * sinf(t * .13f);
    float yaw = 1.05f + t * .012f;
    // disk normal in camera frame (x right, y up, z toward camera)
    float nx0 = 0, ny0 = sinf(inc), nz0 = cosf(inc), nx = nx0 * cosf(roll) - ny0 * sinf(roll), ny = nx0 * sinf(roll) + ny0 * cosf(roll), nz = nz0;
    float e1x = 0, e1y = 0, e1z = 1; // hole -> camera
    // disk azimuth basis
    float ax = 1 - nx * nx, ay = -nx * ny, az = -nx * nz, al_ = sqrtf(ax * ax + ay * ay + az * az); ax /= al_; ay /= al_; az /= al_; float cx_ = ny * az - nz * ay, cy_ = nz * ax - nx * az, cz_ = nx * ay - ny * ax;
    memset(img, 0, sizeof img);
    // ---- Earth geometry (needed first: the stream starts at its tip)
    float ex = 540 + shx - 6 * sinf(t * .3f), ey = safe ? 980 + 6 * sinf(ts * .5f) : 1370 - 70 * sstep(4, 21, tf) + 60 * emit + shy, R = (safe ? 285 : 250) * (1 + (safe ? .03f * ts / 6 : .05f * sstep(0, 14, tf)));
    float gonef = sstep(.80f, 1, emit); R *= powf(fmaxf(1 - .92f * emit, 0), .42f) * (1 - .55f * gonef); if (emit > .985f) R = 0;
    float el = 1 + .04f * surge + .10f * rend, inv = powf(el, -.5f) * (1 - .10f * rend) * (1 - .5f * gonef), reach = R * el + ((ey - by) * .60f - R * el) * powf(rend, 1.5f) * (1 - .25f * gonef), KK = fmaxf(0, reach / fmaxf(R * el, 1) - 1); if (safe) KK = 0; float bend = .34f * R * fminf(KK * 1.3f, 1);
    float ytip = ey - R * el * (1 + KK) * .97f, tr0 = 13, tth = -PI / 2, hw0 = 0;
    if (!safe && tf > 19.4f) { float yy_ = R > 0 ? ytip : ey - 200, Y = -(yy_ - by), X = ex + bend * .94f - bx, rr = hypotf(X, Y), al = atanf(rr / foc), e2x = X / rr, e2y = Y / rr; int i = clampf(sqrtf(fminf(al / AM, .9998f)) * NA - .5f, 0, NA - 1); float p0 = atan2f(-nz, e2x * nx + e2y * ny); if (p0 < 0) p0 += PI; int j = clampf(p0 / DF, 0, NF - 1); tr0 = clampf(1 / fmaxf(tab[i][j], .02f), 8, PR - .5f); float qx = sinf(p0) * e2x, qy = sinf(p0) * e2y, qz = cosf(p0); tth = atan2f(qx * cx_ + qy * cy_ + qz * cz_, qx * ax + qy * ay + qz * az);
      hw0 = .80f * (1 - .5f * emit); memset(pm, 0, sizeof pm);
      for (int i2 = 0; i2 < NS; i2++) { S_ *p = &st_[i2]; float ag = (tf - p->tr) * p->sp; if (ag <= 0 || ag >= AT - 2) continue; float kf = clampf(p->a * .75f + .125f + p->off * .12f, 0, 1) * (KT - 1.01f); int k = kf, a = ag; float wa = ag - a, wk = kf - k;
        #define OI(c) ((orb[k][a][c] * (1 - wa) + orb[k][a + 1][c] * wa) * (1 - wk) + (orb[k + 1][a][c] * (1 - wa) + orb[k + 1][a + 1][c] * wa) * wk)
        float r = OI(0), th = OI(1); if (r < 1.7f) continue; float mixr = sstep(3.5f, 13, r) * sstep(120, 0, ag); r *= 1 + (tr0 / 13 - 1) * mixr; float far_ = sstep(4, 12.5f, r); th += (tth + PI / 2) * mixr + p->off * hw0 / fmaxf(r, 3) * (.35f + .65f * far_); r += p->z * .10f * (1 - far_) + .16f * (1 - far_) * (vnoise(p->tr * 5, ag * .05f, 3) - .5f);
        float fx = (r * cosf(th) / PR * .5f + .5f) * PN, fy = (r * sinf(th) / PR * .5f + .5f) * PN, I = p->br * sstep(0, 5, ag) * sstep(27.1f, 25.6f, p->tr) * (1 - sstep(7.5f, 10.5f, r) * sstep(34, 58, ag)) * sstep(AT - 4, 90, ag), H_ = clampf(.12f + .95f * powf(3.2f / fmaxf(r, 3), 1.1f) + .34f * expf(-ag / 16) + .10f * (p->dphi - .5f), 0, 1.4f), s2 = 1.9f + 2.2f * p->sz * p->sz; I *= 1 + 1.6f * expf(-ag / 14);
        for (int yy = fy - 5; yy <= fy + 5; yy++) for (int xx = fx - 5; xx <= fx + 5; xx++) { if (xx < 0 || yy < 0 || xx >= PN || yy >= PN) continue; float d = ((xx + .5f - fx) * (xx + .5f - fx) + (yy + .5f - fy) * (yy + .5f - fy)) / (s2 * s2); if (d > 5) continue; float w = I * expf(-d) / (s2 * s2) * .16f; pm[yy][xx][0] += w; pm[yy][xx][1] += w * H_; } } }
    if (!safe && tf > 19.6f) for (int ps = 0; ps < 2; ps++) { // soften grain
      #pragma omp parallel for
      for (int y = 0; y < PN; y++) for (int c = 0; c < 2; c++) { float a = pm[y][0][c], b = pm[y][1][c]; for (int x = 1; x < PN - 1; x++) { float d = pm[y][x + 1][c]; pm[y][x][c] = (a + 2 * b + d) * .25f; a = b; b = d; } }
      #pragma omp parallel for
      for (int x = 0; x < PN; x++) for (int c = 0; c < 2; c++) { float a = pm[0][x][c], b = pm[1][x][c]; for (int y = 1; y < PN - 1; y++) { float d = pm[y + 1][x][c]; pm[y][x][c] = (a + 2 * b + d) * .25f; a = b; b = d; } } }
    int strm = !safe && tf > 19.6f;
    if (!safe) {
    #pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float X = x + .5f - bx, Y = -(y + .5f - by), rr = sqrtf(X * X + Y * Y) + 1e-4f, al = atanf(rr / foc), e2x = X / rr, e2y = Y / rr;
      float fi = sqrtf(fminf(al / AM, .9998f)) * NA - .5f; int i = clampf(fi, 0, NA - 2); float w = clampf(fi - i, 0, 1), c[3] = {0, 0, 0}, tr = 1;
      if (disk > .001f || strm) { float A = e1x * nx + e1y * ny + e1z * nz, B = e2x * nx + e2y * ny, p0 = atan2f(-A, B); if (p0 < 0) p0 += PI; 
        for (int k = 0; k < 3 && tr > .02f; k++) { float ph = p0 + k * PI, kk = ph / DF; int j = kk; int same = pend[i] > j + 1 && pend[i + 1] > j + 1; if (pend[i] <= j + 1 && pend[i + 1] <= j + 1) break; if (j + 1 >= NF) break;
          float wj = kk - j, u0 = tab[i][j] + (tab[i][j + 1] - tab[i][j]) * wj, u1 = tab[i + 1][j] + (tab[i + 1][j + 1] - tab[i + 1][j]) * wj, u = same ? u0 + (u1 - u0) * w : pend[i] > j + 1 ? u0 : u1; if (u < 1 / 18.f) continue; float r = 1 / u;
          float rin = 2.6f, rout = 6.0f + 5.2f * sstep(22, 28, tf); if (r < 1.7f) continue; int ind = disk > .001f && r > rin && r < rout;
          float qx = cosf(ph) * e1x + sinf(ph) * e2x, qy = cosf(ph) * e1y + sinf(ph) * e2y, qz = cosf(ph), ca = qx * ax + qy * ay + qz * az, sa = qx * cx_ + qy * cy_ + qz * cz_;
          float om = 5.2f * powf(r, -1.5f), v = 0; if (ind) for (int q = 0; q < 2; q++) { float cyc = 5, pt = t / cyc + q * .5f, fr = pt - floorf(pt), T = (fr - .5f) * cyc, an = om * T * 2.2f, cA = ca * cosf(an) + sa * sinf(an), sA = sa * cosf(an) - ca * sinf(an), wt = 1 - fabsf(2 * fr - 1); v += wt * fbmo(cA * r * .55f + 7 * q, sA * r * .55f, r * 2.3f, 6, .62f); }
          float ed = !ind ? 0 : sstep(rin, rin + .7f, r) * sstep(rout, rout - 3.2f, r), dens = ed * sstep(.30f, .62f, v + .10f * sinf(r * 5.1f) * .5f) ;
          float beta = sqrtf(.5f / (r - 1)), los = (-sa * ax + ca * cx_) * 0; { float vx = -sa * ax + ca * cx_, vy = -sa * ay + ca * cy_, vz = -sa * az + ca * cz_; (void)vx; (void)vy; los = beta * vz * 1.0f; }
          float g = sqrtf(fmaxf(1 - 1.5f / r, .02f)) / (1 - los), T = 1.75f * powf(rin / r, .75f) * g, I = disk * dens * 3.5f * powf(rin / r, 1.6f) * powf(g, 2.6f) * (.45f + 1.1f * v); float o[3] = {0, 0, 0}; heatcol(T, I, o);
          for (int z = 0; z < 3; z++) c[z] += tr * o[z]; tr *= 1 - .8f * dens * disk;
          if (strm) { float px = (ca * r / PR * .5f + .5f) * PN - .5f, py = (sa * r / PR * .5f + .5f) * PN - .5f; int xi = px, yi = py; if (xi >= 0 && yi >= 0 && xi < PN - 1 && yi < PN - 1) { float wx = px - xi, wy = py - yi, m0, m1;
            #define PB(c) ((pm[yi][xi][c] * (1 - wx) + pm[yi][xi + 1][c] * wx) * (1 - wy) + (pm[yi + 1][xi][c] * (1 - wx) + pm[yi + 1][xi + 1][c] * wx) * wy)
            m0 = PB(0); m1 = PB(1); if (m0 > 1e-4f) { float h = m1 / m0, op = 1 - expf(-m0 * 1.5f), b2 = .30f + .70f * (1 - expf(-m0 * .55f)); float gg = powf(g, 1.6f); o[0] = o[1] = o[2] = 0; heatcol(h * g, op * b2 * (.42f + 1.7f * h) * gg, o); for (int z = 0; z < 3; z++) c[z] += tr * o[z]; tr *= 1 - .9f * op; } } } } }
      if (pinf[i] > 0 || pinf[i + 1] > 0) { int esc = pinf[i] > 0 && pinf[i + 1] > 0; float p = esc ? pinf[i] + (pinf[i + 1] - pinf[i]) * w : pinf[i] > 0 ? pinf[i] : pinf[i + 1]; float cp = cosf(p), sp = sinf(p), dx = sp * e2x, dy = sp * e2y, dz = cp;
        float vx = dx * cosf(yaw) + dz * sinf(yaw), vz = -dx * sinf(yaw) + dz * cosf(yaw), s3[3]; samp(&skt, atan2f(vz, vx) / (2 * PI) + 1, .5f - asinf(clampf(dy, -1, 1)) / PI, s3); float dm = 1 - .45f * disk; if (!esc) dm *= pinf[i] > 0 ? 1 - w : w; for (int z = 0; z < 3; z++) c[z] += tr * dm * s3[z]; }
      for (int z = 0; z < 3; z++) img[y][x][z] = c[z];
    } } else {
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float X = (x - 540) / 1300.f, Y = -(y - 960) / 1300.f, l = 1 / sqrtf(X * X + Y * Y + 1), dx = X * l, dy = Y * l, dz = -l, ya = yaw + ts * .004f, vx = dx * cosf(ya) + dz * sinf(ya), vz = -dx * sinf(ya) + dz * cosf(ya); samp(&skt, atan2f(vz, vx) / (2 * PI) + 1, .5f - asinf(dy) / PI, img[y][x]); } }
    // ---- Earth
    float dgl = disk * .9f; // warm light from the disk on top
    if (R > 3) {
      // air and water lifted off toward the hole
      float lift = surge * (1 - rend) * .28f; if (lift > .01f && !safe) {
        float top = ey - R * el * .70f, len = top - by - SR; 
        #pragma omp parallel for
        for (int y = (int)fmaxf(0, by); y < (int)top; y++) for (int x = 200; x < 880; x++) { float q = (top - y) / fmaxf(len, 1); if (q > 1.05f) continue; float hw = R * .55f * powf(1 - fminf(q, 1), 1.3f) + 9, mid = ex + (bx - ex) * q + 24 * sinf(q * 4 + t * .8f) * q, a = (x - mid) / hw; if (fabsf(a) > 1.8f) continue; float v = expf(-a * a * 1.6f) * sstep(.30f, .75f, fbmo(a * 3.4f, q * 2.2f + t * 1.1f, 2, 6, .66f)) * lift * (1 - .55f * q)  * sstep(0, .5f + .5f * surge, 1.05f - q + surge - .4f); img[y][x][0] += v * (.50f + .7f * rend); img[y][x][1] += v * (.62f - .1f * rend); img[y][x][2] += v * (.78f - .5f * rend); }
      }
    }
    if (R > 3) {
      float rot = (safe ? .56f : .60f) - t * .006f;
      #pragma omp parallel for schedule(dynamic, 16)
      for (int y = (int)fmaxf(0, ey - R * el * (1 + KK) - R * .4f); y < (int)fminf(H, ey + R * el * 1.4f); y++) { float hh = -(y + .5f - ey) / (R * el), aa = hh; if (hh > 0 && KK > 0) { if (hh >= 1 + KK) aa = 1 + (hh - 1 - KK); else { float lo = 0, hi = 1; for (int q = 0; q < 22; q++) { aa = (lo + hi) / 2; if (aa + KK * powf(aa, 3.2f) < hh) lo = aa; else hi = aa; } } } float nk = 1 - .72f * fminf(KK, 1) * sstep(.25f, 1, aa); for (int x = (int)fmaxf(0, ex - R * 1.35f); x < (int)fminf(W, ex + R * 1.35f); x++) {
        float dy = -aa, nar = inv * nk, dx = (x + .5f - ex - bend * (aa > 0 ? aa * aa * aa : 0)) / (R * nar), r2 = dx * dx + dy * dy, rr = sqrtf(r2), up = -dy / fmaxf(rr, .001f), col[3] = {0, 0, 0}; 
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
            { float ch = clampf(rend * (.55f + .6f * nu) + .35f * hot * crack, 0, .93f), rk = powf(fbmo(gx * 11, gy * 11, gz * 11, 6, .64f), 1.7f) * (.022f + .22f * lam); float bs[3] = {rk, rk * .86f, rk * .78f}; for (int c = 0; c < 3; c++) col[c] = col[c] * (1 - ch) + bs[c] * ch; } hot *= .12f + 1.2f * sstep(.36f, .66f, fbmo(gx * 2.3f + 11, gy * 2.3f, gz * 2.3f, 4, .55f)); float cr = .55f + .9f * sstep(.62f, .40f, fbmo(gx * 9, gy * 9, gz * 9, 5, .6f)); em = em * 1.05f + mol * cr * .13f; col[0] += em * 1.25f; col[1] += em * (.16f + .16f * em); col[2] += em * .02f; }
          float rim = powf(1 - z, 2.6f) * powf(clampf(ndl + .15f, 0, 1), 1.2f) * (1 - .6f * rend); col[0] += rim * .10f; col[1] += rim * .28f; col[2] += rim * .75f;
          float cov = clampf((1 - rr) * R * .9f, 0, 1);
          if (KK > 0) { float q = sstep(.35f, .95f, aa + .25f * (fbmo(gx * 6, gy * 6, gz * 6, 5, .6f) - .5f)) * fminf(KK * 1.6f, 1), fl2 = fbmo(gx * 9 + 5, gy * 2.4f + t * .8f, gz * 9, 6, .64f), br = .16f + 2.1f * powf(sstep(.30f, .72f, fl2), 1.6f); // molten neck, streaks along the pull
            float m3[3] = {br, br * (.17f + .20f * br), br * .03f}; for (int c = 0; c < 3; c++) col[c] = col[c] * (1 - q) + m3[c] * q * (.55f + .45f * z); cov *= 1 - sstep(.90f, .995f, aa) * fminf(KK * 2, 1); }
          for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov;
        }
        if (rr > .985f && rr < 1.3f) { float ndr = (dx * LX + dy * LY) / rr, g = expf(-(rr - .985f) / .022f) * powf(clampf(ndr * 1.1f + .14f, 0, 1), 1.2f) * (1 - .8f * rend); float h = rend * expf(-(rr - .985f) / .04f) * .06f; img[y][x][0] += g * .12f + h; img[y][x][1] += g * .35f + h * .3f; img[y][x][2] += g * .85f + h * .02f; }
      } }
    }
    // ---- stream of debris spiralling into the disk
    if (strm) {
      for (int i = 0; i < 900; i++) { S_ *p = &st_[i * 11]; float ag = (tf - p->tr) * p->sp, q = ag / 62; if (q <= 0 || q >= 1 || R < 20) continue; int k = clampf(p->a, 0, .98f) * (KT - 1), a = ag; float r = orb[k][a][0] + (orb[k][a + 1][0] - orb[k][a][0]) * (ag - a), th = orb[k][a][1] + (orb[k][a + 1][1] - orb[k][a][1]) * (ag - a), mx_ = sstep(3.5f, 13, r); r *= 1 + (tr0 / 13 - 1) * mx_; th += (tth + PI / 2) * mx_ + p->off * 2.1f * hw0 / r; if (r < 5) continue;
        float ca = cosf(th) * r, sa = sinf(th) * r, up_ = p->z * .16f, qx = ca * ax + sa * cx_ + up_ * nx, qy = ca * ay + sa * cy_ + up_ * ny, qz = ca * az + sa * cz_ + up_ * nz, de = D - qz; if (qz < 0 && hypotf(qx, qy) * foc / de < SR * 1.6f) continue; float X = bx + foc * qx / de, Y = by - foc * qy / de, sz = (1.2f + 13 * powf(p->sz, 5)) * (1 - .5f * q) * 16 / de;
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
      float brd = 0; for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax2) + bl[y0][x0 + 1][c] * ax2) * (1 - ay2) + (bl[y0 + 1][x0][c] * (1 - ax2) + bl[y0 + 1][x0 + 1][c] * ax2) * ay2; if (!c) brd = b; else b += brd * (c == 1 ? .10f : .02f); if (mR > 0) b *= 1 - .85f * sstep(mR * 1.02f, mR * .80f, hypotf(x - mX, y - mY)); float v = (acc[y][x][c] + b * .72f) * vig * fade; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
