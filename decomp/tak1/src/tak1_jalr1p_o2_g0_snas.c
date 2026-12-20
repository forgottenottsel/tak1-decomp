#include "ps2_types.h"

extern s32 av1_jalr1_fn_002aa0b8(u32 handle);
extern u8 av1_jalr1_g_00440d20[];
extern u8 av1_jalr1_g_00440d30[];
extern u8 av1_jalr1_g_00440d60[];
extern void av1_jalr1_fn_00217798(u8 *arg0, u8 *arg1);
extern void av1_jalr1_fn_00217960(void *a0, void *a1);

void av1_jalr1_002a73b0(u8 *arg0) {
    s32 (*temp_v0)(s32, s32);
    u32 temp_a0;

    temp_a0 = (*(u32 *)((u8 *)(arg0) + (0xB0)));
    if (temp_a0 != 0) {
        av1_jalr1_fn_002aa0b8(temp_a0);
    }
    temp_v0 = (*(s32 (**)(s32, s32))((u8 *)(arg0) + (0xB4)));
    if (temp_v0 != NULL) {
        temp_v0((*(s32 *)((u8 *)(arg0) + (0xB8))), (*(s32 *)((u8 *)(arg0) + (0))));
    }
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    if ((*(f32 *)((u8 *)(arg0) + (0x30))) > 0.0f) {
        av1_jalr1_fn_00217798(((*(s32 *)((u8 *)(arg0) + (8))) * 0x10) + av1_jalr1_g_00440d60, arg0);
    } else {
        av1_jalr1_fn_00217798(((*(s32 *)((u8 *)(arg0) + (8))) * 0x10) + av1_jalr1_g_00440d30, arg0);
    }
    av1_jalr1_fn_00217960(av1_jalr1_g_00440d20, arg0);
    (*(s32 *)((u8 *)(arg0) + (4))) = 0;
}
