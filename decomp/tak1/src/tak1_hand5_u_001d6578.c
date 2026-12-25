#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_002be8c8(s32, s32);

static __inline__ f32 abs_1d6578(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

/* Start the animation for a push of the stick (x, y) far enough along one axis; byte 320 is the side last faced. */
void func_001D6578(s32 self, f32 x, f32 y) {
    s32 actor = *(s32 *)PS2_PTR(self);

    if ((s16)av1_fn_002be8c8(*(s32 *)PS2_PTR(actor + 164), 0) != 256) return;
    if (y > 0.8f && abs_1d6578(x) < 0.4f) {
        if (*(u8 *)PS2_PTR(self + 320) != 0) {
            av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 512, 1, 1, 0, 1);
        } else {
            av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 1280, 1, 1, 0, 1);
        }
    } else if (y < -0.8f && abs_1d6578(x) < 0.4f) {
        if (*(u8 *)PS2_PTR(self + 320) != 0) {
            av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 768, 1, 1, 0, 1);
        } else {
            av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 1536, 1, 1, 0, 1);
        }
    } else if (x < -0.8f && abs_1d6578(y) < 0.4f) {
        av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 1024, 1, 1, 0, 1);
        *(u8 *)PS2_PTR(self + 320) = 1;
    } else if (x > 0.8f && abs_1d6578(y) < 0.4f) {
        av1_fn_001c19a0(*(s32 *)PS2_PTR(self), 1792, 1, 1, 0, 1);
        *(u8 *)PS2_PTR(self + 320) = 0;
    }
}
