#include "ps2_types.h"

extern s32 av1_s9w9s3_fn_00219d70(void);
extern s32 av1_s9w9s3_fn_0021f428(s32 a0);
extern s32 av1_s9w9s3_fn_00220f38(void *a0);
extern s32 av1_s9w9s3_fn_00221728(void *a0);
extern s32 av1_s9w9s3_fn_002d7e18(u32 a0);
extern s32 av1_s9w9s3_g_003e53d4;
extern s32 av1_s9w9s3_g_003e53d8;
extern s32 av1_s9w9s3_g_003e53dc;
extern s32 av1_s9w9s3_g_003e53e0;
extern s32 av1_s9w9s3_g_003e53e4;
extern u32 av1_s9w9s3_fn_002db340(void);
extern u32 av1_s9w9s3_g_003e53e8;
extern u8 av1_s9w9s3_g_003e53d1;
extern void av1_s9w9s3_fn_00217408(u8 a0, u8 a1);
extern void av1_s9w9s3_fn_00217b78(s32 a0, s32 a1, s32 a2);
extern void av1_s9w9s3_fn_00219c00(s32 a0);
extern void av1_s9w9s3_fn_0021a3f0(s32 a0);
extern void av1_s9w9s3_fn_0021d2b8(void *a0);
extern void av1_s9w9s3_fn_0021fe50(void);
extern void av1_s9w9s3_fn_002201b0(s32 a0);
extern void av1_s9w9s3_fn_00220f70(void *a0, s32 a1);
extern void av1_s9w9s3_fn_00357d80(s32 a0);
extern void av1_s9w9s3_fn_00358218(void *a0, void *a1);
extern void av1_s9w9s3_fn_0035e3e8(s32 a0);

s32 av1_s9w9s3_00219c58(void) {
    if (av1_s9w9s3_g_003e53e8 == 0x87654321U) {
        return 1;
    }
    av1_s9w9s3_g_003e53e8 = 0x87654321U;
    if (av1_s9w9s3_fn_00219d70() == 0) {
        return 0;
    }
    av1_s9w9s3_fn_00217408(av1_s9w9s3_g_003e53d1, 1);
    av1_s9w9s3_fn_00219c00(av1_s9w9s3_g_003e53d4);
    av1_s9w9s3_fn_00217b78(av1_s9w9s3_g_003e53dc, av1_s9w9s3_g_003e53d8, av1_s9w9s3_fn_002d7e18(av1_s9w9s3_fn_002db340()));
    av1_s9w9s3_fn_0021a3f0(av1_s9w9s3_g_003e53d8);
    av1_s9w9s3_fn_0021f428(av1_s9w9s3_g_003e53e0);
    av1_s9w9s3_fn_0021fe50();
    av1_s9w9s3_fn_002201b0(av1_s9w9s3_g_003e53e4);
    return 1;
}
void av1_s9w9s3_00221038(register u8 *arg0, register s32 arg1) {
    if (*(arg0 + 8) != 0) {
        while (av1_s9w9s3_fn_00221728(arg0) == 0) {
            av1_s9w9s3_fn_00220f70(arg0, av1_s9w9s3_fn_00220f38(arg0));
        }
    }
    if (arg1 & 1) {
        av1_s9w9s3_fn_0021d2b8(arg0);
        return;
    }
}
void av1_s9w9s3_00358580(register u8 *arg0, s32 arg1) {
    if ((u32)arg1 == 0xFFFFFFFFU) {
        return;
    }
    av1_s9w9s3_fn_0035e3e8(arg1);
    av1_s9w9s3_fn_00358218(arg0, arg0 + (arg1 * 4 + 0x64));
    av1_s9w9s3_fn_00357d80(1);
    (*(s32 *)(arg0 + 0x514))--;
}
