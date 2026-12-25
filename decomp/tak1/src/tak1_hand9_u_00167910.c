#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002eeab8(s32 actor);
extern s32 av1_fn_002dcd88(s32 skeleton, const char *name, u8 *index);
extern ps2_u128 av1_fn_002dd198(s32 skeleton, u8 index);
extern ps2_u128 av1_fn_002dd218(s32 skeleton, u8 index);
extern s32 av1_fn_002bdfe0(s32 script, s32 context, f32 value);
/* "bigleaf3" */
extern const char av1_g_00423cb8[];

typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 amount) {
    ps2_u128 factor;
    ps2_u128 r;
    PS2_VU0J_QMTC2(factor, amount);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, factor);
    return r;
}

/* Script function: returns the middle of the big leaf bone (x, y, z). */
void func_00167910(Script *self, s32 context) {
    u8 bone[4];
    ps2_u128 start;
    ps2_u128 end;
    ps2_u128 middle;
    s32 skeleton = av1_fn_002eeab8(self->actor);

    av1_fn_002dcd88(skeleton, av1_g_00423cb8, bone);
    start = av1_fn_002dd218(skeleton, bone[0]);
    end = av1_fn_002dd198(skeleton, bone[0]);
    middle = vec_scale(vec_add(start, end), 0.5f);
    av1_fn_002bdfe0(PS2_ADDR(self), context, vec_x(middle));
    av1_fn_002bdfe0(PS2_ADDR(self), context, vec_y(middle));
    av1_fn_002bdfe0(PS2_ADDR(self), context, vec_z(middle));
}
