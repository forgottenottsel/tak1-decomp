#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

struct Vt_3347a8 {
    u8 pad0[0x58];
    s16 d58;
    s16 p5a;
    s32 f5c;
    u8 pad60[0x78 - 0x60];
    s16 d78;
    s16 p7a;
    s32 f7c;
};

struct Obj_3347a8 {
    u8 pad0[0x2c];
    s32 vt; /* struct Vt_3347a8 * */
};

void func_003347A8(f32 fa, f32 fb, f32 fc, struct Obj_3347a8 *self) {
    f32 c = fc;
    f32 b = fb;
    f32 a = fa;

    PS2_CALLFN(s32, (void *), ((struct Vt_3347a8 *)PS2_PTR(self->vt))->f7c)((u8 *)self + ((struct Vt_3347a8 *)PS2_PTR(self->vt))->d78);
    PS2_CALLFN(s32, (void *, f32, f32), ((struct Vt_3347a8 *)PS2_PTR(self->vt))->f5c)((u8 *)self + ((struct Vt_3347a8 *)PS2_PTR(self->vt))->d58, a, c);
    PS2_CALLFN(s32, (void *, f32, f32), ((struct Vt_3347a8 *)PS2_PTR(self->vt))->f5c)((u8 *)self + ((struct Vt_3347a8 *)PS2_PTR(self->vt))->d58, b, c);
}
