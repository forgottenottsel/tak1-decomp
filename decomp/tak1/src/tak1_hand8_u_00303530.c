#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern void av1_fn_0032b7e0(s32 a0, void *in, void *out);

typedef struct Context_303530 {
    s32 pad00[50];
    s32 actor;     /* 0xc8 */
} Context_303530;

/* Returns a vector to the script, lane by lane. */
static __inline__ void put_vec(s32 a0, s32 a1, const ps2_u128 *v) {
    f32 x;
    f32 y;
    f32 z;
    PS2_MMI_W0_F(x, *v);
    av1_fn_002bdfe0(a0, a1, x);
    PS2_MMI_PROT3W_W1_NV(y, *v);
    av1_fn_002bdfe0(a0, a1, y);
    PS2_MMI_PEXTUW_Z_W2_NV(z, *v);
    av1_fn_002bdfe0(a0, a1, z);
}

/* Script op: converts a point (read as z, y, x) with the actor's transform and returns the result. */
void func_00303530(s32 a0, s32 a1) {
    ps2_u128 in;
    ps2_u128 out;
    f32 f;
#if !defined(__mips__)
    in = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(z, in, f);
    f = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, in, f);
    f = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(x, in, f);
    av1_fn_0032b7e0(((Context_303530 *)PS2_PTR(a0))->actor, &in, &out);
    put_vec(a0, a1, &out);
}
