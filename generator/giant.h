// "What if Stephenson 2-18 replaced the Sun?" (short21): shot + extra pass for long/five_ways/scenes.c
// build: -DW=1080 -DH=1920 -DFPS_=30 -DSHOTS='"../../generator/giant.h"' -DEXTRA
// Earth radius = 1 at the origin. The star's surface sweeps over the sky and over Earth at TW; after that the
// background is the star's glowing gas, the light is red and huge, the oceans boil, the crust melts, a vapour
// tail streams away, and Earth fades into the glow at the end.
#define TW .40f
static float ezz(float a, float b, float s) { return sstep(a, b, s); }
static float camD, flashK, tailK, hotK, fadeE; static V flow;
static float front(float s) { return 1.95f + 1.2f * s; } // angle of the star's edge from the star's centre, radians
static int setshot(const char *nm, float s, float D) { (void)nm; (void)D;
  KL = nrm(v3(-.62f, .30f, .72f)); flow = nrm(v3(.80f, -.12f, -.58f)); float a = s - TW;
  flashK = a < 0 ? 0 : expf(-a * 2.4f); hotK = ezz(-.05f, .5f, a);
  V kw = v3(1.9f, 1.9f, 1.9f), kr = v3(3.6f, 1.45f, .48f); KC = lerp3(kw, kr, hotK); KC = mul(KC, 1 + 1.6f * flashK);
  lights = 1 - ezz(0, 1.4f, a); steam = .95f * ezz(.15f, 8.5f, a); melt = .95f * ezz(12.5f, 23, s); crack = .55f * ezz(19, 27, s); thr = 2;
  tailK = ezz(1.5f, 7, a) * (1 - .35f * ezz(26, 31, s)); fadeE = ezz(26.5f, 31.6f, s); starG = .9f;
  float az = .10f - .014f * s, el = .10f + .05f * ezz(0, 30, s); camD = 6.9f - .5f * ezz(0, 22, s) + 1.6f * ezz(23, 32, s);
  V o = v3(camD * sinf(az) * cosf(el), camD * sinf(el), camD * cosf(az) * cosf(el));
  shake = a < 0 ? 0 : 20 * expf(-a * 1.6f) + 2.5f * expf(-a * .2f);
  cam(o, v3(0, 0, 0), 40, .02f * sinf(s * .25f)); cam(o, add3(mul(U_, .74f), mul(R_, .05f)), 40, 0); eRot = .42f - s * .0009f; return 1; }
// glowing gas of the star, seen in direction d (brighter toward the star's centre, slowly flowing past)
static void plasma(V d, float *c) {
  float ce = .5f + .5f * dot(d, KL), base = .16f + .34f * ce * ce; V q = add3(mul(d, 2.0f), mul(flow, -T * .045f));
  float w = fbmo(q.x * 1.4f + 3, q.y * 1.4f, q.z * 1.4f + T * .01f, 4, .55f), n = fbmo(q.x * 2.6f + w * 2.2f, q.y * 2.6f + w * 1.8f, q.z * 2.6f - T * .02f, 7, .62f), cel = powf(sstep(.30f, .78f, n), 1.3f);
  float ln = fabsf(fbmo(q.x * 5.5f + 11, q.y * 5.5f + w * 2, q.z * 5.5f, 5, .55f) - .5f), fil = sstep(.05f, 0, ln) * .35f, v = base * (.35f + 1.25f * cel - .25f * fil) * (1 + .5f * flashK);
  v = fmaxf(v, 0); c[0] = 1.55f * v + .012f; c[1] = .62f * powf(v, 1.5f) + .003f; c[2] = .16f * powf(v, 2.4f) + .001f; }
