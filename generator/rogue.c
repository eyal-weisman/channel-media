// "What if a rogue planet passed closer than the Moon?" - vertical Short (1080x1920, 30 fps), raw RGB24 to stdout.
// Usage: rogue [first_frame end_frame]. Needs earth_day.rgb, earth_night.rgb, earth_clouds.g, earth_spec.g, moon.rgb in the cwd.
// One shot, no cold open, Earth always large in front. Video time = story time (slowed near the pass).
// 0-13 a Jupiter-mass rogue planet approaches (closest pass 150,000 km at TC) and pulls the Moon away;
// 13-20.5 Earth is stretched, oceans surge over the land, the crust cracks and glows, ash; 20.5-33 Earth is slung out
// of the solar system: the Sun shrinks to a star, the light fades, ice spreads from the poles. Every frame depends only on t.
#include "space.h"
#ifndef STEP
#define STEP 1
#endif
#define TC 13.0f
#define TF 20.5f
#define TOT 33
#define KCAM 7.0f
static float fbmo(float x, float y, float z, int o, float g) { float s = 0, a = 1, n = 0; for (int i = 0; i < o; i++) { s += a * vnoise(x, y, z); n += a; a *= g; float t = x * 2.03f + 1.7f; x = y * 2.03f + 9.2f; y = z * 2.03f + 3.1f; z = t; } return s / n; }
static Tex day, night, cld, spc, mtx;
static float T, KL[3] = {-.60f, .30f, .74f}, rot, tideA, flood, crack, ash, ice, sunI, lights, dR[3];
static float ct, st;
static float dot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static void norm3(float *a) { float l = sqrtf(dot3(a, a)) + 1e-9f; a[0] /= l; a[1] /= l; a[2] /= l; }
// Earth surface colour at unit normal n (x right, y down, z to the camera)
static void surf(const float *n, float vz, float *col) {
  float qx = n[0] * ct + n[1] * st, qy = -n[0] * st + n[1] * ct, lat = asinf(clampf(-qy, -1, 1)), lon = atan2f(qx, n[2]), U = lon / (2 * PI) + rot, V = .5f - lat / PI;
  float dc[3], nc[3], cl, sp; samp(&day, U, V, dc); samp(&night, U, V, nc); samp(&cld, U + T * .0008f, V, &cl); samp(&spc, U, V, &sp);
  float gx = cosf(lat) * sinf(U * 2 * PI), gz = cosf(lat) * cosf(U * 2 * PI), gy = sinf(lat);
  float k = dot3(n, KL), lk = clampf(k * .95f + .05f, 0, 1); lk *= 1.3f - .3f * lk;
  float al = fabsf(dot3(n, dR)); // tidal bulge: facing the rogue planet or directly away
  // ---- tidal surge: land near the coast goes under muddy water, foam lines
  float wet = sp;
  if (flood > 0 && sp < .5f) { float rr = flood * (.50f + .50f * al * al) * .20f, m = 0; for (int i = 0; i < 8; i++) { float a = i * .785f + .3f, s2; samp(&spc, U + cosf(a) * rr / (2 * PI) / fmaxf(cosf(lat), .2f), V + sinf(a) * rr / PI, &s2); m += s2; } m /= 8;
    float nn = fbmo(gx * 9 + 2, gy * 9, gz * 9 + T * .02f, 4, .6f); wet = fmaxf(sp, sstep(.10f, .45f, m + (nn - .5f) * .4f)); }
  float mud[3] = {.075f, .060f, .040f}, sea[3] = {.010f, .030f, .085f};
  for (int c = 0; c < 3; c++) { float w2 = clampf(wet - sp, 0, 1); dc[c] = dc[c] * (1 - w2) + mud[c] * w2; dc[c] = dc[c] * (1 - .35f * tideA * sp) + sea[c] * .35f * tideA * sp; }
  if (flood > 0) { float fo = fabsf(fbmo(gx * 14 + 5, gy * 14 + T * .05f, gz * 14, 4, .55f) - .5f), foam = flood * sstep(.03f, 0, fo) * clampf(wet - sp, 0, 1) * (1 - sstep(.5f, 1, wet - sp) * .6f) * .25f; for (int c = 0; c < 3; c++) dc[c] += foam * .5f; }
  // ---- ash from the cracks
  float an = fbmo(gx * 3.2f + 9, gy * 3.2f - T * .02f, gz * 3.2f, 6, .6f), as = ash * sstep(.50f, .78f, an);
  // ---- ice spreading from the poles over sea and land
  float frz = 0; if (ice > 0) { float edge = 1.35f - 1.5f * ice + (fbmo(gx * 5 + 3, gy * 5, gz * 5 + 7, 5, .6f) - .5f) * .5f; frz = sstep(edge, edge + .12f, fabsf(gy) + .25f * (1 - sp) * ice); float ic[3] = {.62f, .70f, .78f}; for (int c = 0; c < 3; c++) dc[c] = dc[c] * (1 - frz) + ic[c] * frz * (.85f + .15f * an); cl *= 1 - .7f * ice; }
  cl = clampf(cl * (1 - .35f * as), 0, 1);
  float lit = lk * 1.8f * sunI;
  for (int c = 0; c < 3; c++) { float a = dc[c] * (1 - cl) + .60f * cl; a = a * (1 - as) + (c == 0 ? .10f : c == 1 ? .085f : .075f) * as; col[c] = a * lit; }
  // city lights on the night side, they go out as the crust breaks
  float li = sstep(.004f, .07f, nc[0]) * .55f * sstep(.10f, -.15f, k) * (1 - .8f * cl) * lights * (1 - frz); col[0] += li; col[1] += li * .7f; col[2] += li * .35f;
  // ---- glowing cracks (magma)
  if (crack > 0) { float c1 = fabsf(fbmo(gx * 4 + 31, gy * 4, gz * 4, 6, .55f) - .5f), c2 = fabsf(fbmo(gx * 15 + 3, gy * 15 + 8, gz * 15, 4, .55f) - .5f), m1 = fbmo(gx * 4 + 11, gy * 4, gz * 4, 5, .6f);
    float reach = crack * (.35f + .55f * al), w1 = .005f + .020f * reach * sstep(.25f, .70f, m1), em = sstep(w1, 0, c1) * sstep(.15f, .5f, reach) * 1.6f + sstep(.012f * reach, 0, c2) * reach * sstep(.45f, .65f, m1) * .8f, pool = reach * reach * sstep(.70f, .86f, m1) * .9f;
    em = (em + pool) * (1 - .75f * frz) * (1 - .4f * cl); col[0] += em * 1.55f; col[1] += em * .38f; col[2] += em * .05f;
    }
  // atmosphere rim (thinner, bluer when lit; grey once frozen)
  float rim = powf(1 - clampf(vz, 0, 1), 2.6f), rl = powf(clampf(k + .18f, 0, 1), 1.2f) * sunI * (1 - .6f * ice);
  col[0] += rim * rl * .12f; col[1] += rim * rl * .30f; col[2] += rim * rl * .78f;
}
// rogue gas giant, bands warped by turbulence; deep red internal glow on the night side
static void giant(const float *n, float tt, float *col) {
  float ca = cosf(.28f), sa = sinf(.28f), nx = n[0] * ca + n[1] * sa, ny = -n[0] * sa + n[1] * ca, nz = n[2];
  float lat = asinf(clampf(-ny, -1, 1)), lon = atan2f(nx, nz) + tt * .045f, cx = cosf(lat) * cosf(lon), cz = cosf(lat) * sinf(lon), sy = sinf(lat);
  float wq = fbmo(cx * 3 + 4, sy * 9, cz * 3, 5, .6f), sw = fbmo(cx * 7 + 1, sy * 22 + wq * 3, cz * 7, 5, .55f);
  float b = sinf(sy * 17.0f + (wq - .5f) * 3.2f + (sw - .5f) * 1.2f), b2 = sinf(sy * 41.0f + (sw - .5f) * 4 + 1.3f);
  float c3[3] = {.26f, .11f, .07f}, dark[3] = {.06f, .03f, .03f}, pale[3] = {.50f, .33f, .20f}, teal[3] = {.07f, .14f, .16f};
  float tb = powf(.5f + .5f * b, 1.6f), tp = sstep(.3f, .9f, .5f + .5f * b2) * .60f, tq = sstep(.62f, .80f, sw) * sstep(.2f, .6f, fabsf(sy));
  for (int c = 0; c < 3; c++) { float v = c3[c] * (1 - tb) + pale[c] * tb; v = v * (1 - tp) + dark[c] * tp; v = v * (1 - tq) + teal[c] * tq; col[c] = v; }
  float st_ = sstep(.035f, 0, fabsf(fbmo(cx * 12 + 2, sy * 30, cz * 12, 4, .55f) - .5f)) * .25f; for (int c = 0; c < 3; c++) col[c] *= 1 + st_;
  float k = dot3(n, KL), lk = powf(clampf(k * 1.05f + .02f, 0, 1), 1.1f) * 1.45f * sunI, ng = sstep(.05f, -.5f, k) * (.020f + .03f * wq);
  for (int c = 0; c < 3; c++) col[c] *= lk; col[0] += ng * 1.0f; col[1] += ng * .18f; col[2] += ng * .05f;
  float rim = powf(1 - clampf(nz, 0, 1), 3.0f), rl = clampf(k + .25f, 0, 1) * sunI; col[0] += rim * rl * .35f; col[1] += rim * rl * .24f; col[2] += rim * rl * .16f;
}
static float *sky;
static void mksky(void) { sky = calloc(4096 * 4096 * 3, 4); uint32_t s = 11;
  #pragma omp parallel for
  for (int y = 0; y < 4096; y++) for (int x = 0; x < 4096; x++) { float b = ((x - 2048) * .55f + (y - 2048) * .83f + 250) / 900.f, band = expf(-b * b), n = fbmo(x / 420.f, y / 420.f, 4, 6, .6f), du = sstep(.46f, .62f, fbmo(x / 260.f + 9, y / 260.f, 6, 6, .62f)) * expf(-b * b * 3), m = band * (.004f + .05f * powf(sstep(.38f, .80f, n), 1.4f)) * (1 - .85f * du); float *p = sky + (y * 4096 + x) * 3; p[0] = m; p[1] = m * .80f; p[2] = m * .80f; }
  for (int i = 0; i < 16000; i++) { float px = frand(&s) * 4096, py = frand(&s) * 4096, m = .03f + 1.8f * powf(frand(&s), 14), t = frand(&s), rd = .75f + .5f * (m > .6f);
    for (int y = py - 3; y <= py + 3; y++) for (int x = px - 3; x <= px + 3; x++) { if (y < 0 || x < 0 || y > 4095 || x > 4095) continue; float dx = x + .5f - px, dy = y + .5f - py, w = m * expf(-(dx * dx + dy * dy) / (rd * rd)); float *p = sky + (y * 4096 + x) * 3; p[0] += w * (.75f + .5f * t); p[1] += w * .95f; p[2] += w * (1.3f - .55f * t); } } }
