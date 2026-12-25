#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct { u8 pad0[0x1b30]; ps2_u128 pos; Matrix3 axes; } Camera;

extern s32 av1_gp_00421f38;
extern void av1_fn_002bdfe0(void *self, s32 out, f32 value);

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, k, v, k);
    return k;
}

static __inline__ ps2_u128 matrix_front(const Matrix3 *m) { return vec_make(m->m[6], m->m[7], m->m[8]); }

/* Script op: returns the point ten units behind the camera. */
void func_0016CDE8(void *self, s32 out) {
    const Camera *camera = PS2_PTR(av1_gp_00421f38);
    ps2_u128 behind = vec_add(camera->pos, vec_scaled(matrix_front(&camera->axes), -10.0f));
    av1_fn_002bdfe0(self, out, lane_z(behind));
    av1_fn_002bdfe0(self, out, lane_y(behind));
    av1_fn_002bdfe0(self, out, lane_x(behind));
}