static void extra(void) { float a = T - TW, fr = front(T);
  #pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V d = nrm(add3(F, add3(mul(R_, (x + .5f - W * .5f) * pix), mul(U_, (H * .5f - y - .5f) * pix)))); float *im = img[y][x];
    float bE = -dot(ro, d), cE = sqrtf(fmaxf(0, dot(ro, ro) - bE * bE)), cov = bE > 0 ? clampf((1 - cE) / (pix * bE) + .5f, 0, 1) : 0, th = acosf(clampf(dot(d, KL), -1, 1));
    float m = sstep(fr + .025f, fr - .025f, th), rim = expf(-powf((th - fr) / .022f, 2)) * (1 - ezz(1.6f, 2.1f, T)), pre = th > fr ? expf(-(th - fr) / .12f) * .22f * (1 - ezz(1.6f, 2.1f, T)) : 0;
    float bg = 1 - cov, c[3]; if (m > 0 || rim > 0 || pre > 0) { plasma(d, c); for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - m * bg) + c[i] * m * bg; im[0] += (rim * 2.6f + pre * .9f) * bg; im[1] += (rim * 1.5f + pre * .25f) * bg; im[2] += (rim * .55f + pre * .05f) * bg; }
    if (a > 0) { // heated air glowing at the limb; red ambient light from the gas on the night side
      float hh = fmaxf(0, cE - 1), in_ = sstep(.96f, 1.0f, cE), g = hotK * in_ * (expf(-hh / (.018f + .04f * steam)) * (.30f + .5f * melt) + .25f * expf(-hh / .09f) * tailK) * (bE > 0); im[0] += g * 1.2f; im[1] += g * (.45f + .25f * steam); im[2] += g * (.12f + .10f * steam);
      if (cov > 0) { V p = add3(ro, mul(d, bE - sqrtf(fmaxf(0, 1 - cE * cE)))); float k = dot(nrm(p), KL), am = hotK * (.020f + .05f * melt) * (1 - sstep(-.2f, .5f, k)); im[0] += am * cov * 1.5f; im[1] += am * cov * .45f; im[2] += am * cov * .10f; } }
    if (fadeE > 0 && cov > 0) { plasma(d, c); float f = fadeE * .9f * cov; for (int i = 0; i < 3; i++) im[i] = im[i] * (1 - f) + c[i] * 1.15f * f; } }
  // vapour tail: steam first, then glowing rock vapour, blown downstream by the star's gas
  if (tailK > 0) for (int i = 0; i < 16000; i++) { float *j = jr[i], z = j[0] * 2 - 1, an = j[1] * 2 * PI, rr = sqrtf(1 - z * z); V n = v3(cosf(an) * rr, z, sinf(an) * rr); if (dot(n, flow) > .35f) continue;
    float ph = fmodf(T * (.16f + .10f * j[2]) + j[3], 1), L = 3.6f * powf(ph, 1.25f); V tw_ = nrm(cross(flow, n)); V p = add3(add3(mul(n, 1.015f + .06f * ph), mul(flow, L * (.6f + .5f * j[4]))), mul(tw_, .25f * ph * sinf(T * .7f + j[5] * 6)));
    float r0 = len(p); if (r0 < 1.01f) p = mul(p, 1.01f / r0); if (hidden(p)) continue; float X, Y, k; if (!proj(p, &X, &Y, &k)) continue; float b = tailK * powf(1 - ph, 1.6f) * sstep(0, .06f, ph) * (.010f + .022f * j[6]) * (1 - fadeE * .7f), sz = fmaxf(.9f, k * (.016f + .05f * ph) * (.5f + j[7]));
    float hr = melt; splat(X, Y, fminf(sz, 60), b * (1.10f + .5f * hr), b * (.70f - .15f * hr), b * (.42f - .30f * hr)); }
  // flash when the star's edge passes Earth
  if (a > -.25f) { float X, Y, k; proj(v3(0, 0, 0), &X, &Y, &k); float f = a < 0 ? .4f * powf(1 + a / .25f, 3) : 1.4f * expf(-a * 3.2f), w = k * 1.4f;
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float dx = x - X, dy = y - Y, g = f * (.35f + .65f * expf(-(dx * dx + dy * dy) / (w * w))); img[y][x][0] += g * 1.1f; img[y][x][1] += g * .62f; img[y][x][2] += g * .30f; } }
  for (int y = 0; y < 640; y++) { float q = 1 - .62f * sstep(640, 180, y); for (int x = 0; x < W; x++) for (int c = 0; c < 3; c++) img[y][x][c] *= q; } }
