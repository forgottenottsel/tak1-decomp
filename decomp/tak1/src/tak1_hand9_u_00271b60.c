#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 r[3][4]; f32 t[3]; } Matrix4;
typedef struct { s32 m; u8 p0[0xc]; ps2_u128 vec10; ps2_u128 vec20; ps2_u128 pos; f32 rot[9]; u8 p1[0x8c]; u8 frozen; } Body;
extern void av1_fn_00271af8(void *a0);
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ void mat_copy_rot(f32 *d, const Matrix4 *s) {
    d[0] = s->r[0][0];
    d[1] = s->r[0][1];
    d[2] = s->r[0][2];
    d[3] = s->r[1][0];
    d[4] = s->r[1][1];
    d[5] = s->r[1][2];
    d[6] = s->r[2][0];
    d[7] = s->r[2][1];
    d[8] = s->r[2][2];
}
static __inline__ ps2_u128 vec_zero(void) { ps2_u128 q; PS2_MMI_ZERO_NV(q); return q; }
static __inline__ void body_set_vecs(Body *e, ps2_u128 a, ps2_u128 b) { e->vec10 = a; e->vec20 = b; }

/* Resets a body: clears its two vectors, stores the flag that makes 0x271c20 skip its matrix update and reloads rotation and position from its matrix, if any. */
void func_00271B60(Body *e, s32 frozen) {
    const Matrix4 *m;
    av1_fn_00271af8(&e->pos);
    e->frozen = frozen;
    body_set_vecs(e, vec_zero(), vec_zero());
    m = (Matrix4 *)PS2_PTR(e->m);
    if (m != 0) {
        mat_copy_rot(e->rot, m);
        e->pos = vec_pack(m->t[0], m->t[1], m->t[2]);
    }
}
