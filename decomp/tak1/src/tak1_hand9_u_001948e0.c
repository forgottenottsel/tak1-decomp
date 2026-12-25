#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x10];
    s32 flags;            /* 0x010 */
    s32 updateMask;       /* 0x014 */
    u8 pad018[0xc];
    s32 parent;           /* 0x024 */
    u8 pad028[8];
    s32 vtable;           /* 0x030 */
    u8 pad034[0x4c];
    ps2_u128 velocity;    /* 0x080 */
    ps2_u128 spin;        /* 0x090 */
    u8 pad0a0[0x150];
    s32 bodyVtable;       /* 0x1f0 */
    u8 pad1f4[0x230];
    f32 lifetime;         /* 0x424 */
    f32 fadeTime;         /* 0x428 */
    u8 pad42c[8];
    s32 age;              /* 0x434 */
    u8 pad438[8];
    ps2_u128 scale;       /* 0x440 */
} Debris_1948e0;

extern s32 av1_g_0042c6b0[2];
extern s32 av1_g_0042c6d8[2];
extern u8 av1_g_003ffbd0[];
extern u8 av1_g_003ffc90[];
extern s32 av1_g_0042c870[2];
extern void av1_fn_00194ac0(s32 self, s32 model);
extern void av1_fn_002dca58(s32 self, ps2_u128 position, s32 heading);
extern s32 av1_fn_002f8b20(s32 self, s32 classId);

static __inline__ ps2_u128 splat3_1948e0(f32 k) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, k, k);
    PS2_MMI_PEXTLW_NV(q, k, q);
    return q;
}

/* Debris constructor: places the piece, gives it a velocity, spin and two timers, then loads its model. */
s32 func_001948E0(s32 object, s32 model, const ps2_u128 *position, s32 heading, const ps2_u128 *velocity, const ps2_u128 *spin,
                  f32 lifetime, f32 fadeTime) {
    Debris_1948e0 *self = (Debris_1948e0 *)PS2_PTR(object);

    av1_fn_002f8b20(object, PS2_ADDR(av1_g_0042c870));
    self->bodyVtable = PS2_ADDR(av1_g_003ffbd0);
    self->vtable = PS2_ADDR(av1_g_003ffc90);
    self->parent = 0;
    self->flags |= av1_g_0042c6b0[0];
    self->updateMask = av1_g_0042c6d8[0];
    av1_fn_002dca58(object, *position, heading);
    self->velocity = *velocity;
    self->spin = *spin;
    self->lifetime = lifetime;
    self->fadeTime = fadeTime;
    self->age = 0;
    self->scale = splat3_1948e0(1.0f);
    av1_fn_00194ac0(object, model);
    return object;
}
