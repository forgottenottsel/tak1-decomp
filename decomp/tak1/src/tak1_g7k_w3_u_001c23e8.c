#include "ps2_types.h"

extern u8 av1_g_003fc050[];
extern void av1_fn_001c2540(u8 *a0, u32 *a1, s32 a2, u8 *a3, s32 t0, s32 t1, s32 t2, s32 t3);

struct Table96 {
    u32 words[24];
};

void func_001C23E8(u8 *a0) {
    struct Table96 tbl;

    tbl = *(struct Table96 *)av1_g_003fc050;
    av1_fn_001c2540(a0, tbl.words, 0x18, a0 + 0x4380, 0x2d, 0x18, 0x604, 1);
}
