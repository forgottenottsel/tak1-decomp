#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 ctx);
extern s32 av1_fn_002be150(s32 script, s32 ctx, u8 *is_temp);
extern void av1_fn_0021d348(s32 mem);
extern s32 av1_fn_002a2f48(s32 name, void *pos, void *angles, s32 a3, s32 t0, s32 t1, f32 f12, f32 f13, f32 f14, f32 f15, s32 t2, s32 t3, s32 last);

static __inline__ void set_x(ps2_u128 *v, f32 f) {
    PS2_VU0J_SETI_K(x, *v, f);
}

static __inline__ void set_y(ps2_u128 *v, f32 f) {
    PS2_VU0J_SETI_K(y, *v, f);
}

static __inline__ void set_z(ps2_u128 *v, f32 f) {
    PS2_VU0J_SETI_K(z, *v, f);
}

/* Script function: plays the named effect at a position, turned by the given angles. */
void func_00300668(s32 script, s32 ctx) {
    u8 is_temp;
    ps2_u128 angles;
    ps2_u128 position;
    s32 name;

#if !defined(__mips__)
    angles = PS2_U128_ZERO; /* retail leaves both unset */
    position = PS2_U128_ZERO;
#endif
    set_z(&angles, av1_fn_002be0f8(script, ctx));
    set_y(&angles, av1_fn_002be0f8(script, ctx));
    set_x(&angles, av1_fn_002be0f8(script, ctx));
    set_z(&position, av1_fn_002be0f8(script, ctx));
    set_y(&position, av1_fn_002be0f8(script, ctx));
    set_x(&position, av1_fn_002be0f8(script, ctx));
    name = av1_fn_002be150(script, ctx, &is_temp);
    av1_fn_002a2f48(name, &position, &angles, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    if (is_temp && name != 0) {
        av1_fn_0021d348(name);
    }
}
