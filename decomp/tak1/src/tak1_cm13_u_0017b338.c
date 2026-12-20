#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern s32 av1_g_0042ad84;
extern u8 av1_g_0042c820[8];
extern s32 av1_m_0042c820;
extern s32 av1_gp_004240c8;

static __inline__ s32 next_17b338(s32 list, s32 node) {
if (node != 0) return *(s32 *)PS2_PTR(node + 20);
return *(s32 *)PS2_PTR(list + 20);
}

void func_0017B338(s32 a0, s32 a1) {
s32 k = av1_fn_002be098(a0, a1);
s32 h = av1_g_0042ad84;
s32 *wp = &(&av1_gp_004240c8)[k];
s32 n = 0;
s32 node = next_17b338(h, 0);
s32 want = *wp;
for (; node != 0; node = next_17b338(av1_g_0042ad84, node)) {
s32 *tp = (s32 *)av1_g_0042c820;
s32 o = *(s32 *)PS2_PTR(node);
if (o != 0 && (*(s32 *)PS2_PTR(o) & tp[1]) == av1_m_0042c820 && *(s32 *)PS2_PTR(o + 616) == want) n++;
}
av1_fn_002bdf98(a0, a1, n);
}
