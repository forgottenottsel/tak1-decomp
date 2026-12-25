#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *a0, s32 a1);
extern s32 av1_fn_002be150(void *a0, s32 a1, void *a2);
extern s32 av1_fn_002a8610(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 a8);
extern void av1_fn_002bdf98(void *a0, s32 a1, s32 a2);
extern void av1_fn_0021d348(s32 a0);

static __inline__ void setx(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(x, q, f); PS2_SQ(v, q); }
static __inline__ void sety(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(y, q, f); PS2_SQ(v, q); }
static __inline__ void setz(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(z, q, f); PS2_SQ(v, q); }

void func_00300E58(u8 *a0, s32 a1) {
    u8 own;
    ps2_u128 lo;
    ps2_u128 hi;
    s32 p;
    s32 r;
#if !defined(__mips__)
    lo = PS2_U128_ZERO;
    hi = PS2_U128_ZERO;
#endif
    setz(&lo, av1_fn_002be0f8(a0, a1));
    sety(&lo, av1_fn_002be0f8(a0, a1));
    setx(&lo, av1_fn_002be0f8(a0, a1));
    setz(&hi, av1_fn_002be0f8(a0, a1));
    sety(&hi, av1_fn_002be0f8(a0, a1));
    setx(&hi, av1_fn_002be0f8(a0, a1));
    p = av1_fn_002be150(a0, a1, &own);
    r = av1_fn_002a8610(p, &hi, &lo, 0, 0, 0, 1, 0, -1);
    av1_fn_002bdf98(a0, a1, r);
    if (own != 0 && p != 0) av1_fn_0021d348(p);
}
