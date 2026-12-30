// "What if Stephenson 2-18 replaced the Sun?" (short21 v2): shot + extra pass for long/five_ways/scenes.c
// build: -DW=1080 -DH=1920 -DFPS_=30 -DSHOTS='"../../generator/giant.h"' -DEXTRA
// Phase 1 (0-T1, Earth radii): Earth in front, the Sun behind it swells into the giant, its surface comes down on Earth.
// Phase 2 (T1-T3, AU): wide view of the solar system, the star keeps growing past Mars, Jupiter, Saturn; then a dive into it.
// Phase 3 (T3-end, Earth radii): Earth inside the star: steam, lava, vapour tail, fades into the glow.
// make_giant_short.py repeats the timing functions (stars(), the phase-2 camera) for the counter and the labels: keep them in step.
#define T1 2.45f
#define T2 7.45f
#define T3 10.5f
#define DS 600.f   // star centre to Earth in phase 1, Earth radii (the Sun is to scale against this: radius 2.8)
#define RSUN 2.8f
#ifndef FLASH3
#define FLASH3 2.4f
#endif
static float ezz(float a, float b, float s) { return sstep(a, b, s); }
static int PH; static float camD, flashK, tailK, hotK, fadeE, Rs, Rau, u4; static V flow, Cs;
// star radius in solar radii
static float stars(float s) { if (s < T1) { float p = clampf((s - .8f) / 1.6f, 0, 1), q = 1 - powf(1 - p, 2.2f); return expf(logf(616 / RSUN) * q); } float q = clampf((s - T1) / (T2 - T1), 0, 1); return 215 * powf(10, 1 - (1 - q) * (1 - q)); }
static const float PA[3] = {1.524f, 5.203f, 9.537f}, PAN[3] = {0.30f, 2.05f, 0.70f};
static void cam2(float s, V *o, V *ta) { float cd = 40 + 14 * ezz(T1, T2 + .2f, s) - 5 * ezz(T2 + .2f, 9.2f, s), el = .62f - .08f * ezz(T1, T2, s), az = .35f + .05f * s;
  float dv = ezz(9.2f, T3, s); dv = dv * dv; float R = .00465f * stars(s); cd = cd * (1 - dv) + R * 1.03f * dv; el = el * (1 - dv) + .05f * dv;
  *o = v3(cd * sinf(az) * cosf(el), cd * sinf(el), cd * cosf(az) * cosf(el)); *ta = v3(0, cd * .13f * (1 - dv), 0); }
static int setshot(const char *nm, float s, float D) { (void)nm; (void)D; starG = .9f; shake = 0; flashK = tailK = fadeE = 0; hotK = 0;
  if (s < T1) { PH = 1; float N = stars(s); Rs = RSUN * N; KL = nrm(v3(.035f, .135f, -1)); Cs = mul(KL, DS); float g = sstep(1, 40, N);
    KC = lerp3(v3(1.9f, 1.9f, 1.9f), v3(3.2f, 1.30f, .45f), g); KC = mul(KC, 1 + 1.5f * sstep(100, 600, Rs)); lights = 1; hotK = g; steam = .25f * sstep(300, 600, Rs);
    V o = v3(.35f, .85f + .25f * sstep(0, T1, s), 6.6f - .5f * sstep(0, T1, s)); shake = 26 * sstep(380, 600, Rs); cam(o, v3(0, .95f, 0), 40, -.03f); eRot = .80f; return 1; }
  if (s < T3) { PH = 2; eOn = 0; Rau = .00465f * stars(s); V o, ta; cam2(s, &o, &ta); cam(o, ta, 40, 0); return 1; }
  PH = 3; float u = s - T3; u4 = u; KL = nrm(v3(-.62f, .30f, .72f)); flow = nrm(v3(.80f, -.12f, -.58f));
  flashK = FLASH3 > 0 ? expf(-u * 2.6f) : 0; hotK = 1; KC = mul(v3(3.6f, 1.45f, .48f), 1 + 1.2f * flashK); lights = 0;
  steam = .25f + .70f * ezz(0, 5.5f, u); melt = .95f * ezz(6.5f, 14.5f, u); crack = .55f * ezz(11, 18, u); thr = 2;
  tailK = ezz(.3f, 4, u) * (1 - .35f * ezz(17.5f, 22, u)); fadeE = ezz(18.5f, 23.3f, u);
  float az = .10f - .014f * u, el = .10f + .05f * ezz(0, 20, u); camD = 6.4f - .3f * ezz(0, 14, u) + 1.6f * ezz(15, 23.5f, u);
  V o = v3(camD * sinf(az) * cosf(el), camD * sinf(el), camD * cosf(az) * cosf(el)); shake = 10 * expf(-u * 1.6f) + 2.5f * expf(-u * .2f);
  cam(o, v3(0, 0, 0), 40, .02f * sinf(s * .25f)); cam(o, add3(mul(U_, .74f), mul(R_, .05f)), 40, 0); eRot = .42f - s * .0009f; return 1; }
