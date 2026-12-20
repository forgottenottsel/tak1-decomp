#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00122c08(s32, s32, s32);
extern s32 av1_fn_001b94d0(s32);
extern void av1_fn_001d3588(s32);
extern void av1_fn_001e72b8(s32);

void func_001D4110(s32 a0) {
    if (*(u8 *)PS2_PTR(a0 + 364) & 1) {
        *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 156) + 4064) = *(f32 *)PS2_PTR(a0 + 352);
    } else {
        *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 156) + 4064) = *(f32 *)PS2_PTR(a0 + 348) * *(f32 *)PS2_PTR(a0 + 344);
    }
    av1_fn_001e72b8(*(s32 *)PS2_PTR(a0 + 156));
    if (av1_fn_00122c08(av1_fn_001b94d0(*(s32 *)PS2_PTR(a0)), 8, 1) != 0) {
        av1_fn_001d3588(a0);
    }
}
