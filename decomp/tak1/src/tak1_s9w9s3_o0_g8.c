#include "ps2_types.h"

extern s32 av1_s9w9s3_fn_0021a658(void *a0);
extern s32 av1_s9w9s3_fn_0038ff48(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w9s3_gp_00427cdc;
extern s32 av1_s9w9s3_gp_00427ce4;
extern s32 av1_s9w9s3_gp_00427ce8;
extern s32 av1_s9w9s3_gp_00427cec;
extern s32 av1_s9w9s3_gp_0042be04;
extern u8 *av1_s9w9s3_gp_00427cd8;
extern u8 *av1_s9w9s3_gp_00427ce0;
extern u8 av1_s9w9s3_g_0041a578[];
extern u8 av1_s9w9s3_g_0041ad30[];
extern u8 av1_s9w9s3_g_0041b1e8[];
extern u8 av1_s9w9s3_g_0041ba50[];
extern u8 av1_s9w9s3_gp_0042bc50[4];
extern void av1_s9w9s3_fn_00218d50(void *a0);
extern void av1_s9w9s3_fn_002194c0(void *a0);
extern void av1_s9w9s3_fn_0021d098(void *a0);
extern void av1_s9w9s3_fn_0035ac40(s32 a0);
extern void av1_s9w9s3_fn_0035acc8(void);
extern void av1_s9w9s3_fn_0035aef8(s16 a0);
extern void av1_s9w9s3_fn_0035af98(s32 a0);
extern void av1_s9w9s3_fn_00362138(void);
extern void av1_s9w9s3_fn_003621d8(void);
extern void av1_s9w9s3_fn_00381fe8(void *a0);
extern void av1_s9w9s3_fn_0038d258(const char *fmt, ...);

void av1_s9w9s3_00217c88(void) {
    s32 i;

    if (av1_s9w9s3_gp_00427ce0 != (u8 *)0) {
        for (i = 0; i < av1_s9w9s3_gp_00427ce4; i++) {
            av1_s9w9s3_fn_002194c0(av1_s9w9s3_gp_00427ce0 + i * 0x18);
        }
        av1_s9w9s3_fn_0021d098(av1_s9w9s3_gp_00427ce0);
        av1_s9w9s3_gp_00427ce0 = (u8 *)0;
    }
    av1_s9w9s3_gp_00427ce4 = 0;
    av1_s9w9s3_gp_00427ce8 = 0;
    if (av1_s9w9s3_gp_00427cd8 != (u8 *)0) {
        for (i = 0; i < av1_s9w9s3_gp_00427cdc; i++) {
            av1_s9w9s3_fn_00218d50(av1_s9w9s3_gp_00427cd8 + i * 0x24);
        }
        av1_s9w9s3_fn_0021d098(av1_s9w9s3_gp_00427cd8);
        av1_s9w9s3_gp_00427cd8 = (u8 *)0;
    }
    av1_s9w9s3_gp_00427cdc = 0;
    av1_s9w9s3_gp_00427cec = 2;
}
s32 av1_s9w9s3_00357bf0(register s32 arg0) {
    s32 fd;
    s32 count;

    (void)arg0;
    fd = av1_s9w9s3_fn_0021a658(av1_s9w9s3_gp_0042bc50);
    count = 0x20;
loop:
    if (av1_s9w9s3_fn_0038ff48(fd, 0, 0) >= 0) {
        goto found;
    }
    av1_s9w9s3_fn_00381fe8(av1_s9w9s3_g_0041a578);
    if (--count == 0) {
        return 0;
    }
    goto loop;
found:
    return 1;
}
s32 av1_s9w9s3_0035fd48(s32 arg0, s32 arg1) {
    if (arg0 >= av1_s9w9s3_gp_0042be04) {
        av1_s9w9s3_fn_0038d258((const char *)av1_s9w9s3_g_0041ba50);
        av1_s9w9s3_fn_0038d258((const char *)av1_s9w9s3_g_0041b1e8, arg0);
        av1_s9w9s3_fn_0038d258((const char *)av1_s9w9s3_g_0041ad30);
        return -1;
    }
    av1_s9w9s3_fn_00362138();
    av1_s9w9s3_fn_0035ac40(0x4a);
    av1_s9w9s3_fn_0035aef8((s16)arg0);
    av1_s9w9s3_fn_0035af98(arg1);
    av1_s9w9s3_fn_0035acc8();
    av1_s9w9s3_fn_003621d8();
    return 0;
}
