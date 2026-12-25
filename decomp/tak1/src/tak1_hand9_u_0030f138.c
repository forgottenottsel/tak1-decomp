#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0032e340(s32);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { f32 m[9]; } Mat3;
typedef struct {
    u8 pad000[0x30]; s32 vt; u8 pad034[0xc]; ps2_u128 pos; Mat3 rot; u8 pad074[0xc]; ps2_u128 min; ps2_u128 max;
    u8 pad0a0[0x1ed]; u8 fixed; u8 pad28e[0x12]; ps2_u128 center; ps2_u128 offset; u8 pad2c0[0x328]; s32 parent;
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

static __inline__ void call_get(s32 obj, s32 slot, s32 out) {
    s32 vt = S32_AT(obj, 0x30);
    PS2_CALLFN(void, (s32, s32), S32_AT(vt, slot + 4))(obj + *(s16 *)PS2_PTR(vt + slot), out);
}

/* Follows the parent actor: copies its position, rotation and bounds, then updates itself. */
void func_0030F138(Actor *self) {
    if (self->parent != 0) {
        call_get(self->parent, 0x1d8, PS2_ADDR(&self->pos));
        call_get(self->parent, 0x1e0, PS2_ADDR(&self->rot));
        if (!self->fixed) self->center = vec_add(rotate(self->offset, &self->rot), self->pos);
        self->min = ((Actor *)PS2_PTR(self->parent))->min;
        self->max = ((Actor *)PS2_PTR(self->parent))->max;
        PS2_CALLFN(void, (s32), S32_AT(self->vt, 0xac))(PS2_ADDR(self) + *(s16 *)PS2_PTR(self->vt + 0xa8));
    }
    av1_fn_0032e340(PS2_ADDR(self));
}
