#include "ps2_types.h"

extern s32 av1_s9w15s3_fn_0021a658(void *a0);
extern s32 av1_s9w15s3_fn_0021ab18(char *name, s32 *a1, s32 *a2);
extern s32 av1_s9w15s3_fn_0021b170(s32 a0, s32 a1, s32 a2, s32 a3, u64 *t0);
extern s32 av1_s9w15s3_fn_0021b238(s32 a0, s32 a1);
extern s32 av1_s9w15s3_fn_0022ad68(s32 a0, char *dst);
extern s32 av1_s9w15s3_fn_0028c1f8(char *name, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern s32 av1_s9w15s3_fn_0028c280(void);
extern s32 av1_s9w15s3_fn_0028c4e0(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w15s3_fn_0028da08(void *a0);
extern s32 av1_s9w15s3_fn_0028de80(s32 a0, s32 a1);
extern s32 av1_s9w15s3_g_004283ac;
extern u8 *av1_s9w15s3_gp_00429668;
extern u8 av1_s9w15s3_g_003df3b8[];
extern u8 av1_s9w15s3_g_00410690[];
extern u8 av1_s9w15s3_g_004106c0[];
extern u8 av1_s9w15s3_g_00421d20[];
extern u8 av1_s9w15s3_g_00428c50[];
extern u8 av1_s9w15s3_g_00441200[];
extern void av1_s9w15s3_fn_00125190(void);
extern void av1_s9w15s3_fn_00220980(s32 a0);
extern void av1_s9w15s3_fn_00220ae0(u32 a0);
extern void av1_s9w15s3_fn_0022a6e0(s32 a0, u8 *fmt, s32 a2);
extern void av1_s9w15s3_fn_0022a780(s32 a0, u8 *fmt, s32 a2);
extern void av1_s9w15s3_fn_0025dc70(void *a0, s32 a1, char *name);
extern void av1_s9w15s3_fn_0025f798(void *a0, s32 a1, char *name, char *dst);
extern void av1_s9w15s3_fn_0028c068(s32 a0);
extern void av1_s9w15s3_fn_0028c080(void);
extern void av1_s9w15s3_fn_0028c0a8(void);
extern void av1_s9w15s3_fn_003821d0(char *dst, u8 *fmt, s32 a2);

s32 av1_s9w15s3_00124418(s32 a0, s32 a1) {
    char buf[112];
    s32 v1;
    s32 v2;
    u64 status;
    s32 h;
    s32 ret;

    (void)a0;
    av1_s9w15s3_fn_003821d0(buf, av1_s9w15s3_g_00421d20, a1);
    h = av1_s9w15s3_fn_0021ab18(buf, &v1, &v2);
    do {
        av1_s9w15s3_fn_00125190();
    } while (av1_s9w15s3_fn_0021b170(h, 0, 0, 0, &status) != 1);
    av1_s9w15s3_fn_0021b238(h, 0);
    av1_s9w15s3_fn_0028c080();
    av1_s9w15s3_fn_0028c068(2);
    av1_s9w15s3_fn_0028c068(8);
    av1_s9w15s3_fn_0028c068(4);
    ret = av1_s9w15s3_fn_0028c1f8(buf, v1, v2, 0, 0, 0);
    av1_s9w15s3_fn_0028c0a8();
    if (ret == 0) {
        av1_s9w15s3_gp_00429668 = NULL;
    } else {
        av1_s9w15s3_gp_00429668 = av1_s9w15s3_g_003df3b8;
    }
    return ret;
}
s32 av1_s9w15s3_0025dd78(void *a0, s32 a1) {
    char s1[256];
    char s2[256];
    s32 i;

    i = 0;
    do {
        av1_s9w15s3_fn_003821d0(s1, av1_s9w15s3_g_00428c50, i);
        av1_s9w15s3_fn_0025f798(a0, a1, s1, s2);
        if (av1_s9w15s3_fn_0022ad68(av1_s9w15s3_g_004283ac, s2) != 0) {
            av1_s9w15s3_fn_0025dc70(a0, a1, s1);
        }
        i++;
    } while (i < 16);
    return 1;
}
s32 av1_s9w15s3_0028c110(void *a0, s32 a1, s32 a2) {
    s32 ret;

    *(u32 *)(av1_s9w15s3_g_00441200 + 0x94) = 0;
    ret = av1_s9w15s3_fn_0028c280();
    if (ret != 0) {
        return ret;
    }
    if (av1_s9w15s3_fn_0028da08(a0) == 0) {
        av1_s9w15s3_fn_0022a780(av1_s9w15s3_g_004283ac, av1_s9w15s3_g_00410690, av1_s9w15s3_fn_0021a658(a0));
        av1_s9w15s3_fn_0028de80(1, 0);
        return 0;
    }
    av1_s9w15s3_fn_0022a6e0(av1_s9w15s3_g_004283ac, av1_s9w15s3_g_004106c0, av1_s9w15s3_fn_0021a658(a0));
    av1_s9w15s3_fn_00220980(0x11);
    ret = av1_s9w15s3_fn_0028c4e0(a0, 0, a1, a2);
    av1_s9w15s3_fn_00220ae0(0x11);
    return ret;
}
