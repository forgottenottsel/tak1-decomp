#include "ps2_types.h"
extern u8 av1_g_004262f0[];
extern void av1_fn_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_fn_001d5ba8(void *a0);

struct Vt_1d5bb0 {
    u8 pad0[0x30];
    s16 delta;
    s16 pad1;
    void (*fn)(void *);
};

struct Obj_1d5bb0 {
    void *owner;
    struct Vt_1d5bb0 *vt;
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
        self->vt->fn((u8 *)self + self->vt->delta);
        if (self->flag != 0) {
            y = out[1];
            self->y = y;
            if (y > 0.0f) {
                av1_fn_001be1d8(self->owner, av1_g_004262f0, 1, 0);
            }
        }
        self->x = out[0];
    }
    av1_fn_001d5ba8(self);
}
