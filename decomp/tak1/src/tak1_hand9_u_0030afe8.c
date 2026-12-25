#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b864; /* degrees in a radian */
extern void av1_fn_002bdfe0(s32 script, s32 ctx, f32 value);
extern f32 av1_fn_002be0f8(s32 script, s32 ctx);
extern void av1_fn_002d24e0(void *from, void *to, f32 degrees, f32 distance);

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void set_x(ps2_u128 *v, f32 f) {
    PS2_VU0J_SETI_K(x, *v, f);
}

static __inline__ void set_z(ps2_u128 *v, f32 f) {
    PS2_VU0J_SETI_K(z, *v, f);
}

/* Script function: moves a point on the ground by a distance at an angle, and pushes the new x and z. */
void func_0030AFE8(s32 script, s32 ctx) {
    ps2_u128 from;
    ps2_u128 to;
    f32 distance;
    f32 degrees;

#if !defined(__mips__)
    from = PS2_U128_ZERO; /* retail leaves it unset */
#endif
    set_x(&from, av1_fn_002be0f8(script, ctx));
    set_z(&from, av1_fn_002be0f8(script, ctx));
    distance = av1_fn_002be0f8(script, ctx);
    degrees = av1_fn_002be0f8(script, ctx) * av1_g_0042b864;
    av1_fn_002d24e0(&from, &to, degrees, distance);
    av1_fn_002bdfe0(script, ctx, vec_x(to));
    av1_fn_002bdfe0(script, ctx, vec_z(to));
}
