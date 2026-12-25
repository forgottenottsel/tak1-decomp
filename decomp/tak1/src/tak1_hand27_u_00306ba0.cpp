#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_002be098(s32 script, s32 args);             /* next argument, a number or an object */
extern f32 av1_fn_002be0f8(s32 script, s32 args);             /* next argument, a float */
extern void av1_fn_002bdfe0(s32 script, s32 args, f32 value); /* hands a float back */
}

struct Vector3 { f32 x, y, z; };
struct Matrix33 { Vector3 row[3]; };

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 pack(f32 x, f32 y, f32 z) {
    ps2_u128 r;
    PS2_MMI_PEXTLW_NV(r, z, x);
    PS2_MMI_PEXTLW_NV(r, y, r);
    return r;
}
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

/* v in the frame whose axes are the rows of m. */
static __inline__ ps2_u128 turn(const Matrix33 &m, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return pack(x * m.row[0].x + y * m.row[1].x + z * m.row[2].x,
                x * m.row[0].y + y * m.row[1].y + z * m.row[2].y,
                x * m.row[0].z + y * m.row[1].z + z * m.row[2].z);
}

/* A vector built lane by lane. */
struct Vector {
    ps2_u128 q;

    Vector with_x(f32 value) const { ps2_u128 v = q; PS2_VU0J_SETI_K(x, v, value); Vector r; r.q = v; return r; }
    Vector with_y(f32 value) const { ps2_u128 v = q; PS2_VU0J_SETI_K(y, v, value); Vector r; r.q = v; return r; }
    Vector with_z(f32 value) const { ps2_u128 v = q; PS2_VU0J_SETI_K(z, v, value); Vector r; r.q = v; return r; }
};

struct Object {
    u8 unused_00[0x40];
    ps2_u128 position;  /* 0x40 */
    Matrix33 axes;      /* 0x50 */

    ps2_u128 to_world(ps2_u128 point) const { return add(turn(axes, point), position); }
};

/* Script command: a point of an object's own space in the world, handed back as z, y, x. */
extern "C" void func_00306BA0(s32 script, s32 args) {
    const Object *object = (const Object *)PS2_PTR(av1_fn_002be098(script, args));
    Vector point;
#if !defined(__mips__)
    point.q = PS2_U128_ZERO;
#endif
    Vector px = point.with_x(av1_fn_002be0f8(script, args));
    Vector py = px.with_y(av1_fn_002be0f8(script, args));
    ps2_u128 world = object->to_world(py.with_z(av1_fn_002be0f8(script, args)).q);
    av1_fn_002bdfe0(script, args, lane_z(world));
    av1_fn_002bdfe0(script, args, lane_y(world));
    av1_fn_002bdfe0(script, args, lane_x(world));
}
