#include "ps2_types.h"

extern u8 av1_s9w17s2_g_003e5b60[];
extern u8 av1_s9w17s2_g_004410b0[];
extern u8 av1_s9w17s2_g_004410f8[];
extern void av1_s9w17s2_fn_00380e38(void *dst, s32 val, u32 len);

struct Av1S9W17S2_76 {
    u32 words[19];
};

void av1_s9w17s2_002ac5f0(void) {
    *(struct Av1S9W17S2_76 *)av1_s9w17s2_g_004410f8 = *(struct Av1S9W17S2_76 *)av1_s9w17s2_g_003e5b60;
    av1_s9w17s2_fn_00380e38(av1_s9w17s2_g_004410b0, 0, 0x48);
}
