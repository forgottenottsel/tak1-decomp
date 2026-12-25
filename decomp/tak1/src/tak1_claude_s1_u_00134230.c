#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00420c78[];
extern void av1_fn_00287fe0(void *name, s32 a1, f32 vol, f32 pitch);

struct Vt_134230 {
    u8 pad0[0x3f0];
    s16 d3f0;
    s16 p3f2;
    s32 f3f4;
    s16 d3f8;
    s16 p3fa;
    s32 f3fc;
    u8 pad400[0x428 - 0x400];
    s16 d428;
    s16 p42a;
    s32 f42c;
};

struct Obj_134230 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_134230 * */
    u8 pad1a4[0xa014 - 0x1a4];
    s32 scroll;
    u8 pad_a018[4];
    u8 state;
    u8 pad_a01d[7];
    u8 pressed;
    u8 count2;
    u8 count;
};

void func_00134230(struct Obj_134230 *self) {
    if (self->state == 2) {
        s32 old = self->scroll;
        self->scroll = old + 8;
        if (self->count - 1 < self->scroll) {
            self->scroll = old;
        } else {
            av1_fn_00287fe0(av1_g_00420c78, 0, 1.0f, 0.0f);
            PS2_CALLFN(s32, (void *), ((struct Vt_134230 *)PS2_PTR(self->vt))->f42c)((u8 *)self + ((struct Vt_134230 *)PS2_PTR(self->vt))->d428);
        }
    } else if (self->pressed != 0 && (self->state != 0 || self->count2 >= 2)) {
        av1_fn_00287fe0(av1_g_00420c78, 0, 1.0f, 0.0f);
        self->pressed = 0;
        PS2_CALLFN(void, (void *), ((struct Vt_134230 *)PS2_PTR(self->vt))->f3fc)((u8 *)self + ((struct Vt_134230 *)PS2_PTR(self->vt))->d3f8);
    }
}
