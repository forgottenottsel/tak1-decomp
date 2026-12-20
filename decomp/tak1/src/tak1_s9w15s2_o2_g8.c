#include "ps2_vu0_mmi.h"

extern s32 av1_s9w15s2_fn_00257d70(s32 a0);
extern s32 av1_s9w15s2_gp_00428ae0;
extern s32 av1_s9w15s2_gp_00428ae8[2];
extern u8 *av1_s9w15s2_fn_00136bf8();
extern u8 *av1_s9w15s2_fn_002be098(void *a0);
extern u8 av1_s9w15s2_g_003f94e8[];
extern u8 av1_s9w15s2_g_00423fd8[];
extern u8 av1_s9w15s2_g_00423fe8[];
extern u8 av1_s9w15s2_g_00436f30[];
extern u8 av1_s9w15s2_g_004442a8[];
extern u8 av1_s9w15s2_gp_00428af8[3];
extern u8 av1_s9w15s2_gp_00428afb;
extern void *av1_s9w15s2_gp_00421f38;
extern void av1_s9w15s2_fn_0013dd08(void *a0, u8 *a1, s32 a2);
extern void av1_s9w15s2_fn_001c44f0(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_s9w15s2_fn_002a2f48(u8 *a0, u8 *a1, u8 *a2, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern void av1_s9w15s2_fn_002c3a80(u8 *obj, s32 a1, s32 a2, void *a3, u8 *t0);
extern void av1_s9w15s2_fn_00377398(s32 a0);
extern void av1_s9w15s2_fn_00377418(s32 a0);

void av1_s9w15s2_00172670(u8 *a0) {
    u8 *s1;
    u8 *s0;
    u8 sp10[16];

    s1 = av1_s9w15s2_fn_002be098(a0);
    s0 = *(u8 **)(a0 + 0xc8);
    if (s1 != 0) {
        if (((u8 *(*)(void *, ps2_s128, void *))av1_s9w15s2_fn_00136bf8)(av1_s9w15s2_gp_00421f38, *(ps2_s128 *)(s0 + 0x40), sp10) == s1) {
            av1_s9w15s2_fn_002a2f48(av1_s9w15s2_g_00423fd8, s1 + 0x40, s1 + 0x80, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
            av1_s9w15s2_fn_001c44f0(*(void **)(s1 + 0x3e48), 0x1a, 0, 1);
            av1_s9w15s2_fn_0013dd08(av1_s9w15s2_gp_00421f38, av1_s9w15s2_g_003f94e8, 0xc);
        } else {
            av1_s9w15s2_fn_002a2f48(av1_s9w15s2_g_00423fe8, s1 + 0x40, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
            av1_s9w15s2_fn_002c3a80(av1_s9w15s2_g_004442a8, 0x200aa, 0, s0, s1);
        }
    }
}
void av1_s9w15s2_00256e10(f32 *a0) {
    s32 idx;
    s32 off;
    f32 *dst;

    idx = av1_s9w15s2_gp_00428ae0;
    off = idx * 0xc0;
    off += av1_s9w15s2_gp_00428ae8[idx] * 0x40;
    dst = (f32 *)(av1_s9w15s2_g_00436f30 + off);
    dst[0] = a0[0];
    dst[1] = a0[1];
    dst[2] = a0[2];
    dst[3] = a0[3];
    dst[4] = a0[4];
    dst[5] = a0[5];
    dst[6] = a0[6];
    dst[7] = a0[7];
    dst[8] = a0[8];
    dst[9] = a0[9];
    dst[10] = a0[10];
    dst[11] = a0[11];
    dst[12] = a0[12];
    dst[13] = a0[13];
    dst[14] = a0[14];
    dst[15] = a0[15];
    av1_s9w15s2_gp_00428af8[idx] = 0;
    if (idx == 0) {
        av1_s9w15s2_fn_00377398(av1_s9w15s2_fn_00257d70(0));
        av1_s9w15s2_gp_00428afb = 1;
    } else if (idx == 2) {
        av1_s9w15s2_fn_00377418(av1_s9w15s2_fn_00257d70(2));
    }
}
