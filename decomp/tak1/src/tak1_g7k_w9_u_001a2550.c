#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_0028e668(u8 *a0, s32 a1);
extern u8 *av1_fn_002fed30(s32 a0);
extern void av1_fn_002eff90(u8 *a0);

struct SlotB {
    u8 pad[0x24];
};

struct SlotA {
    s32 obj; /* u8 * */
    s32 b; /* struct SlotB * */
    f32 f8;
    f32 fc;
    f32 f10;
    s32 f14;
    f32 f18;
    u8 f1c;
    u8 pad[3];
};

struct Obj1a2550 {
    u8 pad0[0x5f0];
    struct SlotB b[3];
    u8 pad65c[0x1c];
    struct SlotA a[4];
};

void func_001A2550(struct Obj1a2550 *self, s32 a1, s32 a2, s32 a3) {
    struct SlotA *s0 = &self->a[a1];
    u8 *obj = av1_fn_002fed30(a3);
    s0->obj = PS2_ADDR(obj);
    if (obj != 0) {
        f32 f;
        f32 f2;
        ps2_u128 v1, v2;
        s0->b = PS2_ADDR(&self->b[a2]);
        f = *(f32 *)(av1_fn_0028e668(*(u8 **)(obj + 0xa4), 0) + 0x24);
        s0->f18 = f;
        v1 = PS2_LQ(((u8 *)PS2_PTR(s0->obj)) + 0x40);
        PS2_VU0J_QMTC2(v2, f);
        PS2_VU0J_VBC(add, y, x, v2, v2, v1);
        PS2_VU0J_QMFC2(f2, v2);
        s0->f8 = f2;
        s0->fc = f2;
        s0->f10 = *(f32 *)((u8 *)PS2_PTR(s0->b) + 0x10);
        s0->f1c = 1;
        av1_fn_002eff90((u8 *)PS2_PTR(s0->obj));
        s0->f14 = 0;
    }
}
