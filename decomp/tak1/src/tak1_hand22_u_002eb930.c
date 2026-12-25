#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x20];
    s32 rotation;       /* 0x20: f32[9] */
    s32 origin;         /* 0x24: position, at any address */
} Frame;

enum { FACE_LOW_X, FACE_LOW_Y, FACE_LOW_Z, FACE_HIGH_X, FACE_HIGH_Y, FACE_HIGH_Z };

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 p) {
    f32 x = vec_x(p), y = vec_y(p), z = vec_z(p);
    f32 rx = x * m[0] + y * m[3] + z * m[6];
    f32 ry = x * m[1] + y * m[4] + z * m[7];
    f32 rz = x * m[2] + y * m[5] + z * m[8];
    return vec_make(rx, ry, rz);
}

/* Loads a vector that need not be aligned. */
static __inline__ ps2_u128 vec_load(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 negated_x(ps2_u128 s) { PS2_VU0J_VBC_VF0(sub, x, x, s, s); return s; }
static __inline__ ps2_u128 with_x(ps2_u128 v, ps2_u128 s) { PS2_VU0J_VBCK_VF0(add, x, x, v, s); return v; }
static __inline__ ps2_u128 negated_y(ps2_u128 s) { PS2_VU0J_VBC_VF0(sub, y, x, s, s); return s; }
static __inline__ ps2_u128 with_y(ps2_u128 v, ps2_u128 s) { PS2_VU0J_VBCK_VF0(add, x, y, v, s); return v; }
static __inline__ ps2_u128 same_y(ps2_u128 v, ps2_u128 s) { PS2_VU0J_VBCK_VF0(add, y, y, v, s); return v; }
static __inline__ ps2_u128 negated_z(ps2_u128 s) { PS2_VU0J_VBC_VF0(sub, z, x, s, s); return s; }
static __inline__ ps2_u128 with_z(ps2_u128 v, ps2_u128 s) { PS2_VU0J_VBCK_VF0(add, x, z, v, s); return v; }
static __inline__ ps2_u128 same_z(ps2_u128 v, ps2_u128 s) { PS2_VU0J_VBCK_VF0(add, z, z, v, s); return v; }

/* Moves one lane of a point onto a face of a box of the given half size, then takes the point out to the world. */
void func_002EB930(void *self, u32 face, const Frame *frame, ps2_u128 *local, const ps2_u128 *size, ps2_u128 *world) {
    (void)self;
    switch (face) {
    case FACE_LOW_X:
        *local = with_x(*local, negated_x(*size));
        break;
    case FACE_LOW_Y:
        *local = with_y(*local, negated_y(*size));
        break;
    case FACE_LOW_Z:
        *local = with_z(*local, negated_z(*size));
        break;
    case FACE_HIGH_X:
        *local = with_x(*local, *size);
        break;
    case FACE_HIGH_Y:
        *local = same_y(*local, *size);
        break;
    case FACE_HIGH_Z:
        *local = same_z(*local, *size);
        break;
    }
    *world = vec_add(rotate((const f32 *)PS2_PTR(frame->rotation), *local),
        vec_load((const ps2_u128 *)PS2_PTR(frame->origin)));
}
