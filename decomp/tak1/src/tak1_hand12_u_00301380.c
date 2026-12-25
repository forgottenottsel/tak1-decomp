#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 position; f32 axes[3][3]; } Actor;
typedef struct { u8 pad0[0xc8]; s32 self; } Script;

extern f32 av1_fn_002be0f8(void *script, s32 args); /* the next number argument */
extern s32 av1_fn_002be150(void *script, s32 args, u8 *must_free); /* the next name argument */
extern s32 av1_fn_002b49a0(s32 name, void *point, s32 a2);
extern void av1_fn_002bdf98(void *script, s32 args, s32 result);
extern void av1_fn_0021d348(s32 p);

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotated(const f32 m[3][3], ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * m[0][0] + y * m[1][0] + z * m[2][0], x * m[0][1] + y * m[1][1] + z * m[2][1],
                  x * m[0][2] + y * m[1][2] + z * m[2][2]);
}

/* Script function: looks up the named thing at a point given (as z, y, x) in the caller's own axes. */
void func_00301380(Script *script, s32 args) {
    ps2_u128 point;
    u8 must_free;
    const Actor *self;
    s32 name;

#if !defined(__mips__)
    point = PS2_U128_ZERO; /* the w lane is never set or used */
#endif
    set_z(&point, av1_fn_002be0f8(script, args));
    set_y(&point, av1_fn_002be0f8(script, args));
    set_x(&point, av1_fn_002be0f8(script, args));
    name = av1_fn_002be150(script, args, &must_free);
    self = (const Actor *)PS2_PTR(script->self);
    point = rotated(self->axes, point);
    point = add(point, self->position);
    av1_fn_002bdf98(script, args, av1_fn_002b49a0(name, &point, 1));
    if (must_free && name != 0) av1_fn_0021d348(name);
}
