#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void *self, s32 idx);
extern void av1_fn_002bdfe0(void *self, s32 idx, f32 value);
extern void av1_fn_002bdf98(void *self, s32 idx, s32 value);

typedef struct {
    f32 m[16];
} Matrix_160b88;

typedef struct {
    u8 pad_00[0x10];
    Matrix_160b88 world;
} Object_160b88;

typedef struct {
    ps2_u128 center;
    f32 inner;
    f32 outer;
} Zone_160b88;

enum { ZONE_OUTSIDE, ZONE_OUTER, ZONE_INNER };

static __inline__ ps2_u128 matrix_position(const Matrix_160b88 *mat) {
    f32 x = mat->m[12], y = mat->m[13], z = mat->m[14];
    ps2_u128 q;

    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ s32 vec_distance(const ps2_u128 *pa, ps2_u128 b) {
    ps2_u128 a = *pa, d, sum;
    f32 r;
    s32 bits;

    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ONE(sum);
    PS2_VU0J_ADDAY_MADDZK(sum, d);
    PS2_VU0J_QMFC2(bits, sum);
    PS2_FPU_MTC1(r, bits);
    PS2_FPU_SQRT_S(r, r);
    bits = ((union { f32 f; s32 i; }){r}).i;
    return bits;
}

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Script call: pops a zone and pushes its centre and which of its two radii the object is within. */
void func_00160B88(Object_160b88 *self, s32 idx) {
    Zone_160b88 *zone = (Zone_160b88 *)av1_fn_002be098(self, idx);
    s32 where = ZONE_OUTSIDE;
    f32 distance;
    s32 length = vec_distance(&zone->center, matrix_position(&self->world));

    PS2_FPU_MTC1(distance, length);
    if (distance < zone->outer) {
        where = ZONE_OUTER;
    }
    if (distance < zone->inner) {
        where = ZONE_INNER;
    }
    av1_fn_002bdfe0(self, idx, vec_x(zone->center));
    av1_fn_002bdfe0(self, idx, vec_y(zone->center));
    av1_fn_002bdfe0(self, idx, vec_z(zone->center));
    av1_fn_002bdf98(self, idx, where);
}
