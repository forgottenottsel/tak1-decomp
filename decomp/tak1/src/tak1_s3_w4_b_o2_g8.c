#include "ps2_types.h"

extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern s32 av1_gp_00421c20;
extern u8 av1_g_00421c28[];
extern u8 av1_g_00421c30[];
extern u8 av1_g_00421c40[];
extern u8 av1_g_0042e250[];
extern void av1_fn_0038131c(char *dst, const char *src);

extern const char *av1_g_003ded38[][7];
char *func_00123620(s32 a0, u8 *a1, s32 a2) {
    (void)a0;
    av1_gp_00421c20 ^= 1;
    if (a1 == 0) {
        av1_fn_0038131c((char *)(av1_g_0042e250 + av1_gp_00421c20 * 0x32),
                        a2 != 0 ? (const char *)av1_g_00421c28 : (const char *)av1_g_00421c30);
    } else {
        av1_fn_003821d0((char *)(av1_g_0042e250 + av1_gp_00421c20 * 0x32),
                        (const char *)av1_g_00421c40,
                        av1_g_003ded38[*(s32 *)(a1 + 0x38)][1]);
    }
    return (char *)(av1_g_0042e250 + av1_gp_00421c20 * 0x32);
}
