#include "ps2_types.h"
extern void av1_fn_002003a0(void *a0, f32 f12);
extern void av1_fn_001dc090(void *a0);
extern void av1_fn_001dc030(void *a0);
extern u8 av1_g_00426520[];
extern void av1_fn_001be1d8(void *a0, void *a1, s32 a2, s32 a3);

struct Obj_1dbf90 {
    void *owner;
    u8 pad04[0x9c - 4];
    u8 *body;
    u8 pad_a0[0x150 - 0xa0];
    s32 mode;
    u8 swimming;
    u8 pad155[3];
    f32 depth;
    u8 pad15c[0x170 - 0x15c];
    f32 speed;
};

void func_001DBF90(struct Obj_1dbf90 *self, s32 arg) {
    self->body[0x587] = 0;
    av1_fn_002003a0(self->body, self->speed);
    if (self->swimming == 0) {
        av1_fn_001dc090(self);
    } else if (self->depth <= 0.0f) {
        av1_fn_001dc030(self);
    } else {
        av1_fn_001be1d8(self->owner, av1_g_00426520, 2, arg);
        self->mode = 2;
    }
}