// glowing gas of the star seen from inside, in direction d
static void plasma(V d, float *c) {
  float ce = .5f + .5f * dot(d, KL), base = .16f + .34f * ce * ce; V q = add3(mul(d, 2.0f), mul(flow, -T * .045f));
  float w = fbmo(q.x * 1.4f + 3, q.y * 1.4f, q.z * 1.4f + T * .01f, 4, .55f), n = fbmo(q.x * 2.6f + w * 2.2f, q.y * 2.6f + w * 1.8f, q.z * 2.6f - T * .02f, 7, .62f), cel = powf(sstep(.30f, .78f, n), 1.3f);
  float ln = fabsf(fbmo(q.x * 5.5f + 11, q.y * 5.5f + w * 2, q.z * 5.5f, 5, .55f) - .5f), fil = sstep(.05f, 0, ln) * .35f, v = base * (.35f + 1.25f * cel - .25f * fil) * (1 + .5f * flashK);
  v = fmaxf(v, 0); c[0] = 1.55f * v + .012f; c[1] = .62f * powf(v, 1.5f) + .003f; c[2] = .16f * powf(v, 2.4f) + .001f; }
// the star's surface seen from outside: boiling cells, dark lanes, limb darkening; hot = 1 for the white Sun
static void starsurf(V n, float vz, float hot, float fq, float *c) { V q = add3(mul(n, fq), v3(0, T * .02f, T * .015f));
  float w = fbmo(q.x * 1.2f + 3, q.y * 1.2f, q.z * 1.2f, 4, .55f), g = fbmo(q.x * 2.4f + w * 2.4f, q.y * 2.4f + w * 1.9f, q.z * 2.4f + T * .03f, 8, .62f), cel = powf(sstep(.28f, .80f, g), 1.2f);
  float ln = fabsf(fbmo(q.x * 6 + 11, q.y * 6 + w * 2, q.z * 6, 5, .55f) - .5f), sp = sstep(.70f, .80f, fbmo(q.x * .9f + 40, q.y * .9f, q.z * .9f, 4, .5f));
  float ld = .22f + .78f * powf(vz, .55f), v = (.30f + 1.15f * cel - .20f * sstep(.04f, 0, ln)) * ld * (1 - .55f * sp); v = fmaxf(v, 0) * .62f;
  float r = 1.55f * v + .01f, gg = .55f * powf(v, 1.5f) + .003f, b = .13f * powf(v, 2.4f) + .001f; c[0] = r * (1 - hot) + 4.0f * hot; c[1] = gg * (1 - hot) + 3.5f * hot; c[2] = b * (1 - hot) + 2.8f * hot; }
static int rsph(V o, V d, V C, float r, float *t, float *cl) { V oc = sub3(o, C); float b = dot(oc, d), cc = dot(oc, oc) - r * r, disc = b * b - cc; *cl = sqrtf(fmaxf(0, dot(oc, oc) - b * b)); if (b > 0 && cc > 0) { *cl = 1e9f; return 0; } if (disc < 0) return 0; float s = sqrtf(disc), t0 = -b - s; if (t0 < 0) t0 = -b + s; if (t0 < 0) return 0; *t = t0; return 1; }
static void glow(float dist, float R, float hot, float *im, V d) { float h = (dist - R) / R; if (h < 0) return; float an = atan2f(dot(d, U_), dot(d, R_)), pr = sstep(.55f, .85f, fbmo(an * 3 + 5, h * 9 - T * .3f, 1, 5, .6f)) * expf(-h / .025f);
  float g = (.55f * expf(-h / .02f) + .16f * expf(-h / .12f) + .04f * expf(-h / .6f)) * (1 - hot) + hot * (1.2f * expf(-h / .4f) + .25f * expf(-h / 3)), p = pr * .9f * (1 - hot);
  im[0] += (g + p) * 1.3f; im[1] += g * (.42f + .9f * hot) + p * .35f; im[2] += g * (.10f + .9f * hot) + p * .06f; }
