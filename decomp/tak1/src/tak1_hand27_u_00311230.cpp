#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern ps2_u128 av1_fn_002dd218(void *self, u8 bone); /* where a bone is */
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

struct Method {
    s16 this_offset;
    u8 unused_02[2];
    s32 function;
};

struct Character {
    u8 unused_000[0x30];
    s32 methods;        /* 0x30 */
    u8 unused_034[0x5ac];
    s32 skeleton;       /* 0x5e0: -> -> u8 bone numbers */
    u8 unused_5e4[0x5c];
    ps2_u128 offset;    /* 0x640 */

    void axes(Matrix33 *to) {
        const Method *method = (const Method *)PS2_PTR(methods + 0x1e0);
        PS2_CALLFN(void, (void *, Matrix33 *), method->function)((u8 *)this + method->this_offset, to);
    }
    u8 bone() const {
        const s32 *set = (const s32 *)PS2_PTR(skeleton);
        return ((const u8 *)PS2_PTR(set[0]))[0xde];
    }
};

/* Where the character's offset point is in the world. */
extern "C" void func_00311230(Character *self, ps2_u128 *out) {
    ps2_u128 where = av1_fn_002dd218(self, self->bone());
    Matrix33 m;

    self->axes(&m);
    *out = add(where, turn(m, self->offset));
}
