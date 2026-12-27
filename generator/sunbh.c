// "What if the Sun became a black hole?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Usage: sunbh [first_frame end_frame]. Needs earth_day.rgb, earth_night.rgb, earth_clouds.g, earth_spec.g in the cwd.
// One shot: Sun collapses (t 1.8-3.0) -> black hole with traced light bending (u'' = -u + 1.5u^2, rs = 1, camera at D rs)
// -> camera turns and rides the last sunlight to Earth (8 min 20 s) -> day side goes dark from the sub-solar point outward
// -> camera adapts to starlight -> Earth freezes (day 1 -> 365). Video = 2.2 s climax + 0.7 s rewind + story.
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define COLD 2.2f
#define OF 2.9f
#define CS 16.4f     // cold open starts at this story time
#define TEND 34.1f
#define TD0 16.9f    // light front reaches Earth
#define TD1 17.8f
#define NA 5000
#define NF 2600
#define DF 0.0046f
static float tab_pinf[NA];
static const float D = 25, AM = 1.25f, FOC = 1598.f;
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static void build(void) {
  #pragma omp parallel for
  for (int i = 0; i < NA; i++) { float q = (i + .5f) / NA, al = AM * q * q; double u = 1 / D, v = u / tan(al), h = DF; int k = 0; tab_pinf[i] = -1;
    for (; k < NF; k++) { if (u > 1) break; if (u <= 0) { tab_pinf[i] = k * DF - u / v; break; }
      #define A(U) (-(U) + 1.5 * (U) * (U))
      double k1 = v, l1 = A(u), k2 = v + h / 2 * l1, l2 = A(u + h / 2 * k1), k3 = v + h / 2 * l2, l3 = A(u + h / 2 * k2), k4 = v + h * l3, l4 = A(u + h * k3); u += h / 6 * (k1 + 2 * k2 + 2 * k3 + k4); v += h / 6 * (l1 + 2 * l2 + 2 * l3 + l4); } }
}
static float *sky;
static void mksky(void) { sky = calloc(8192 * 4096 * 3, 4); uint32_t s = 7;
  #pragma omp parallel for
  for (int y = 0; y < 4096; y++) for (int x = 0; x < 8192; x++) { float la = (.5f - (y + .5f) / 4096) * PI, lo = (x + .5f) / 8192 * 2 * PI, X = cosf(la) * cosf(lo), Y = sinf(la), Z = cosf(la) * sinf(lo);
    float b = X * .35f + Y * .72f + Z * .60f, band = expf(-b * b * 26), n = fbmo(X * 4, Y * 4, Z * 4, 6, .6f), du = sstep(.46f, .62f, fbmo(X * 6 + 9, Y * 6, Z * 6, 6, .62f)) * expf(-b * b * 90), m = band * (.006f + .085f * powf(sstep(.38f, .80f, n), 1.4f)) * (1 - .85f * du); float *p = sky + (y * 8192 + x) * 3; p[0] = m * 1.0f + .0015f; p[1] = m * .84f + .0015f; p[2] = m * .74f + .0025f; }
  for (int i = 0; i < 52000; i++) { float z = frand(&s) * 2 - 1, lo = frand(&s) * 2 * PI, la = asinf(z), X = cosf(la) * cosf(lo), Zz = cosf(la) * sinf(lo), b = X * .35f + z * .72f + Zz * .60f; if (frand(&s) > .30f + .7f * expf(-b * b * 14)) continue;
    float m = .018f + 1.9f * powf(frand(&s), 18), t = frand(&s), px = lo / (2 * PI) * 8192, py = (.5f - la / PI) * 4096, sx = 1 / fmaxf(cosf(la), .1f), rd = .62f + .45f * (m > .6f);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3 * sx; x <= px + 3 * sx; x++) { if (y < 0 || y > 4095) continue; float dx = (x + .5f - px) / sx, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 8192 + ((x + 8192) & 8191)) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } } }
