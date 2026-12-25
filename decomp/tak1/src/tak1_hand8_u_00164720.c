#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00433b60[]; /* offset vector */
extern s32 av1_fn_002be098(void);
extern void av1_fn_0030e338(s32 a0, ps2_u128 *position, f32 radius);

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad_00[0x40]; ps2_u128 position; Vec3 axes[3]; } Body;
typedef struct { u8 pad_00[0xc8]; s32 target; } Actor;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                  x * m[0].z + y * m[1].z + z * m[2].z);
}

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ void raise(ps2_u128 *v, f32 amount) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, amount);
    PS2_VU0J_VBC(add, y, x, y, y, *v);
    PS2_VU0J_VBCK_VF0(add, x, y, *v, y);
}

/* Use the point at a fixed offset from the body, 5 units up. */
void func_00164720(Actor *self) {
    const Body *body = (const Body *)PS2_PTR(av1_fn_002be098());
    ps2_u128 position = add(body->position, rotate(body->axes, *(const ps2_u128 *)(const void *)av1_g_00433b60));
    raise(&position, 5.0f);
    av1_fn_0030e338(self->target, &position, 12.0f);
}
