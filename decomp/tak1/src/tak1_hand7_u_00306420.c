#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *a0, s32 a1);

static __inline__ void setx(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(x, q, f); PS2_SQ(v, q); }
static __inline__ void sety(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(y, q, f); PS2_SQ(v, q); }
static __inline__ void setz(ps2_u128 *v, f32 f) { ps2_u128 q = PS2_LQ(v); PS2_VU0J_SETI_K(z, q, f); PS2_SQ(v, q); }

typedef struct { s16 off; s16 idx; s32 fn; } VE;
void func_00306420(u8 *a0, s32 a1) {
    ps2_u128 v;
    f32 f;
    s32 o;
#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    setz(&v, av1_fn_002be0f8(a0, a1));
    sety(&v, av1_fn_002be0f8(a0, a1));
    setx(&v, av1_fn_002be0f8(a0, a1));
    o = *(s32 *)(a0 + 0xc8);
    { VE *e = (VE *)PS2_PTR(*(s32 *)PS2_PTR(o + 0x30) + 0x1d0); PS2_CALLFN(void, (s32, void *, f32), e->fn)(o + e->off, &v, f); }
}
