#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern ps2_u128 av1_gp_0042c500; /* the offset */
extern s32 av1_gp_0042c510;      /* its one-time construction is done */

typedef struct {
    u8 pad_00[0x84];
    f32 radius;     /* 0x84 */
    f32 height;     /* 0x88 */
    u8 pad_8c[0x48];
    f32 angle;      /* 0xd4 */
} Orbit;

/* VU0 microprograms: argument in vf1.x, result in vf2.x. */
static __inline__ f32 vu0_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ ps2_u128 scale(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* Offset of an orbiting object from its centre, at a tenth of its size. */
s32 func_001A4CF0(const Orbit *self) {
    if (av1_gp_0042c510 == 0) {
        av1_gp_0042c510 = 1;
    }
    av1_gp_0042c500 = scale(vector(self->radius * vu0_cos(self->angle), self->height, self->radius * -vu0_sin(self->angle)), 0.1f);
    return PS2_ADDR(&av1_gp_0042c500);
}
