#include "ps2_types.h"

extern s32 av1_s9w12s2_gp_00427de0;
extern u8 av1_s9w12s2_g_0042c400[16];
extern u8 av1_s9w12s2_g_0042d300[];
extern u8 av1_s9w12s2_gp_004200a0[4];
extern void av1_s9w12s2_fn_0038131c(char *dst, const char *src);

void av1_s9w12s2_00102cd8(void) {
    av1_s9w12s2_fn_0038131c((char *)av1_s9w12s2_g_0042d300, (const char *)av1_s9w12s2_gp_004200a0);
    av1_s9w12s2_g_0042c400[0] = 0;
}
void av1_s9w12s2_002214b0(register s32 a0) {
    av1_s9w12s2_gp_00427de0 += a0;
}
