#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

extern "C" {
extern f32 av1_fn_002be0f8(s32 script, s32 stack); /* pops a number */
extern s32 av1_fn_002be098(s32 script, s32 stack); /* pops an address */
extern void av1_fn_001baba8(s32 actor, ps2_u128 position, f32 seconds);
}

static __inline__ ps2_u128 vector_of(const Vec3 *p) {
    ps2_u128 v;
#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    PS2_VU0J_SETI_K(x, v, p->x);
    PS2_VU0J_SETI_K(y, v, p->y);
    PS2_VU0J_SETI_K(z, v, p->z);
    return v;
}

/* Script function: sends an actor to a point in a number of seconds. */
extern "C" void func_0016DE10(s32 script, s32 stack) {
    f32 seconds = av1_fn_002be0f8(script, stack);
    const Vec3 *point = (const Vec3 *)PS2_PTR(av1_fn_002be098(script, stack));
    s32 actor = av1_fn_002be098(script, stack);
    av1_fn_001baba8(actor, vector_of(point), seconds);
}
