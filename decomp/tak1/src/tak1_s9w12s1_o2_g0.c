#include "ps2_types.h"

extern u8 av1_s9w12s1_g_003fcce0[];
extern u8 av1_s9w12s1_g_003fcd00[];
extern u8 av1_s9w12s1_g_003fcd18[];
extern u8 av1_s9w12s1_g_00426500[];
extern u8 av1_s9w12s1_g_00426510[];
extern void av1_s9w12s1_fn_001c5d20(u8 *a0, u8 *a1, u8 *a2, s32 a3, f32 f0, f32 f1, f32 f2);

void av1_s9w12s1_001dbb08(u8 *a0) {
    *(u8 **)(a0 + 0x98) = a0 + 0xa0;
    *(u8 **)(a0 + 0x08) = a0 + 0x110;
    av1_s9w12s1_fn_001c5d20(*(u8 **)a0 + 0x2a8, a0 + 0x164, av1_s9w12s1_g_003fcce0, 1, 2.0f, 0.0f, 10.0f);
    av1_s9w12s1_fn_001c5d20(*(u8 **)a0 + 0x2a8, a0 + 0x160, av1_s9w12s1_g_003fcd00, 1, 1.0f, 0.0f, 10.0f);
    av1_s9w12s1_fn_001c5d20(*(u8 **)a0 + 0x2a8, a0 + 0x168, av1_s9w12s1_g_003fcd18, 0, 0.25f, 0.0f, 2.0f);
    av1_s9w12s1_fn_001c5d20(*(u8 **)a0 + 0x2a8, a0 + 0x16c, av1_s9w12s1_g_00426500, 1, 2.0f, 0.0f, 10.0f);
    av1_s9w12s1_fn_001c5d20(*(u8 **)a0 + 0x2a8, a0 + 0x170, av1_s9w12s1_g_00426510, 1, 1.2f, 0.0f, 1.57f);
    *(f32 *)(a0 + 0x194) = 1.0f;
}
