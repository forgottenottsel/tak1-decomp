#include "ps2_types.h"

void av1_m2c_00369e40(void *arg0, u32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 temp_a1_2;
    u32 var_t0;

    var_t0 = arg1;
    if ((*(s32 *)((u8 *)(arg0) + (0))) == 0) {
        temp_a0 = (*(u32 *)((u8 *)(arg0) + (0x2C)));
        temp_a1 = 0x28 - temp_a0;
        temp_a1_2 = (var_t0 < temp_a1) ? var_t0 : temp_a1;
        temp_a0_2 = temp_a0 + temp_a1_2;
        (*(u32 *)((u8 *)(arg0) + (0x2C))) = temp_a0_2;
        if (temp_a0_2 >= 0x28U) {
            (*(s32 *)((u8 *)(arg0) + (0))) = 1;
        }
        var_t0 -= temp_a1_2;
    }
    (*(s32 *)((u8 *)(arg0) + (0x38))) = (s32) ((*(s32 *)((u8 *)(arg0) + (0x38))) + var_t0);
    (*(s32 *)((u8 *)(arg0) + (0x40))) = (s32) ((*(s32 *)((u8 *)(arg0) + (0x40))) + var_t0);
    (*(s32 *)((u8 *)(arg0) + (0x34))) = (s32) ((s32) ((*(s32 *)((u8 *)(arg0) + (0x34))) + var_t0) % (s32) (*(s32 *)((u8 *)(arg0) + (0x3C))));
}
