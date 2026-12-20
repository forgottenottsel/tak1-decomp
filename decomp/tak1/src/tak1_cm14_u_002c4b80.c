#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern s32 av1_g_004283ac;
extern s32 av1_g_00444350[];
extern u8 av1_g_00411050[];
extern u8 av1_g_00429f90[];
extern u8 av1_g_00429f98[];
extern u8 av1_g_00429fa8[];
extern void av1_fn_0022a780(s32 a0, const char *fmt, ...);
extern void av1_fn_002874b0(s32 a0, char *a1);
extern s32 av1_fn_002874f8(char *a0);
extern s32 av1_fn_0028c280(char *a0);
extern s32 av1_fn_002c4608(void *a0, char *a1, s32 a2, s32 a3);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void av1_fn_0038131c(char *dst, const char *src);

s32 func_002C4B80(s32 a0, const char *a1, s32 a2) {
    char buf[256];
    s32 r;
    (void)a0;
    if (av1_fn_00385298(a1, (const char *)av1_g_00429f90) == 0) return 0;
    av1_fn_0038131c(buf, (const char *)PS2_PTR(av1_g_00444350[0]));
    av1_fn_00380ef8(buf, (const char *)av1_g_00429f98);
    av1_fn_00380ef8(buf, a1);
    av1_fn_00380ef8(buf, (const char *)av1_g_00429fa8);
    r = av1_fn_002874f8(buf);
    if (r == 0) {
    if (av1_fn_0028c280(buf) == 0) return 0;
    r = av1_fn_002c4608(av1_g_00444350, buf, 0, a2);
    if (r != 0) {
        av1_fn_002874b0(r, buf);
        av1_fn_0022a780(av1_g_004283ac, (const char *)av1_g_00411050, a1, buf);
    }
    }
    return r;
}
