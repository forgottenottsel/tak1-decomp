#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
#endif
#endif

extern void av1_m2c_fn_0019ff88(s32 a0);
extern void av1_m2c_fn_001a0618(s32 a0, s32 a1);
extern void av1_m2c_fn_001a0960(s32 a0, s32 a1);
extern void av1_m2c_fn_001a0e58(u8 *a0, s32 a1);
extern void av1_m2c_fn_001a0f38(u8 *a0, s32 a1);
extern void av1_m2c_fn_00273ab0(void *self);
extern void av1_m2c_fn_00334238(u8 *self, s32 flags);

void av1_m2c_00274308(void *arg0) {
    s32 *var_v0;
    s32 var_a0;
    s32 var_s0;
    void *temp_v1;

    var_s0 = 0;
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (4))) > 0) {
        do {
            temp_v1 = (*(void **)((u8 *)(arg0) + (0x1C)));
            var_a0 = var_s0;
            if (var_s0 >= 0) {
                if (var_s0 >= (*(s32 *)((u8 *)(temp_v1) + (4)))) {
                    var_v0 = NULL;
                } else {
                    goto block_6;
                }
            } else {
                var_a0 = (*(s32 *)((u8 *)(temp_v1) + (4))) - 1;
block_6:
                var_v0 = OPENTAK_I2P(s32 *, (*(s32 *)((u8 *)(temp_v1) + (0))) + (var_a0 * 4));
            }
            var_s0 += 1;
            av1_m2c_fn_00273ab0(OPENTAK_I2P(void *, *var_v0));
        } while (var_s0 < (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (4))));
    }
}
void av1_m2c_003348e8(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f0;
    void *temp_s0;
    void *var_a0;

    var_a0 = (*(void **)((u8 *)(arg0) + (0x20)));
    if (var_a0 != NULL) {
        do {
            temp_f0 = (*(f32 *)((u8 *)(var_a0) + (8)));
            temp_s0 = (*(void **)((u8 *)(var_a0) + (4)));
            if ((fparg0 <= temp_f0) && (temp_f0 <= fparg1)) {
                if ((*(void **)((u8 *)(arg0) + (0x20))) == var_a0) {
                    (*(void **)((u8 *)(arg0) + (0x20))) = temp_s0;
                }
                if (var_a0 != NULL) {
                    av1_m2c_fn_00334238(var_a0, 3);
                }
            }
            var_a0 = temp_s0;
        } while (var_a0 != NULL);
    }
}
void av1_m2c_0019fb40(void *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((u8 *)(arg0) + (0x4A8)));
    switch (temp_v1) {                              /* irregular */
    case 1:
        av1_m2c_fn_0019ff88(OPENTAK_P2I(s32, arg0));
        av1_m2c_fn_001a0618(OPENTAK_P2I(s32, arg0), arg1);
        break;
    case 2:
        av1_m2c_fn_001a0960(OPENTAK_P2I(s32, arg0), arg1);
        break;
    case 10:
        av1_m2c_fn_001a0e58(arg0, arg1);
        break;
    case 11:
        av1_m2c_fn_001a0f38(arg0, arg1);
        break;
    }
    (*(s8 *)((u8 *)(arg0) + (0x4AC))) = 1;
}
