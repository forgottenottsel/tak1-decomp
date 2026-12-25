#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w9s4_fn_0021c1a0(s8 *arg0);
extern char av1_s9w9s4_gp_00427e20[4];
extern u8 av1_s9w9s4_g_003e5530[];
extern void av1_s9w9s4_fn_00380ef8(char *dst, const char *src);
extern void av1_s9w9s4_fn_0038131c(char *dst, const char *src);
extern const char *av1_s9w9s4_fn_00385540(s32 a0);

void av1_s9w9s4_0021bc60(s8 *arg0, char *arg1, const char *arg2, const char *arg3) {
    av1_s9w9s4_fn_0038131c(arg1, (const char *)av1_s9w9s4_g_003e5530);
    av1_s9w9s4_fn_00380ef8(arg1, arg3);
    av1_s9w9s4_fn_00380ef8(arg1, arg2);
    av1_s9w9s4_fn_00380ef8(arg1, av1_s9w9s4_fn_00385540(av1_s9w9s4_fn_0021c1a0(arg0)));
    av1_s9w9s4_fn_00380ef8(arg1, av1_s9w9s4_gp_00427e20);
}

#ifdef __cplusplus
}
#endif
