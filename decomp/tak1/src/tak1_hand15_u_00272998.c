#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860; /* degrees to radians */

typedef struct { f32 m[4][4]; } Matrix;

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
static __inline__ f32 cotangent(f32 angle) { return cosine(angle) / sine(angle); }

/* Identity: each row is the one below it rotated by a lane, from vf0 = (0,0,0,1). */
static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(x, 0, m);
}

/* A perspective projection; field_of_view is in degrees. */
void func_00272998(Matrix *m, f32 field_of_view, f32 aspect, f32 near_z, f32 far_z) {
    f32 scale = cotangent(field_of_view * av1_g_0042b860 * 0.5f);
    set_identity(m);
    m->m[0][0] = scale / aspect;
    m->m[1][1] = scale;
    m->m[2][2] = (near_z + far_z) / (near_z - far_z);
    m->m[2][3] = -1.0f;
    m->m[3][2] = 2.0f * near_z * far_z / (near_z - far_z);
    m->m[3][3] = 0.0f;
}
