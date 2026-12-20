#include "ps2_types.h"

extern f32 av1_s9w3s3_fn_002be0f8(u8 *arg0, s32 arg1);
extern s32 av1_s9w3s3_fn_002b4728(void *a0, u8 *a1, u8 *a2, f32 f12);
extern s32 av1_s9w3s3_fn_002b4848(void *a0, void *a1, u8 a2, f32 f12, f32 f13, f32 f14);
extern s32 av1_s9w3s3_fn_002c0900(void *self, void **out, const char *name);
extern void *av1_s9w3s3_fn_002be150(u8 *ctx_p, s32 slot, u8 *out_is_t4);
extern void av1_s9w3s3_fn_0021d348(void *a0);
extern void av1_s9w3s3_fn_002bdf98(u8 *a0, s32 a1, s32 a2);

void av1_s9w3s3_00301c88(u8 *arg0, s32 arg1) {
    u8 out_is_t4;
    void *sp4;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    s32 var_v0;
    void *temp_s3;
    void *temp_s4;
    u8 *temp_a1;
    u8 *temp_s0;

    temp_f21 = av1_s9w3s3_fn_002be0f8(arg0, arg1);
    temp_f20 = av1_s9w3s3_fn_002be0f8(arg0, arg1);
    temp_s3 = av1_s9w3s3_fn_002be150(arg0, arg1, &out_is_t4);
    temp_s4 = av1_s9w3s3_fn_002be150(arg0, arg1, &out_is_t4);
    temp_s0 = *(u8 **)(arg0 + 0xC8);
    av1_s9w3s3_fn_002c0900(*(void **)(*(u8 **)(temp_s0 + 0xA4) + 0xC), &sp4, (const char *)temp_s4);
    if (sp4 != NULL) {
        temp_f0 = temp_f21 * 0.5f;
        var_v0 = av1_s9w3s3_fn_002b4848(temp_s3, temp_s0, *((u8 *)sp4 + 0xDE), 0.5f - temp_f0, temp_f0 + 0.5f, temp_f20);
    } else {
        temp_a1 = *(u8 **)(temp_s0 + 0xA4);
        var_v0 = av1_s9w3s3_fn_002b4728(temp_s3, temp_a1 + 0x6C, temp_a1 + 0x60, temp_f20);
    }
    av1_s9w3s3_fn_002bdf98(arg0, arg1, var_v0);
    if (out_is_t4 != 0) {
        if (temp_s3 != NULL) {
            av1_s9w3s3_fn_0021d348(temp_s3);
        }
        if (temp_s4 != NULL) {
            av1_s9w3s3_fn_0021d348(temp_s4);
        }
    }
}
