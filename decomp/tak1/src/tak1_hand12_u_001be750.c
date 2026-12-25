#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);
extern s32 av1_fn_00226b80(s32, s32);
extern void av1_fn_001aff08(s32);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { f32 m[9]; } Mat3;
typedef struct {
    u8 pad000[0x30]; s32 vt; u8 pad034[0xc]; ps2_u128 pos; Mat3 rot; u8 pad074[0x30]; s32 script; u8 pad0a8[0x3d94]; s32 owner;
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

static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }

/* Script command: reads x, y and z from the stack, moves the actor by them in its own space and plays its sound. */
void func_001BE750(Actor *self, s32 args) {
    ps2_u128 move;
#if !defined(__mips__)
    move = PS2_U128_ZERO; /* retail starts from an unset vector and fills the three lanes */
#endif
    set_z(&move, av1_fn_002be0f8(self->script, args));
    set_y(&move, av1_fn_002be0f8(self->script, args));
    set_x(&move, av1_fn_002be0f8(self->script, args));
    self->pos = vec_add(self->pos, rotate(move, &self->rot));
    av1_fn_001aff08(av1_fn_00226b80(self->owner + 0x74, 10));
    PS2_CALLFN(void, (s32), S32_AT(self->vt, 0x94))(PS2_ADDR(self) + *(s16 *)PS2_PTR(self->vt + 0x90));
}
