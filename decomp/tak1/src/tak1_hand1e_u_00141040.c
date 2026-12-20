#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00434930[];
extern void av1_fn_00140518(s32);
extern s32 av1_fn_00140670(s32, s32);
extern void av1_fn_001406e8(s32, s32);
extern s32 av1_gp_00421f38;
extern void av1_fn_00140720(s32, f32);
extern s32 av1_fn_00140578(s32);
extern void av1_fn_00140840(s32, s32);
extern void av1_fn_00140a80(s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define B(p, o) (*(u8 *)PS2_PTR((p) + (o)))

static inline void set15_00141040(u8 *t) {
    t[0x15] = 1;
}

void func_00141040(s32 a0, s32 a1) {
    s32 idx;
    s32 e;
    s32 c = PS2_ADDR(av1_g_00434930);
    av1_fn_00140518(a0);
    idx = av1_fn_00140670(a0, W(c, 4));
    if (idx != -1 && B(a0, 0x4a) != 0) {
        s32 p;
        W(a0, 0x20) = W(a0, 0x2c) + idx * 0xb0;
        av1_fn_001406e8(a0, W(c, 4));
        p = 0;
        if (W(av1_gp_00421f38, 0x254) != 0) {
            p = W(av1_gp_00421f38, 0x24c);
        }
        av1_fn_00140720(a0, *(f32 *)PS2_PTR(p + 0x298) / *(f32 *)PS2_PTR(p + 0x29c));
        B(a0, 0x48) = 1;
        av1_fn_00140840(a0, av1_fn_00140578(a0));
        av1_fn_00140a80(a0);
        B(a0, 0x48) = 0;
    }
    idx = av1_fn_00140670(a0, a1);
    if (idx != -1) {
        B(a0, 0x48) = 0;
        e = W(a0, 0x2c) + idx * 0xb0;
        W(a0, 0x20) = e;
        if (W(e, 0x60) != 0) {
            set15_00141040(av1_g_00434930);
            B(a0, 0x48) = 1;
            W(a0, 0x14) = 3;
        }
    }
    av1_fn_00140518(a0);
}
