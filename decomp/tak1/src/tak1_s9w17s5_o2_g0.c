#include "ps2_types.h"

extern s32 av1_s9w17s5_fn_0028d5c0(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w17s5_fn_0028e020(s32 a0, s32 a1);

void av1_s9w17s5_0028d708(u8 *a0, s32 a1, s32 a2) {
    s32 v0;

    v0 = av1_s9w17s5_fn_0028d5c0(0x62, a2, a1, 0);
    if (v0 != 0) {
        *(s32 *)(a0 + 4) = av1_s9w17s5_fn_0028e020(v0, 0);
        *(s32 *)(a0 + 0) = 0;
        return;
    }
    if ((*(s32 *)(a0 + 0) = av1_s9w17s5_fn_0028d5c0(0x21, a2, a1, 0)) == 0 &&
        (*(s32 *)(a0 + 0) = av1_s9w17s5_fn_0028d5c0(0x20, a2, a1, 0)) == 0 &&
        (*(s32 *)(a0 + 0) = av1_s9w17s5_fn_0028d5c0(0x27, a2, a1, 0)) == 0) {
        if ((v0 = av1_s9w17s5_fn_0028d5c0(0x22, a2, a1, 0)) != 0 ||
            (v0 = av1_s9w17s5_fn_0028d5c0(0x23, a2, a1, 0)) != 0 ||
            (v0 = av1_s9w17s5_fn_0028d5c0(0x28, a2, a1, 0)) != 0) {
            *(s32 *)(a0 + 0) = av1_s9w17s5_fn_0028e020(v0, 0);
        }
    }
    *(s32 *)(a0 + 4) = 0;
}
