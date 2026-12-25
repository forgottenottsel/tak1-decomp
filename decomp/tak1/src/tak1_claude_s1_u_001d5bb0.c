#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_004262f0[];
extern void av1_fn_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_fn_001d5ba8(void *a0);

struct Vt_1d5bb0 {
    u8 pad0[0x30];
    s16 delta;
    s16 pad1;
    s32 fn;
};

struct Obj_1d5bb0 {
    s32 owner;
    s32 vt; /* struct Vt_1d5bb0 * */
    u8 pad08[0xd0 - 8];
    f32 x;
    f32 y;
    u8 flag;
};

void func_001D5BB0(struct Obj_1d5bb0 *self, f32 *out, s32 get) {
    f32 y;

    if (get != 0) {
        out[0] = self->x;
        out[1] = self->y;
    } else {
        PS2_CALLFN(void, (void *), ((struct Vt_1d5bb0 *)PS2_PTR(self->vt))->fn)((u8 *)self + ((struct Vt_1d5bb0 *)PS2_PTR(self->vt))->delta);
        if (self->flag != 0) {
            y = out[1];
            self->y = y;
            if (y > 0.0f) {
                av1_fn_001be1d8(PS2_PTR(self->owner), av1_g_004262f0, 1, 0);
            }
        }
        self->x = out[0];
    }
    av1_fn_001d5ba8(self);
}
