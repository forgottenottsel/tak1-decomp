#include "ps2_types.h"

extern u8 av1_s9w2s3_g_00410388[];
extern u8 av1_s9w2s3_g_00410420[];
extern void av1_s9w2s3_fn_0021d098(void *a0);
extern void av1_s9w2s3_fn_0021d2b8(void *a0);
extern void av1_s9w2s3_fn_0021d348(void *a0);
extern void av1_s9w2s3_fn_002582c0(void *self, u32 flags);
extern void av1_s9w2s3_fn_0025d288(u8 *a0, s32 a1);
extern void av1_s9w2s3_fn_00268f28(u8 *a0, s32 a1);
extern void av1_s9w2s3_fn_002ae948(void *a0, s32 a1);
extern void av1_s9w2s3_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w2s3_0022ee80(u8 *arg0, s32 arg1) {
    s32 var_a0;
    s32 var_s0;
    u32 temp_s1;
    void **temp_s0;
    void **var_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    u8 *temp_a2;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 *var_s2;

    temp_a0 = *(void **)(arg0 + 0x24);
    if (temp_a0 != NULL) {
        av1_s9w2s3_fn_0021d348(temp_a0);
    }
    temp_s0 = *(void ***)(arg0 + 0x30);
    if (temp_s0 != NULL) {
        temp_a0_2 = *temp_s0;
        if (temp_a0_2 != NULL) {
            av1_s9w2s3_fn_0021d2b8(temp_a0_2);
        }
        av1_s9w2s3_fn_0021d2b8(temp_s0);
    }
    var_s2 = arg0 + 0x28;
    if (*(s32 *)(var_s2 + 4) != 0) {
        temp_s1 = *(u32 *)(*(u8 **)(arg0 + 0x28) + 4);
        var_s0 = 0;
        if (temp_s1 != 0) {
            do {
                temp_v1 = *(u8 **)(var_s2 + 0);
                var_a0 = var_s0;
                if (var_s0 >= 0) {
                    if (var_s0 >= *(s32 *)(temp_v1 + 4)) {
                        var_v0 = NULL;
                    } else {
                        goto block_12;
                    }
                } else {
                    var_a0 = *(s32 *)(temp_v1 + 4) - 1;
block_12:
                    var_v0 = (void **)(*(u8 **)(temp_v1 + 0) + (var_a0 * 4));
                }
                temp_a2 = (u8 *)*var_v0;
                if (temp_a2 != NULL) {
                    temp_v0 = *(u8 **)(temp_a2 + 4);
                    (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_a2 + *(s16 *)(temp_v0 + 8), 3);
                }
                var_s0 += 1;
            } while ((u32)var_s0 < temp_s1);
        }
    }
    temp_s0_2 = *(u8 **)(var_s2 + 0);
    if (*(u8 *)(temp_s0_2 + 0x10) != 0) {
        temp_a0_3 = *(void **)(temp_s0_2 + 0);
        if (temp_a0_3 != NULL) {
            av1_s9w2s3_fn_00380e38(temp_a0_3, 0, *(s32 *)(temp_s0_2 + 8) * 4);
        }
    }
    *(s32 *)(temp_s0_2 + 4) = 0;
    temp_s0_3 = *(u8 **)(var_s2 + 0);
    if (temp_s0_3 != NULL) {
        temp_a0_4 = *(void **)(temp_s0_3 + 0);
        if (temp_a0_4 != NULL) {
            av1_s9w2s3_fn_0021d2b8(temp_a0_4);
        }
        av1_s9w2s3_fn_0021d2b8(temp_s0_3);
    }
    if (arg1 & 1) {
        av1_s9w2s3_fn_0021d2b8(arg0);
    }
}
void av1_s9w2s3_00261160(u8 *arg0, s32 arg1) {
    u8 *p150;
    u8 *cur;
    s32 del;
    void *p;
    void *p4;

    *(u8 **)(arg0 + 0) = av1_s9w2s3_g_00410388;
    p = *(void **)(arg0 + 0x90);
    if (p != NULL) {
        av1_s9w2s3_fn_002ae948(p, 0);
    }
    p = *(void **)(arg0 + 0x94);
    if (p != NULL) {
        av1_s9w2s3_fn_0021d348(p);
    }
    p = *(void **)(arg0 + 0x394);
    if (p != NULL) {
        av1_s9w2s3_fn_0021d348(p);
    }
    p = *(void **)(arg0 + 0x90);
    if (p != NULL) {
        p4 = *(void **)((u8 *)p + 4);
        if (p4 != NULL) {
            av1_s9w2s3_fn_0021d098(p4);
        }
    }
    p = *(void **)(arg0 + 0xD0);
    if (p != NULL) {
        av1_s9w2s3_fn_0021d098(p);
    }
    p = *(void **)(arg0 + 0x90);
    if (p != NULL) {
        av1_s9w2s3_fn_0021d098(p);
    }
    p = *(void **)(arg0 + 0x120);
    if (p != NULL) {
        av1_s9w2s3_fn_0021d098(p);
    }
    p150 = arg0 + 0x150;
    del = arg1 & 1;
    if (p150 != NULL) {
        cur = arg0 + 0x390;
        while (p150 != cur) {
            cur -= 0x60;
            av1_s9w2s3_fn_00268f28(cur + 0x30, 2);
            av1_s9w2s3_fn_00268f28(cur + 0x1C, 2);
        }
    }
    av1_s9w2s3_fn_00268f28(arg0 + 0x118, 2);
    av1_s9w2s3_fn_00268f28(arg0 + 0x104, 2);
    av1_s9w2s3_fn_00268f28(arg0 + 0xF0, 2);
    av1_s9w2s3_fn_002582c0(arg0 + 0xB4, 2U);
    av1_s9w2s3_fn_0025d288(arg0 + 0xB0, 2);
    *(u8 **)(arg0 + 0) = av1_s9w2s3_g_00410420;
    if (del != 0) {
        av1_s9w2s3_fn_0021d2b8(arg0);
    }
}
