#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { f32 m[9]; } Mat3;
typedef struct {
    u8 pad000[0x40]; ps2_u128 pos; Mat3 rot; u8 pad074[0x2cc]; ps2_u128 left_offset; ps2_u128 left; ps2_u128 right;
    ps2_u128 right_offset; u8 pad380[0xa8]; s32 model;
} Actor;

static __inline__ ps2_u128 rotate(ps2_u128 v, const Mat3 *r) {
    f32 x, y, z, rx, ry, rz;
    ps2_u128 out;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    rx = x * r->m[0] + y * r->m[3] + z * r->m[6];
    ry = x * r->m[1] + y * r->m[4] + z * r->m[7];
    rz = x * r->m[2] + y * r->m[5] + z * r->m[8];
    PS2_MMI_PEXTLW_NV(out, rz, rx);
    PS2_MMI_PEXTLW_NV(out, ry, out);
    return out;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(add, xyzw, d, a, b);
    return d;
}

/* Updates the model, then the world positions of the actor's two attachment points. */
void func_001BB928(Actor *self) {
    s32 vt = S32_AT(self->model, 4);
    PS2_CALLFN(void, (s32), S32_AT(vt, 0x54))(self->model + *(s16 *)PS2_PTR(vt + 0x50));
    self->left = vec_add(rotate(self->left_offset, &self->rot), self->pos);
    self->right = vec_add(rotate(self->right_offset, &self->rot), self->pos);
}
