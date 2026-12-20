#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

struct Vt_3347a8 {
    u8 pad0[0x58];
    s16 d58;
    s16 p5a;
    s32 (*f5c)(void *, f32, f32);
    u8 pad60[0x78 - 0x60];
    s16 d78;
    s16 p7a;
    s32 (*f7c)(void *);
};

struct Obj_3347a8 {
    u8 pad0[0x2c];
    struct Vt_3347a8 *vt;
};

void func_003347A8(f32 fa, f32 fb, f32 fc, struct Obj_3347a8 *self) {
    f32 c = fc;
    f32 b = fb;
    f32 a = fa;

    self->vt->f7c((u8 *)self + self->vt->d78);
    self->vt->f5c((u8 *)self + self->vt->d58, a, c);
    self->vt->f5c((u8 *)self + self->vt->d58, b, c);
}
