// "What if Earth fell into the Sun?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Usage: sun [first_frame end_frame]. Needs the same rasters as moon.c in the current directory.
// Physics (radial free fall from 1 AU): r = (1+cos e)/2 AU, day = 64.57*(e+sin e)/pi, e(t) = 3.005*(1-(1-t/26.5)^1.35).
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define TI 26.5f   // impact
#define TC 31.6f   // cut back to the safe Earth
#define NJ 9000
static float LX, LY, LZ;
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static void suncol(float v, float *o) { // SDO-like palette: deep red -> orange -> pale yellow
  v = clampf(v, 0, 1.6f); o[0] = 0.10f + 1.7f * v; o[1] = 0.01f + 0.75f * v * v; o[2] = 0.002f + 0.22f * v * v * v; }
int main(int argc, char **argv) {
  Tex day = load("earth_day.rgb", 4096, 2048, 3, 1), night = load("earth_night.rgb", 2048, 1024, 3, 1);
  Tex cld = load("earth_clouds.g", 4096, 2048, 1, 0), spc = load("earth_spec.g", 2048, 1024, 1, 0);
  static uint8_t out[H][W][3];
  int N = 38 * FPS, f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  static float jr[NJ][6]; uint32_t seed = 99; for (int i = 0; i < NJ; i++) for (int k = 0; k < 6; k++) jr[i][k] = frand(&seed);
  const float ct = cosf(0.41f), st = sinf(0.41f);
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float tv = (float)f / FPS; // cold open (climax) -> fast rewind -> story
    float t = tv < 2.2f ? 25.6f + tv : tv < 2.9f ? 27.8f * powf(1 - (tv - 2.2f) / .7f, 2) : tv - 2.9f; int safe = t >= TC; float ts = safe ? t - TC : t, tf = safe ? 0 : t;
    float u = clampf(tf / TI, 0, 1), e = 3.005f * (1 - powf(1 - u, 1.35f)), r = (1 + cosf(e)) / 2;
    // Sun on screen: apparent size grows as 1/r (capped)
    float SR = 1 / (1 / 2300.f + 1 / (62.f / r)); float limb = 1500 - 300 * sstep(60, 1100, SR);
    float scx = 640 - 100 * sstep(80, 900, SR), scy = limb + SR; if (t > TI && !safe) limb = scy - SR;
    // Earth
    float fall = sstep(23.8f, TI, tf); fall *= fall;
    float ex = 540, ey = 860 + 10 * sinf(ts * 0.5f), R = 250 * (1 + 0.05f * sstep(0, 12, tf)) * (1 - 0.35f * sstep(14, 23.5f, tf));
    ey += (limb + 10 - ey) * fall; R *= 1 - 0.50f * fall;
    float shake = tf > TI ? 14 * expf(-(tf - TI) * 2.2f) : 2.5f * sstep(17, 26, tf); if (safe) shake = 0;
    float shx = shake * sinf(t * 53), shy = shake * cosf(t * 41); ex += shx; ey += shy; scx += shx; scy += shy;
    { float lx = scx - ex, ly = fminf(scy, ey + 900) - ey, l = sqrtf(lx * lx + ly * ly); lx /= l; ly /= l; float fr = 0.62f - 0.25f * sstep(10, 22, tf); LX = lx * sqrtf(1 - fr * fr); LY = ly * sqrtf(1 - fr * fr); LZ = fr; }
    float I = 1 + 0.5f * sstep(6, 16, tf), steam = sstep(12.5f, 20, tf), melt = sstep(19.2f, 25.5f, tf), tail = sstep(11, 20, tf) * (1 - 0.7f * fall);
    // ---- stars (drift sideways = orbital motion; stop when Earth stops)
    float drift = safe ? 40 + ts * 60 : 40 - 40 * expf(-t * 2.2f);
    memset(img, 0, sizeof img);
    float dim = 1 - 0.85f * sstep(12, 20, tf);
    for (int i = 0; i < 1500; i++) { uint32_t a = hsh(i * 77 + 5), b = hsh(a), c = hsh(b); float X = fmodf((a & 0xffff) / 65536.f * (W + 40) + drift * (0.4f + 0.6f * ((c >> 8) & 255) / 255.f), W + 40) - 20, Y = (b & 0xffff) / 65536.f * H, m = powf((c & 255) / 255.f, 5) * 0.9f + 0.03f; splat(X, Y, 0.8f + 0.5f * m, m * dim, m * dim, m * 1.1f * dim); }
    // ---- Sun
    float hb = 90 + SR * 0.25f; int oct = 5 + (int)clampf(log2f(SR / 60), 0, 5); float bright = 1 + 0.9f * (tf > TI ? expf(-(tf - TI) * 1.6f) : 0);
    int near_ = SR > 180; float wave = tf > TI ? (tf - TI) * 560 : -1;
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float dx = x + .5f - scx, dy = y + .5f - scy, d = sqrtf(dx * dx + dy * dy);
      if (d < SR + 1) {
        float qx = dx / SR, qy = dy / SR, q2 = fminf(qx * qx + qy * qy, 1), nz = sqrtf(1 - q2), c3[3];
        float F = 5, wx = fbmo(qx * F + 3, qy * F, nz * F + t * 0.05f, 4, .5f), n = fbmo(qx * F + wx * 1.6f, qy * F + wx * 1.3f, nz * F + t * 0.07f, oct, .72f);
        float fil = fabsf(fbmo(qx * 9 + 20, qy * 9 + wx * 2, nz * 9 + t * 0.03f, 5, .55f) - .5f), spot = sstep(.68f, .80f, fbmo(qx * 4 + 50, qy * 4, nz * 4, 3, .5f));
        float v = (0.30f + 2.1f * (n - 0.36f)) * (0.55f + 0.45f * powf(nz, .5f)) + 0.10f * sstep(.05f, 0, fil); v *= 1 - .75f * spot; v = v * v * 1.1f + .10f; v += .35f * powf(1 - nz, 3);
        if (!near_) v = v * SR / 180 + 1.35f * (1 - SR / 180.f);
        if (wave > 0) { float w = hypotf(x - 540.f, (y - limb) * 1.6f); v += 0.9f * expf(-powf((w - wave) / 38, 2)) * expf(-(tf - TI) * 0.9f); v += 1.6f * expf(-w * w / 60000) * expf(-(tf - TI) * 1.3f); }
        suncol(v * bright, c3); if (!near_) { float k = 1 - SR / 180; c3[1] += k * 0.9f; c3[2] += k * 0.7f; }
        float cov = clampf(SR + .5f - d, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + c3[c] * cov;
      }
      if (d > SR - 1) {
        float h = (d - SR) / hb, an = atan2f(dy, dx), arc = an * (SR + 40) / 90.f;
        float g = 0.55f * expf(-h * 2.6f) + 0.22f * expf(-h * 0.8f) * (1 - .62f * sstep(150, 700, SR));
        if (near_) { float k = sstep(180, 420, SR), s = fbmo(arc * 1.1f, h * 1.2f - t * 0.10f, 4, 5, .6f); g *= 1 - k * .45f + k * 1.1f * (s - .3f);
          float px = (d - SR), fl = fbmo(arc * 2.6f + 7 + fbmo(arc, px / 60 - t * .2f, 2, 3, .5f) * 1.6f, px / 46.f - t * 0.45f, 9, 5, .6f), ht = 25 + 130 * sstep(.45f, .75f, fbmo(arc * .5f, t * .05f, 1, 3, .5f)); float pr = k * sstep(.50f, .72f, fl) * expf(-px / fminf(ht, SR * .16f)) * sstep(SR * .45f + 30, 0, px) * 1.4f;
          img[y][x][0] += pr * 1.5f; img[y][x][1] += pr * .42f; img[y][x][2] += pr * .06f; }
        img[y][x][0] += g * 1.0f * bright; img[y][x][1] += g * .45f * bright; img[y][x][2] += g * .16f * bright;
      }
    }
    if (!(tf > TI)) {
      // ---- steam/dust tail blown away from the Sun
      float ux = -LX, uy = -LY, ul = sqrtf(ux * ux + uy * uy); ux /= ul; uy /= ul;
      if (tail > 0) {
        #pragma omp parallel for
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
          float dx = (x - ex) / R, dy = (y - ey) / R, a = dx * ux + dy * uy, b = -dx * uy + dy * ux; if (a < -1.1f) continue;
          float wd = 1.02f + 0.22f * fmaxf(a, 0), p = b / wd; if (fabsf(p) > 1.6f) continue;
          float body = expf(-powf(fabsf(p), 4) * 1.4f) * expf(-fmaxf(a, 0) * .62f) * sstep(-1.0f, .5f, a);
          float s = fbmo(b * 3.4f + 5, a * .8f - t * 2.2f, 3, 5, .6f), s2 = fbmo(b * 9 + 5, a * 1.0f - t * 3.2f, 8, 4, .6f); float v = tail * body * sstep(.32f, .78f, s * .65f + s2 * .35f) * .75f;
          float hot = melt * (1 - sstep(0, 2.2f, a));
          img[y][x][0] += v * (.75f + .7f * hot); img[y][x][1] += v * (.62f - .1f * hot); img[y][x][2] += v * (.55f - .42f * hot);
        }
      }
      // ---- Earth
      float rot = 0.56f - ts * 0.012f, el = 1 + 0.35f * fall; float inv = 1 / sqrtf(el);
      #pragma omp parallel for
      for (int y = (int)fmaxf(0, ey - R * 1.5f); y < (int)fminf(H, ey + R * 1.5f); y++) for (int x = (int)fmaxf(0, ex - R * 1.3f); x < (int)fminf(W, ex + R * 1.3f); x++) {
        float dx = (x + .5f - ex) / (R * inv), dy = (y + .5f - ey) / (R * el), r2 = dx * dx + dy * dy, rr = sqrtf(r2), col[3];
        float ndr = (dx * LX + dy * LY) / fmaxf(rr, 1e-3f);
        if (r2 < 1) {
          float nz = sqrtf(1 - r2), qx = dx * ct + dy * st, qy = -dx * st + dy * ct, lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, nz), U = lon / (2 * PI) + rot, V = .5f - lat / PI;
          float dc[3], nc[3], cl, sp; samp(&day, U, V, dc); samp(&night, U, V, nc); samp(&cld, U + ts * .0006f, V, &cl); samp(&spc, U, V, &sp);
          float gx = cosf(lat) * sinf(U * 2 * PI), gz = cosf(lat) * cosf(U * 2 * PI), gy = sinf(lat);
          float ndl = dx * LX + dy * LY + nz * LZ, lam = clampf(ndl * .92f + .08f, 0, 1); lam = lam * (1.3f - .3f * lam);
          float boil = 0; if (steam > 0) { float b1 = fbmo(gx * 4 + 3, gy * 4 - t * .10f, gz * 4, 6, .6f); boil = steam * .9f * sstep(.58f - .26f * steam * clampf(ndl + .3f, 0, 1), .86f - .12f * steam, b1 + .08f * sp); }
          cl = clampf(cl * .92f * (1 - .5f * melt) + boil * (1 - .75f * melt), 0, 1);
          float dry = steam * .7f; for (int c = 0; c < 3; c++) { float land[3] = {.30f, .20f, .11f}; dc[c] = dc[c] * (1 - dry * (1 - sp)) + land[c] * dry * (1 - sp); }
          for (int c = 0; c < 3; c++) col[c] = (dc[c] * (1 - cl) + (.60f - .30f * steam) * cl) * lam * 1.9f * I * (c == 0 ? 1 + .15f * steam : c == 2 ? 1 - .35f * steam : 1 - .08f * steam);
          float lights = sstep(.05f, .22f, nc[0]) * .9f * sstep(.1f, -.15f, ndl) * (1 - .85f * cl) * (1 - steam); col[0] += lights; col[1] += lights * .7f; col[2] += lights * .35f;
          if (melt > 0) { // rock melts where the Sun is high
            float m1 = fbmo(gx * 5 + 11, gy * 5, gz * 5, 6, .6f), ck = fabsf(fbmo(gx * 7 + 31, gy * 7, gz * 7, 5, .55f) - .5f);
            float hot = melt * sstep(.75f - 1.15f * melt, 1.15f - 1.0f * melt, ndl + (m1 - .5f) * 1.1f), crust = sstep(.40f, .62f, m1);
            float em = hot * (.10f + .55f * (1 - crust) * (1 - crust) + 1.0f * sstep(.05f, 0, ck));
            for (int c = 0; c < 3; c++) col[c] *= 1 - .85f * hot; col[0] += em * 1.25f; col[1] += em * .25f * (1 + .5f * hot); col[2] += em * .04f; }
          float rim = powf(1 - nz, 2.6f) * powf(clampf(ndl + .15f, 0, 1), 1.2f); col[0] += rim * (.10f + .8f * steam); col[1] += rim * (.28f + .15f * steam); col[2] += rim * (.75f - .65f * steam);
          float cov = clampf((1 - rr) * R * .9f, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov;
        }
        if (rr > .985f && rr < 1.3f) { float g = expf(-(rr - .985f) / (.022f + .05f * steam)) * powf(clampf(ndr * 1.1f + .14f, 0, 1), 1.2f) * (1 + .9f * steam); img[y][x][0] += g * (.12f + 1.0f * steam); img[y][x][1] += g * (.35f + .1f * steam); img[y][x][2] += g * (.85f - .72f * steam); }
      }
    } else if (!safe) {
      // ---- impact: flash + plasma arcs falling back
      float q = tf - TI, fk = expf(-q * 4); if (fk > .01f) { float w = 170 + 900 * q; for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float d2 = ((x - ex) * (x - ex) + (y - limb) * (y - limb)) / (w * w); if (d2 < 9) { float g = expf(-d2) * fk; add(x, y, 3 * g, 2.1f * g, 1.2f * g); } } }
      for (int i = 0; i < NJ; i++) { float *j = jr[i], an = -PI / 2 + (j[0] + j[1] - 1) * 1.05f, sp = 160 + 1000 * powf(j[2], 1.6f), G = 520, y = sinf(an) * sp * q + .5f * G * q * q; if (y > 6) continue; float x = cosf(an) * sp * q, a = clampf(1.3f - q * .62f, 0, 1) * (.25f + .5f * j[3]); float vx = cosf(an) * sp, vy = sinf(an) * sp + G * q;
        for (int k = 0; k < 4; k++) splat(ex + x - vx * k * .008f, limb + y - vy * k * .008f, .9f + 1.5f * j[4] * j[4], a * 1.2f, a * .42f, a * .08f); }
    }
    // ---- bloom + tone map
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += fminf(fmaxf(0, img[y * 4 + j][x * 4 + i][c] - .8f), 3); bl[y][x][c] = s / 16; }
    for (int p = 0; p < 3; p++) { int rd = 3 + p * 4;
      for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) s += bl[y][i + rd][c]; if (i - rd - 1 >= 0) s -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = s / (2 * rd + 1); } }
      for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) s += bt[i + rd][x][c]; if (i - rd - 1 >= 0) s -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = s / (2 * rd + 1); } } }
    float fade = sstep(0, .45f, fabsf(t - TC)); 
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float fx = clampf(x / 4.f - .375f, 0, W / 4 - 1.01f), fy = clampf(y / 4.f - .375f, 0, H / 4 - 1.01f); int x0 = fx, y0 = fy; float ax = fx - x0, ay = fy - y0, vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - .3f * (vx * vx + vy * vy);
      float gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .012f;
      for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax) + bl[y0][x0 + 1][c] * ax) * (1 - ay) + (bl[y0 + 1][x0][c] * (1 - ax) + bl[y0 + 1][x0 + 1][c] * ax) * ay;
        float v = (img[y][x][c] + b * 1.1f) * vig * fade; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
