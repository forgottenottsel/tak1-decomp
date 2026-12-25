#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002084d0(void);
struct Sub_208448 { u8 pad0[0x108]; s32 f108; u8 pad10C[0x20c]; s32 f318; u32 pad31C; s32 f320; };
struct Inner_208448 { u8 pad0[0x3e48]; s32 sub; };
struct Obj_208448 { s32 inner; u8 pad4[0xc]; s32 f10; f32 f14; };
s32 func_00208448(struct Obj_208448 *a0, s32 a1) {
    struct Sub_208448 *s = (struct Sub_208448 *)PS2_PTR(((struct Inner_208448 *)PS2_PTR(a0->inner))->sub);
    s32 r = 0;
    if ((s->f318 ^ 0x14) == 0 || (s->f320 ^ 0x14) == 0 || s->f108 != 0) {
        r = 1;
    }
    if (r & 0xff) {
        return 0;
    }
    if (a1 == a0->f10 && a0->f14 != 0.0f) {
        return 0;
    }
    return av1_fn_002084d0();
}
