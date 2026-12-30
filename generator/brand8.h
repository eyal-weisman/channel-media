// Channel art for "8 Minutes Left": the Sun rising over Earth's dark limb. Build scenes.c with -DW -DH and -DEDIST -DEX -DEY -DSX -DSY (screen offsets / focal length)
#define setshot gshot
#define extra gextra
#include "giant.h"
#undef setshot
#undef extra
static int setshot(const char *nm, float s, float D) { gshot(nm, 0, D); KL = nrm(v3(SX, SY, -1)); Cs = mul(KL, DS); V o = v3(-(EX) * EDIST, -(EY) * EDIST, EDIST); cam(o, add3(o, v3(0, 0, -1)), 40, 0); eRot = .80f; return 1; }
static void extra(void) { phase1(); }
