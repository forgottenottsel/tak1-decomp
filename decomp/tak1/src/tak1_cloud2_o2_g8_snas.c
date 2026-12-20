#include "ps2_types.h"

extern s32 av1_c2_fn_0022ab18(void *a0, void *a1);
extern s32 av1_c2_fn_00286af8(const void *p0);
extern s32 av1_c2_fn_00286d38(void *obj, void *dst, s32 len);
extern s32 av1_c2_g_004285bc;
extern u8 av1_c2_g_0040e210[];
extern u8 av1_c2_g_0040e238[];
extern u8 av1_c2_g_0040e258[];
extern u8 av1_c2_g_00428420[];
extern void *av1_c2_fn_0021d208(s32 a0);
extern void *av1_c2_fn_002867a0(const char *a0, s32 a1, s32 a2);
extern void av1_c2_fn_0021d348(void *a0);
extern void av1_c2_fn_0022a730(void *a0, void *fmt, ...);
extern void av1_c2_fn_0022a780(void *a0, void *fmt, ...);
extern void av1_c2_fn_0022d0d0(u8 *obj, const char *src, char *dst);
extern void av1_c2_fn_0022f690(const char *s);
extern void av1_c2_fn_00286720(void *a0, s32 a1);

s32 av1_c2_0022adc8(u8 *a0, const char *a1) {
    char buf[512];
    void *f;
    s32 len;
    u8 *mem;
    s32 old_val;
    s32 res;

    if (av1_c2_g_004285bc != 0) {
        av1_c2_fn_0022f690(a1);
        return 1;
    }
    if (a1[0] != '\0') {
        av1_c2_fn_0022d0d0(a0, a1, buf);
    } else {
        av1_c2_fn_0022d0d0(a0, *(const char **)(a0 + 0x10), buf);
    }
    f = av1_c2_fn_002867a0(buf, 0, 0);
    if (f == 0) {
        av1_c2_fn_0022a730(a0, av1_c2_g_0040e210, buf);
        return 0;
    }
    len = av1_c2_fn_00286af8(f);
    mem = (u8 *)av1_c2_fn_0021d208(len + 1);
    if (mem == 0) {
        av1_c2_fn_0022a730(a0, av1_c2_g_0040e238, a1);
        av1_c2_fn_00286720(f, 3);
        return 0;
    }
    if (av1_c2_fn_00286d38(f, mem, len) == len) {
        mem[len] = 0;
        av1_c2_fn_00286720(f, 3);
        av1_c2_fn_0022a780(a0, av1_c2_g_00428420, buf);
        old_val = *(s32 *)(a0 + 4);
        *(s32 *)(a0 + 4) = 1;
        res = av1_c2_fn_0022ab18(a0, mem);
        *(s32 *)(a0 + 4) = old_val;
        av1_c2_fn_0021d348(mem);
        return res;
    } else {
        av1_c2_fn_0022a730(a0, av1_c2_g_0040e258, a1);
        av1_c2_fn_0021d348(mem);
        av1_c2_fn_00286720(f, 3);
        return 0;
    }
}
