#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, z, age; } Mark;
typedef struct { u8 pad0[0xf0]; Mark marks[3]; u8 pad114[0x40]; f32 now; u8 pad158[0xb8]; ps2_u128 matrix[4]; } Owner;

static __inline__ ps2_u128 transform(const ps2_u128 *m, ps2_u128 p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, p, m[0], m[1], m[2], m[3]);
    return r;
}

static __inline__ void set_xz(Mark *m, ps2_u128 p) {
    PS2_MMI_SW_W0(&m->x, p);
    PS2_MMI_PEXTUW_Z_W2_NV(m->z, p);
}

/* Replaces the oldest of three marks with a new point, turned into world space, and stamps it. */
void func_0027EDF0(Owner *self, ps2_u128 point) {
    s32 oldest = 0;
    s32 i;

    for (i = 1; i < 3; i++) {
        if (self->marks[i].age < self->marks[oldest].age) oldest = i;
    }
    set_xz(&self->marks[oldest], transform(self->matrix, point));
    self->marks[oldest].age = self->now;
}
