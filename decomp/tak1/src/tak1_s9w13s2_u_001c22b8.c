#include "ps2_types.h"

extern u8 av1_s9w13s2_g_003fbff0[];
extern void av1_s9w13s2_fn_001c2540(void *a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, s32 a7);

struct Av1Arr52 {
    u32 words[13];
};

void av1_s9w13s2_001c22b8(void *a0) {
    struct Av1Arr52 arr;

    arr = *(const struct Av1Arr52 *)av1_s9w13s2_g_003fbff0;
    av1_s9w13s2_fn_001c2540(a0, &arr, 0xD, (u8 *)a0 + 0x43EC, 0x46, 0x10, 0x604, 1);
}
