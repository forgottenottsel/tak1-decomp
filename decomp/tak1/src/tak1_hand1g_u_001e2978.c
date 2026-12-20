#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0020df38(s32, s32);
extern u8 av1_g_00425aa8[];
extern s32 av1_fn_00287fe0(s32, s32, f32, f32);
extern s32 av1_gp_00421628;
extern void av1_fn_00124080(s32, s32, s32, f32);
extern s32 av1_gp_00421f38;
extern u8 av1_g_00425ab0[];
extern void av1_fn_0013dd08(s32, s32, s32);
extern void av1_fn_001e4218(s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern void av1_fn_001e42e8(s32);
extern u8 av1_g_00426690[];
extern s32 av1_fn_002dcdb8(s32, s32);
extern s32 av1_fn_0029c5e0(s32, s32, s32, f32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 full_001E2978(s32 g) {
    return av1_fn_0020df38(g, 6) >= (u32)W(W(g, 0x330) * 12 + W(g, 0x310), 8);
}

void func_001E2978(s32 a0) {
    if (!full_001E2978(W(W(a0, 0), 0x3e48))) {
        av1_fn_00287fe0(PS2_ADDR(av1_g_00425aa8), 0, 1.0f, 0.0f);
        av1_fn_00124080(av1_gp_00421628 + 0x5114, 0x10, 1, 2.0f);
        av1_fn_0013dd08(av1_gp_00421f38, PS2_ADDR(av1_g_00425ab0), 4);
        return;
    }
    av1_fn_001e4218(a0);
    switch (W(W(W(a0, 0), 0x3e48), 0x330)) {
    case 1:
        if (*(u8 *)PS2_PTR(W(a0, 0x9c) + 0xfec)) {
            av1_fn_001c19a0(W(a0, 0), 0x3600, 0, 0, 0, 1);
        }
        break;
    case 2:
        if (*(u8 *)PS2_PTR(W(a0, 0x9c) + 0xfec)) {
            av1_fn_001c19a0(W(a0, 0), 0x3900, 0, 0, 0, 1);
        }
        break;
    case 3:
        if (*(u8 *)PS2_PTR(W(a0, 0x9c) + 0xfec)) {
            av1_fn_001c19a0(W(a0, 0), 0x3b00, 0, 0, 0, 1);
        }
        break;
    case 4:
        av1_fn_001e42e8(a0);
        *(u8 *)PS2_PTR(a0 + 0x1b0) = 1;
        if (W(a0, 0x1b4) == 0) {
            W(a0, 0x1b4) = av1_fn_0029c5e0(PS2_ADDR(av1_g_00426690), W(a0, 0),
                av1_fn_002dcdb8(W(a0, 0), *(u8 *)PS2_PTR(W(a0, 0) + 0x42b4)), 0.5f);
        }
        break;
    case 5:
        if (*(u8 *)PS2_PTR(W(a0, 0x9c) + 0xfec)) {
            av1_fn_001c19a0(W(a0, 0), 0x3a00, 0, 0, 0, 1);
        }
        break;
    }
}
