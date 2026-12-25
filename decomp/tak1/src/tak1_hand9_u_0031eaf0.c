#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380e38(s32, s32, s32);
extern void av1_fn_003215f0(s32);

#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

typedef struct { s32 owner; s32 pad04; s32 unk08; s32 unk0c; u8 pad10[0x28]; s32 slots[2]; u8 pad40[0x30]; ps2_u128 offset; } Follow;

/* Sets up a follow helper for its owner: clears its slots and places it above the owner's bounds. */
Follow *func_0031EAF0(Follow *self, s32 owner) {
    ps2_u128 v, height, half, pos;
    f32 a, b, len;
    self->owner = owner;
    self->unk08 = 0;
    self->unk0c = 0;
    av1_fn_00380e38(PS2_ADDR(self->slots), 0, 8);
    av1_fn_003215f0(PS2_ADDR(self));
    a = F32_AT(self->owner, 0x1a0);
    b = F32_AT(self->owner, 0x1a8);
    PS2_FPU_SQRT_S(len, a * a + b * b);
    pos = PS2_LQ(PS2_PTR(owner + 0x2b0));
    PS2_VU0J_QMTC2(height, len);
    PS2_VU0J_VBC(add, z, x, height, height, pos);
    PS2_VU0J_QMTC2(half, 0.5f);
    PS2_VU0J_VBC(add, x, x, height, height, half);
    {
        f32 y;
        PS2_VU0J_QMFC2(y, height);
        PS2_MMI_PEXTLW_NV(v, y, 0);
        PS2_MMI_PEXTLW_NV(v, 0, v);
    }
    self->offset = v;
    return self;
}
