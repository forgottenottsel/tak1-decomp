#include "ps2_types.h"

extern void av1_jalr1_fn_002ca3e0(void *a0, u8 *a1);

void av1_jalr1_002c8df0(void *arg0, u8 *arg1, s32 *arg2) {
    s32 (*temp_v1)(s32, s32, s32);
    s32 temp_v0;
    s32 temp_v0_2;

    if (arg2 != NULL) {
        *arg2 = (*(s32 *)((u8 *)(arg0) + (0x3C)));
    }
    if ((u32) ((*(s32 *)((u8 *)(arg0) + (0))) - 4) < 2U) {
        (*(s32 (**)(s32, s32))((u8 *)(arg1) + (0x24)))((*(s32 *)((u8 *)(arg1) + (0x28))), (*(s32 *)((u8 *)(arg0) + (0xC))));
    }
    if ((*(s32 *)((u8 *)(arg0) + (0))) == 6) {
        av1_jalr1_fn_002ca3e0((*(void **)((u8 *)(arg0) + (4))), arg1);
    }
    temp_v0 = (*(s32 *)((u8 *)(arg0) + (0x28)));
    temp_v1 = (*(s32 (**)(s32, s32, s32))((u8 *)(arg0) + (0x38)));
    (*(s32 *)((u8 *)(arg0) + (0x30))) = temp_v0;
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1C))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x20))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x34))) = temp_v0;
    if (temp_v1 != NULL) {
        temp_v0_2 = temp_v1(0, 0, 0);
        (*(s32 *)((u8 *)(arg0) + (0x3C))) = temp_v0_2;
        (*(s32 *)((u8 *)(arg1) + (0x30))) = temp_v0_2;
    }
}