static void phase1(void) { float hot = 1 - sstep(1, 25, Rs / RSUN); int camIn = len(sub3(ro, Cs)) < Rs;
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float *im = img[y][x], c[3];
    float bE = -dot(ro, d), cE = sqrtf(fmaxf(0, dot(ro, ro) - bE * bE)), cov = bE > 0 ? clampf((1 - cE) / (pix * bE) + .5f, 0, 1) : 0, tE = bE - sqrtf(fmaxf(0, 1 - cE * cE));
    if (camIn) { plasma(d, c); for (int i = 0; i < 3; i++) im[i] = im[i] * cov + c[i] * (1 - cov); continue; }
    float ts, cl; int hit = rsph(ro, d, Cs, Rs, &ts, &cl);
    if (hit) { V n = nrm(sub3(add3(ro, mul(d, ts)), Cs)); float vz = clampf(-dot(n, d), 0, 1), sz = Rs < 20 ? 0 : 1; starsurf(n, vz, hot, 3.5f + 2.5f * sz, c); if (Rs < 20) { float pxR = Rs / len(sub3(Cs, ro)) / pix; float k = clampf(pxR - (cl / len(sub3(Cs, ro))) / pix + .5f, 0, 1); for (int i = 0; i < 3; i++) c[i] *= k; }
      float over = (cov > 0 && ts < tE) ? 1 : 1 - cov; for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - over) + c[i] * over; }
    else { float tmp[3] = {0, 0, 0}; glow(cl, Rs, hot, tmp, d); for (int i = 0; i < 3; i++) im[i] += tmp[i] * (1 - cov); } }
  // halo of the small white Sun and of the growing star (also over Earth's limb, as glare)
  if (Rs < 40) { float X, Y, k; if (proj(Cs, &X, &Y, &k)) { float r = Rs * k, b = 1 - sstep(4, 40, Rs);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x - X, dy = y - Y, dd = sqrtf(dx * dx + dy * dy) / fmaxf(r, 2); if (dd < 1) continue; float g = b * (.9f * expf(-(dd - 1) / 1.5f) + .10f * expf(-(dd - 1) / 12)); img[y][x][0] += g * 1.1f; img[y][x][1] += g * .95f; img[y][x][2] += g * .75f; } } }
  float fl = sstep(596, 612, Rs) * 1.4f; if (fl > 0) { for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { img[y][x][0] += fl * 2.2f; img[y][x][1] += fl * 1.1f; img[y][x][2] += fl * .40f; } } }
static void phase2(void) { V C = v3(0, 0, 0); float R = Rau, fl = (1 - sstep(T1, T1 + .22f, T)) * 1.4f + sstep(10.1f, T3, T) * 3;
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float *im = img[y][x], c[3], ts, cl;
    if (rsph(ro, d, C, R, &ts, &cl)) { V n = nrm(add3(ro, mul(d, ts))); float vz = clampf(-dot(n, d), 0, 1), pxR = R / len(ro) / pix, k = clampf(pxR * (1 - cl / R) * 1.0f + .5f, 0, 1); starsurf(n, vz, 0, 6 + 10 * sstep(9.2f, T3, T), c); for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - k) + c[i] * k; }
    else glow(cl, R, 0, im, d);
    im[0] += fl * 1.1f; im[1] += fl * .55f; im[2] += fl * .2f; }
  // orbits of the planets outside the star, and the planets; a flash when one is swallowed
  for (int p = 0; p < 3; p++) { float a = PA[p], sw = R > a; if (R > a * 1.06f) continue; int NS = 3000;
    for (int i = 0; i < NS; i++) { float an = i * 2 * PI / NS; V q = v3(a * cosf(an), 0, a * sinf(an)), dd = sub3(q, ro); float L = len(dd), ts, cl; dd = mul(dd, 1 / L); if (rsph(ro, dd, C, R, &ts, &cl) && ts < L) continue; float X, Y, k; if (!proj(q, &X, &Y, &k)) continue; float b = (sw ? 0 : .30f) * (1 - sstep(9.2f, 9.8f, T)); splat(X, Y, 1.5f, b * .55f, b * .75f, b * 1.0f); }
    V q = v3(a * cosf(PAN[p] + T * .01f), 0, a * sinf(PAN[p] + T * .01f)); float X, Y, k; if (proj(q, &X, &Y, &k)) { float rel = (R - a) / a; if (!sw) { float b = 1 - sstep(9.2f, 9.8f, T); splat(X, Y, 6.5f, 1.6f * b, 1.8f * b, 2.1f * b); splat(X, Y, 20, .12f * b, .15f * b, .22f * b); } else { float f = 1 - sstep(0, .05f, rel); splat(X, Y, 40 * f + 4, 3 * f, 1.6f * f, .5f * f); } } }
  // our Sun at the same scale: less than a pixel, marked by a thin ring
  float sk = sstep(6.6f, 7.2f, T) * (1 - sstep(9.0f, 9.4f, T)); if (sk > 0) { float X, Y, k; if (proj(v3(3, 12, -6), &X, &Y, &k)) { splat(X, Y, .6f, .6f * sk, .55f * sk, .45f * sk); for (int i = 0; i < 360; i++) { float an = i * PI / 180; splat(X + 26 * cosf(an), Y + 26 * sinf(an), .9f, .05f * sk, .05f * sk, .05f * sk); } } } }