// story numbers (match the captions in make_rogue_short.sh)
static float hoursTo(float t) { return 24 * powf(fmaxf(0, 1 - t / TC), 1.6f); }
static float distKm(float t) { if (t < TC) { float h = hoursTo(t) * 90000; return sqrtf(2.25e10f + h * h); } float h = (t - TC) * 70000 * (1 + (t - TC) * .9f); return sqrtf(2.25e10f + h * h); }
static float auSun(float t) { float d = t > TF ? 730 * powf((t - TF) / (TOT - TF), 2) : 0; return 1 + 4.2f * powf(d / 192, .85f); }
int main(int argc, char **argv) {
  day = load("earth_day.rgb", 4096, 2048, 3, 1); night = load("earth_night.rgb", 2048, 1024, 3, 1); cld = load("earth_clouds.g", 4096, 2048, 1, 0); spc = load("earth_spec.g", 2048, 1024, 1, 0); mtx = load("moon.rgb", 2048, 1024, 3, 1);
  mksky(); Tex skt = {4096, 4096, 3, sky}; ct = cosf(.41f); st = sinf(.41f); norm3(KL);
  static uint8_t out[H][W][3]; int N = TOT * FPS, f0 = argc > 2 ? atoi(argv[1]) : 0, f1 = argc > 2 ? atoi(argv[2]) : N;
  for (int f = f0; f < f1 && f < N; f += STEP) {
    float t = T = (float)f / FPS, q = t - TC, w = t - TF;
    float au = auSun(t); sunI = powf(au, -.62f); // auto exposure: the real light falls as 1/r^2
    float near = expf(-q * q / 9.0f); tideA = sstep(7, TC, t) * (1 - .55f * sstep(TC + 3, TF + 3, t));
    flood = sstep(TC - 2.5f, TC + 2.5f, t); crack = sstep(TC + .8f, TF, t); ash = .75f * sstep(TC + 2.5f, TF + 2, t) * (1 - .5f * sstep(TF + 4, TOT, t));
    ice = sstep(TF + 2.5f, TOT - .5f, t); lights = 1 - sstep(TC, TC + 4, t); rot = .55f - t * .006f;
    float shake = 9 * near * sstep(6, TC, t) + 4 * sstep(TC, TC + 3, t) * (1 - sstep(TF - 1, TF + 1.5f, t)) + 14 * expf(-fmaxf(w, 0) * 2.5f) * (w > 0), shx = shake * sinf(t * 53), shy = shake * cosf(t * 41);
    // rogue planet path on screen (behind Earth); radius from the real distance, compressed
    float D = distKm(t), RG = 470 * powf(150000 / D, .80f), gx, gy;
    if (t < TC) { float u = 1 - powf(fmaxf(0, 1 - t / TC), 1.3f); gx = 230 + 290 * u; gy = 820 - 140 * u; } else { float u = q / (TOT - TC); gx = 520 + 560 * powf(u, 1.25f); gy = 680 - 150 * u; RG = 470 * powf(150000 / D, .50f) * (1 - .45f * sstep(TF, TOT, t)); }
    gx += shx * .4f; gy += shy * .4f;
    float ex = 540 + shx, ey = 1240 + shy + 6 * sinf(t * .4f), R = 300;
    float dx0 = gx - ex, dy0 = gy - ey, dl = hypotf(dx0, dy0); dR[0] = dx0 / dl; dR[1] = dy0 / dl; dR[2] = -.35f; norm3(dR);
    float str = .13f * near * sstep(8, TC, t) + .04f * sstep(TC, TF, t) * (1 - sstep(TF, TF + 4, t)); // tidal stretch
    // Moon: orbit, pulled toward the rogue, then flung away up-left past it
    float mx, my, mr = 70, mvis = 1; { float ma = 2.25f - t * .012f, ox = ex + cosf(ma) * 470, oy = ey - 360 + sinf(ma) * 60; float p = sstep(7.5f, TC + .5f, t), p2 = sstep(TC + .2f, TC + 4.5f, t);
      float tx = gx - RG * .55f, ty = gy + RG * .62f; mx = ox * (1 - p) + tx * p; my = oy * (1 - p) + ty * p; mx += (-900) * p2 * p2; my += (-520) * p2 * p2; mr *= 1 - .45f * p2; mvis = 1 - sstep(.85f, 1, p2); }
    float sun_x = 90, sun_y = 1640, sunR = 34 * powf(au, -.9f), sunB = 1.0f / (au * au);
    memset(img, 0, sizeof img);
    // ---- sky (drifts faster once Earth is slung away)
    float drift = t * 5 + 60 * powf(fmaxf(w, 0), 1.5f) / 4;
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float c3[3]; samp(&skt, (x + 1500 - drift) / 4096.f, (y + 1000 + drift * .3f) / 4096.f, c3); for (int c = 0; c < 3; c++) img[y][x][c] += c3[c] * .45f; }
    // ---- Sun: glare from the lower left, later a shrinking star
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x - sun_x, dy = y - sun_y, d = sqrtf(dx * dx + dy * dy), g = 1.3f * sunB * expf(-d / (70 * sqrtf(sunB) + 14)) + .05f * sunB * expf(-d / (260 * sqrtf(sunB) + 40)) + (d < sunR ? 6.0f : 6.0f * expf(-(d - sunR) / 6)) * fminf(1, sunR / 10 + .3f);
      img[y][x][0] += g * 1.05f; img[y][x][1] += g * .95f; img[y][x][2] += g * .80f; }
    // ---- rogue planet
    { int y0 = fmaxf(0, gy - RG * 1.3f), y1 = fminf(H, gy + RG * 1.3f);
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = y0; y < y1; y++) for (int x = (int)fmaxf(0, gx - RG * 1.3f); x < (int)fminf(W, gx + RG * 1.3f); x++) { float X = (x + .5f - gx) / RG, Y = (y + .5f - gy) / RG, d2 = X * X + Y * Y, d = sqrtf(d2);
        if (d < 1.0f) { float n[3] = {X, Y, sqrtf(1 - d2)}, col[3]; giant(n, t, col); float cov = clampf((1 - d) * RG, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov; }
        if (d > .97f && d < 1.25f) { float nk = (X * KL[0] + Y * KL[1]) / d, g = expf(-(d - .985f) / .03f) * powf(clampf(nk + .25f, 0, 1), 1.3f) * sunI * .30f; img[y][x][0] += g * 1.0f; img[y][x][1] += g * .70f; img[y][x][2] += g * .50f; } } }
    // ---- Moon (in front of the rogue planet)
    if (mvis > 0) { int y0 = fmaxf(0, my - mr * 1.2f), y1 = fminf(H, my + mr * 1.2f);
      for (int y = y0; y < y1; y++) for (int x = (int)fmaxf(0, mx - mr * 1.2f); x < (int)fminf(W, mx + mr * 1.2f); x++) { float X = (x + .5f - mx) / mr, Y = (y + .5f - my) / mr, d2 = X * X + Y * Y; if (d2 >= 1) continue; float n[3] = {X, Y, sqrtf(1 - d2)}, c3[3]; samp(&mtx, atan2f(n[0], n[2]) / (2 * PI) + .25f + t * .01f, .5f + asinf(n[1]) / PI, c3);
        float k = clampf(dot3(n, KL), 0, 1) * 2.4f * sunI, cov = clampf((1 - sqrtf(d2)) * mr, 0, 1) * mvis; for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + c3[c] * k * cov; } }
    // ---- streams of dust pulled off the Moon toward the giant
    // ---- Earth (stretched along the tidal axis)
    { float ax = dR[0], ay = dR[1], al = hypotf(ax, ay); ax /= al; ay /= al; float sa = 1 + str, sc = 1 - str * .5f;
      #pragma omp parallel for schedule(dynamic, 8)
      for (int y = (int)(ey - R * 1.5f); y < (int)fminf(H, ey + R * 1.5f); y++) for (int x = (int)fmaxf(0, ex - R * 1.5f); x < (int)fminf(W, ex + R * 1.5f); x++) {
        float X0 = (x + .5f - ex) / R, Y0 = (y + .5f - ey) / R, pa = X0 * ax + Y0 * ay, pc = -X0 * ay + Y0 * ax; pa /= sa; pc /= sc; float X = pa * ax - pc * ay, Y = pa * ay + pc * ax;
        float d[3] = {X, Y, -KCAM}; norm3(d); float b = KCAM * d[2], disc = b * b - (KCAM * KCAM - 1), rr = sqrtf(X * X + Y * Y), lim = 1 / sqrtf(1 - 1 / (KCAM * KCAM));
        if (disc > 0) { float s = -b - sqrtf(disc), n[3] = {d[0] * s, d[1] * s, KCAM + d[2] * s}, col[3], vz = -dot3(n, d); surf(n, vz, col); float cov = clampf((lim - rr) * R * sc, 0, 1); for (int c = 0; c < 3; c++) img[y][x][c] = img[y][x][c] * (1 - cov) + col[c] * cov; }
        float rn = rr / lim; if (rn > .985f && rn < 1.4f) { float nk = (X * KL[0] + Y * KL[1]) / rr, g = expf(-(rn - .985f) / .024f) * powf(clampf(nk * 1.1f + .18f, 0, 1), 1.2f) * sunI * (1 - .6f * ice), ga = expf(-(rn - .985f) / .06f) * ash * .25f * powf(clampf(nk + .3f, 0, 1), 1.5f) * sunI;
          img[y][x][0] += g * .14f + ga * .55f; img[y][x][1] += g * .36f + ga * .45f; img[y][x][2] += g * .90f + ga * .38f; } } }
    // ---- bloom + tone map
    #pragma omp parallel for
    for (int y = 0; y < H / 4; y++) for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += fminf(fmaxf(0, img[y * 4 + j][x * 4 + i][c] - .8f), 3); bl[y][x][c] = s / 16; }
    for (int p = 0; p < 3; p++) { int rd = 3 + p * 4;
      for (int y = 0; y < H / 4; y++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < W / 4; i++) { if (i + rd < W / 4) s += bl[y][i + rd][c]; if (i - rd - 1 >= 0) s -= bl[y][i - rd - 1][c]; if (i >= 0) bt[y][i][c] = s / (2 * rd + 1); } }
      for (int x = 0; x < W / 4; x++) for (int c = 0; c < 3; c++) { float s = 0; for (int i = -rd; i < H / 4; i++) { if (i + rd < H / 4) s += bt[i + rd][x][c]; if (i - rd - 1 >= 0) s -= bt[i - rd - 1][x][c]; if (i >= 0) bl[i][x][c] = s / (2 * rd + 1); } } }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
      float fx = clampf(x / 4.f - .375f, 0, W / 4 - 1.01f), fy = clampf(y / 4.f - .375f, 0, H / 4 - 1.01f); int x0 = fx, y0 = fy; float ax = fx - x0, ay = fy - y0, vx = (x - 540) / 760.f, vy = (y - 960) / 1250.f, vig = 1 - .3f * (vx * vx + vy * vy);
      vig *= 1 - .62f * sstep(600, 170, y); // keep the caption area dark
      float gn = ((hsh(x * 3u + y * 7919u + f * 104729u) & 255) / 255.f - .5f) * .012f;
      for (int c = 0; c < 3; c++) { float b = (bl[y0][x0][c] * (1 - ax) + bl[y0][x0 + 1][c] * ax) * (1 - ay) + (bl[y0 + 1][x0][c] * (1 - ax) + bl[y0 + 1][x0 + 1][c] * ax) * ay;
        float v = (img[y][x][c] + b * 1.1f) * vig; v = powf(clampf(1 - expf(-v * 1.2f), 0, 1), 1 / 2.2f) + gn; out[y][x][c] = clampf(v * 255 + .5f, 0, 255); } }
    fwrite(out, 1, sizeof out, stdout);
  }
  return 0;
}