static void suncol(float v, float *o) { v = clampf(v, 0, 1.6f); o[0] = 0.10f + 1.7f * v; o[1] = 0.01f + 0.75f * v * v; o[2] = 0.002f + 0.22f * v * v * v; }
static float acc[H][W][3];
int main(int argc, char **argv) {
  Tex day = load("earth_day.rgb", 4096, 2048, 3, 1), night = load("earth_night.rgb", 2048, 1024, 3, 1);
  Tex cld = load("earth_clouds.g", 4096, 2048, 1, 0), spc = load("earth_spec.g", 2048, 1024, 1, 0);
  build(); mksky(); Tex skt = {8192, 4096, 3, sky};
  static uint8_t out[H][W][3];
  int N = (int)(37.0f * FPS + .5f), f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  const float hx = -.864f, hy = 0, hz = .504f;            // camera -> black hole (on the Milky Way band)
  const float yawH = atan2f(hz, hx), ct = cosf(0.41f), st = sinf(0.41f);
  float Ls[3] = {-.33f, -.28f, .90f}; { float l = sqrtf(Ls[0] * Ls[0] + Ls[1] * Ls[1] + Ls[2] * Ls[2]); for (int c = 0; c < 3; c++) Ls[c] /= l; }
  float Lk[3] = {.42f, -.55f, .72f}; { float l = sqrtf(Lk[0] * Lk[0] + Lk[1] * Lk[1] + Lk[2] * Lk[2]); for (int c = 0; c < 3; c++) Lk[c] /= l; }
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float tv0 = (float)f / FPS, t0 = tv0 < COLD ? CS + tv0 : tv0 < OF ? (CS + COLD) * powf(1 - (tv0 - COLD) / (OF - COLD), 1.6f) : tv0 - OF;
    int sub = STEP == 1 && ((tv0 >= COLD && tv0 < OF + .05f) || (t0 > 5.7f && t0 < 8.3f) || (t0 > 1.8f && t0 < 3.4f)) ? 3 : 1;
    memset(acc, 0, sizeof acc);
    for (int sb = 0; sb < sub; sb++) {
      float tv = tv0 + sb * .5f / FPS / sub, t = tv < COLD ? CS + tv : tv < OF ? (CS + COLD) * powf(1 - (tv - COLD) / (OF - COLD), 1.6f) : tv - OF;
      if (t > TEND) t = TEND;
      // ---- timeline
      float cx_ = clampf((t - 1.8f) / 1.2f, 0, 1), SR = t < 3.0f ? 400 * powf(1 - cx_, 2.2f) : 0, k = 1 - SR / 400.f;
      float hot = 1 + 1.6f * cx_ * cx_, fk = t > 3.0f ? expf(-(t - 3.0f) * 4.5f) : 0;
      float pan = sstep(5.8f, 8.2f, t), yaw = yawH - PI * pan, pitch = .07f * sinf(PI * pan), roll = .05f * sinf(PI * pan) + .015f * sinf(t * .23f);
      float u = clampf((t - 3.0f) / (TD0 - .1f - 3.0f), 0, 1), xa = 1 - (1 - u) * (1 - u), R = 330 * .045f / (1 - xa + .045f) * (1 + .09f * sstep(TD0, TEND, t));
      float prog = clampf((t - TD0) / (TD1 - TD0), 0, 1), adapt = sstep(18.0f, 21.5f, t), frz = sstep(23.6f, 33.2f, t);
      float shake = 3.5f * fk + 1.2f * sstep(1.8f, 3.0f, t) * (t < 3.0f);
      // ---- camera
      float Fx = cosf(pitch) * cosf(yaw), Fy = sinf(pitch), Fz = cosf(pitch) * sinf(yaw);
      float Rx = -sinf(yaw), Ry = 0, Rz = cosf(yaw);
      float Ux = Ry * Fz - Rz * Fy, Uy = Rz * Fx - Rx * Fz, Uz = Rx * Fy - Ry * Fx;
      { float cr = cosf(roll), sr = sinf(roll), rx = Rx * cr + Ux * sr, ry = Ry * cr + Uy * sr, rz = Rz * cr + Uz * sr, ux = Ux * cr - Rx * sr, uy = Uy * cr - Ry * sr, uz = Uz * cr - Rz * sr; Rx = rx; Ry = ry; Rz = rz; Ux = ux; Uy = uy; Uz = uz; }
      float shx = shake * sinf(t * 47), shy = shake * cosf(t * 39);
      // projected black hole / Sun centre and Earth centre
      float zh = hx * Fx + hy * Fy + hz * Fz, scx = -9999, scy = -9999; if (zh > .05f) { scx = 540 + FOC * (hx * Rx + hy * Ry + hz * Rz) / zh + shx; scy = 960 - FOC * (hx * Ux + hy * Uy + hz * Uz) / zh + shy; }
      float ze = -zh, ex = -9999, ey = -9999; if (ze > .05f) { ex = 540 - FOC * (hx * Rx + hy * Ry + hz * Rz) / ze; ey = 960 + FOC * (hx * Ux + hy * Uy + hz * Uz) / ze; }
      float sg = .55f + 1.5f * adapt; // star gain (camera exposure)
      memset(img, 0, sizeof img);
      // ---- sky with traced light bending around the hole
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
        float px = x + .5f - 540 - shx, py = y + .5f - 960 - shy;
        float dx = Fx * FOC + Rx * px - Ux * py, dy = Fy * FOC + Ry * px - Uy * py, dz = Fz * FOC + Rz * px - Uz * py, l = sqrtf(dx * dx + dy * dy + dz * dz); dx /= l; dy /= l; dz /= l;
        float ca = clampf(dx * hx + dy * hy + dz * hz, -1, 1), al = acosf(ca), cap = 0;
        if (k > 0 && al < AM) { float ppx = dx - hx * ca, ppy = dy - hy * ca, ppz = dz - hz * ca, pl = sqrtf(ppx * ppx + ppy * ppy + ppz * ppz) + 1e-9f; ppx /= pl; ppy /= pl; ppz /= pl;
          float q = sqrtf(al / AM) * NA - .5f; int i0 = clampf(q, 0, NA - 2); float fr = clampf(q - i0, 0, 1), P0 = tab_pinf[i0], P1 = tab_pinf[i0 + 1], P;
          if (P0 < 0 || P1 < 0) { cap = P0 < 0 && P1 < 0 ? 1 : (P0 < 0 ? 1 - fr : fr); P = P0 < 0 ? P1 : P0; if (P < 0) P = PI - al; } else P = P0 + (P1 - P0) * fr;
          float Pe = (PI - al) + k * (P - (PI - al)); float c = cosf(Pe), s = sinf(Pe); dx = -hx * c + ppx * s; dy = -hy * c + ppy * s; dz = -hz * c + ppz * s; }
        float la = asinf(clampf(dy, -1, 1)), lo = atan2f(dz, dx), sc[3]; samp(&skt, lo / (2 * PI), .5f - la / PI, sc);
        float g = sg * (1 - cap * k); img[y][x][0] = sc[0] * g; img[y][x][1] = sc[1] * g; img[y][x][2] = sc[2] * g;
      }
      // ---- Sun (before and during collapse)
      if (scx > -5000 && t < 3.05f) {
        float hb = 90 + SR * .25f;
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
          float dx = x + .5f - scx, dy = y + .5f - scy, d = sqrtf(dx * dx + dy * dy);
          if (d < SR + 1 && SR > .5f) { float qx = dx / SR, qy = dy / SR, q2 = fminf(qx * qx + qy * qy, 1), nz = sqrtf(1 - q2), c3[3], sq = 1 + 1.5f * cx_; // granules squeezed as it shrinks
            float F = 5 * sq, wx = fbmo(qx * F + 3, qy * F, nz * F + t * .05f, 4, .5f), n = fbmo(qx * F + wx * 1.6f, qy * F + wx * 1.3f, nz * F + t * .07f, 8, .72f);
            float fil = fabsf(fbmo(qx * 9 + 20, qy * 9 + wx * 2, nz * 9 + t * .03f, 5, .55f) - .5f), spot = sstep(.68f, .80f, fbmo(qx * 4 + 50, qy * 4, nz * 4, 3, .5f));
            float v = (0.30f + 2.1f * (n - 0.36f)) * (0.55f + 0.45f * powf(nz, .5f)) + 0.10f * sstep(.05f, 0, fil); v *= 1 - .75f * spot; v = v * v * 1.1f + .10f; v += .35f * powf(1 - nz, 3);
            if (SR < 180) v = v * SR / 180 + 1.35f * (1 - SR / 180.f);
            suncol(v * hot, c3); if (SR < 180) { float kk = 1 - SR / 180; c3[0] += kk * .8f; c3[1] += kk * 1.2f; c3[2] += kk * 1.3f; }
            float cov = clampf(SR + .5f - d, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + c3[c] * cov; }
          if (d > SR - 1) { float h = (d - SR) / hb, an = atan2f(dy, dx), arc = an * (SR + 40) / 90.f;
            float gl = .55f * expf(-h * 2.6f) + .22f * expf(-h * .8f) * (1 - .4f * cx_), s = fbmo(arc * 1.1f, h * 1.2f - t * .10f + cx_ * 2.5f, 4, 5, .6f); gl *= .65f + 1.0f * (s - .3f);
            float pxx = d - SR, fl = fbmo(arc * 2.6f + 7 + fbmo(arc, pxx / 60 - t * .2f, 2, 3, .5f) * 1.6f, pxx / 46.f - t * .45f + cx_ * 6, 9, 5, .6f);
            float pr = (1 - cx_) * sstep(.50f, .72f, fl) * expf(-pxx / 60.f) * sstep(SR * .45f + 30, 0, pxx) * 1.4f; gl *= hot * (SR > .5f ? 1 : 0);
            img[y][x][0] += gl + pr * 1.5f; img[y][x][1] += gl * .45f + pr * .42f; img[y][x][2] += gl * .16f + pr * .06f; }
        }
      }
      // ---- collapse flash + infalling shimmer ring
      if (scx > -5000 && (fk > .01f || (t > 2.2f && t < 3.0f))) {
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x + .5f - scx, dy = y + .5f - scy, d2 = dx * dx + dy * dy, g = 0;
          if (fk > .01f) { float w = 50 + 160 * (t - 3.0f); g += 1.2f * fk * expf(-d2 / (w * w)); float rr = sqrtf(d2), rw = 180 + 900 * (t - 3.0f); g += .5f * fk * expf(-powf((rr - rw) / 22, 2)); }
          if (t > 2.2f && t < 3.0f) { float a = (t - 2.2f) / .8f; g += .6f * a * expf(-d2 / (powf(SR + 40, 2))); }
          img[y][x][0] += g * .95f; img[y][x][1] += g * .92f; img[y][x][2] += g * 1.05f; }
      }
      // ---- Earth
      if (ex > -5000 && R > .6f) {
        float rot = .62f + t * .006f, el = 1, rad = fmaxf(R, 1.2f);
        float bright = fminf(1, R / 1.5f);
        #pragma omp parallel for
        for (int y = (int)fmaxf(0, ey - rad * 1.4f - 2); y < (int)fminf(H, ey + rad * 1.4f + 2); y++) for (int x = (int)fmaxf(0, ex - rad * 1.4f - 2); x < (int)fminf(W, ex + rad * 1.4f + 2); x++) {
          float dx = (x + .5f - ex) / rad, dy = (y + .5f - ey) / (rad * el), r2 = dx * dx + dy * dy, rr = sqrtf(r2), col[3];
          float thr = 1 - 2.04f * prog;
          if (r2 < 1) {
            float nz = sqrtf(1 - r2), qx = dx * ct + dy * st, qy = -dx * st + dy * ct, lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, nz), U = lon / (2 * PI) + rot, V = .5f - lat / PI;
            float dc[3], nc[3], cl, sp; samp(&day, U, V, dc); samp(&night, U, V, nc); samp(&cld, U + t * .0005f, V, &cl); samp(&spc, U, V, &sp);
            float gx = cosf(lat) * sinf(U * 2 * PI), gz = cosf(lat) * cosf(U * 2 * PI), gy = sinf(lat);
            float ndl = dx * Ls[0] + dy * Ls[1] + nz * Ls[2], lam = clampf(ndl * .92f + .08f, 0, 1); lam = lam * (1.3f - .3f * lam);
            float lit = 1 - sstep(thr - .012f, thr + .012f, ndl);
            // freezing: ice spreads from the poles, sea first, clouds thin out
            float ice = 0; if (frz > 0) { float nn = fbmo(gx * 3 + 5, gy * 3, gz * 3, 5, .6f), line = 1.62f - 1.75f * powf(frz, .8f) + (nn - .5f) * .55f; ice = sstep(line - .24f, line + .06f, fabsf(lat) + (nn - .5f) * .5f + .25f * frz * frz); ice *= sp > .3f ? 1 : .9f; }
            cl *= 1 - .35f * frz; float inz = fbmo(gx * 14 + 2, gy * 14, gz * 14, 5, .6f) + .5f * fabsf(fbmo(gx * 40, gy * 40 + 3, gz * 40, 3, .5f) - .5f) - .5f;
            float alb[3]; for (int c = 0; c < 3; c++) { float icec = (c == 0 ? .70f : c == 1 ? .77f : .88f) * (sp > .3f ? .62f + .5f * inz : .95f + .25f * inz) + .35f * dc[c]; float a = dc[c] * (1 - ice) + icec * ice; alb[c] = a * (1 - cl) + .60f * cl; }
            float lamK = clampf((dx * Lk[0] + dy * Lk[1] + nz * Lk[2]) * .85f + .15f, 0, 1), sl = .11f * adapt;
            for (int c = 0; c < 3; c++) col[c] = alb[c] * lam * 1.9f * lit + alb[c] * lamK * sl * (c == 0 ? .62f : c == 1 ? .78f : 1.05f);
            float nightf = fmaxf(sstep(.1f, -.15f, ndl), 1 - lit), on = sstep(TD0 + .05f, TD1 + .1f, t) * (t > TD0) + (ndl < .1f ? 1 : 0); on = clampf(on, 0, 1);
            float lights = fminf(.72f, sstep(.004f, .07f, nc[0]) * 1.6f) * nightf * on * (1 - .8f * cl) * (1 - .45f * frz) * (1 - .6f * ice * (sp > .3f)); col[0] += lights; col[1] += lights * .7f; col[2] += lights * .35f;
            float rim = powf(1 - nz, 2.6f) * (powf(clampf(ndl + .15f, 0, 1), 1.2f) * lit + .12f * adapt); col[0] += rim * .10f; col[1] += rim * .28f; col[2] += rim * .75f;
            float cov = clampf((1 - rr) * rad * .9f, 0, 1) * bright; for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov;
          }
          if (rr > .985f && rr < 1.3f) { float ndr = (dx * Ls[0] + dy * Ls[1]) / fmaxf(rr, 1e-3f), lit = 1 - sstep(thr - .05f, thr + .05f, ndr * .3f + .7f); float g = expf(-(rr - .985f) / .022f) * (powf(clampf(ndr * 1.1f + .6f, 0, 1), 1.2f) * lit + .09f * adapt) * bright; img[y][x][0] += g * .12f; img[y][x][1] += g * .35f; img[y][x][2] += g * .85f; }
        }
      }
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) acc[y][x][c] += img[y][x][c] / sub;
    }
    memcpy(img, acc, sizeof img);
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