static void phase3(void) { float u = u4;
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float *im = img[y][x];
    float bE = -dot(ro, d), cE = sqrtf(fmaxf(0, dot(ro, ro) - bE * bE)), cov = bE > 0 ? clampf((1 - cE) / (pix * bE) + .5f, 0, 1) : 0, c[3];
    plasma(d, c); for (int i = 0; i < 3; i++) im[i] = im[i] * cov + c[i] * (1 - cov);
    float hh = fmaxf(0, cE - 1), in_ = sstep(.96f, 1.0f, cE), g = in_ * (expf(-hh / (.018f + .04f * steam)) * (.30f + .5f * melt) + .25f * expf(-hh / .09f) * tailK) * (bE > 0); im[0] += g * 1.2f; im[1] += g * (.45f + .25f * steam); im[2] += g * (.12f + .10f * steam);
    if (cov > 0) { V p = add3(ro, mul(d, bE - sqrtf(fmaxf(0, 1 - cE * cE)))); float k = dot(nrm(p), KL), am = (.020f + .05f * melt) * (1 - sstep(-.2f, .5f, k)); im[0] += am * cov * 1.5f; im[1] += am * cov * .45f; im[2] += am * cov * .10f; }
    if (fadeE > 0 && cov > 0) { float f = fadeE * .9f * cov; for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - f) + c[i] * 1.15f * f; } }
  if (tailK > 0) for (int i = 0; i < 16000; i++) { float *j = jr[i], z = j[0] * 2 - 1, an = j[1] * 2 * PI, rr = sqrtf(1 - z * z); V n = v3(cosf(an) * rr, z, sinf(an) * rr); if (dot(n, flow) > .35f) continue;
    float ph = fmodf(T * (.16f + .10f * j[2]) + j[3], 1), L = 3.6f * powf(ph, 1.25f); V tw_ = nrm(cross(flow, n)); V p = add3(add3(mul(n, 1.015f + .06f * ph), mul(flow, L * (.6f + .5f * j[4]))), mul(tw_, .25f * ph * sinf(T * .7f + j[5] * 6)));
    float r0 = len(p); if (r0 < 1.01f) p = mul(p, 1.01f / r0); if (hidden(p)) continue; float X, Y, k; if (!proj(p, &X, &Y, &k)) continue; float b = tailK * powf(1 - ph, 1.6f) * sstep(0, .06f, ph) * (.010f + .022f * j[6]) * (1 - fadeE * .7f), sz = fmaxf(.9f, k * (.016f + .05f * ph) * (.5f + j[7]));
    float hr = melt; splat(X, Y, fminf(sz, 60), b * (1.10f + .5f * hr), b * (.70f - .15f * hr), b * (.42f - .30f * hr)); }
  if (u < 1.5f) { float f = FLASH3 * expf(-u * 3.2f); for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { img[y][x][0] += f * 1.1f; img[y][x][1] += f * .6f; img[y][x][2] += f * .25f; } } }
static void extra(void) { if (PH == 1) phase1(); else if (PH == 2) phase2(); else phase3();
  for (int y = 0; y < 640; y++) { float q = 1 - .62f * sstep(640, 180, y); for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] *= q; } }
