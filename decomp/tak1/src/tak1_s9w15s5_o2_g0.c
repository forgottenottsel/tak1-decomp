#include "ps2_types.h"

extern u32 av1_s9w15s5_fn_00253cc0(void);
extern u8 * av1_s9w15s5_fn_00254738(u32 a0);
extern u8 av1_s9w15s5_g_004442a8[];
extern void av1_s9w15s5_fn_001c19a0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s9w15s5_fn_00252ed8(u8 *a0);
extern void av1_s9w15s5_fn_002c3a80(u8 *obj, u32 a1, s32 a2, u8 *a3, u8 *t0);
extern void av1_s9w15s5_fn_002cd9b8(u8 *obj);

void av1_s9w15s5_001fc480(u8 *a0) {
    u8 *s0;
    u8 *a2;
    u8 *v0;

    s0 = *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x12c) + 0x248) + 0xa4);
    if (*(u8 **)(s0 + 0x90) == NULL) {
        *(u8 **)(s0 + 0x90) = av1_s9w15s5_fn_00254738(av1_s9w15s5_fn_00253cc0());
    }
    a2 = *(u8 **)a0;
    if (*(s16 *)(*(u8 **)(*(u8 **)(a2 + 0xa4) + 0xf0) + 0xa) == 0x3701) {
        av1_s9w15s5_fn_001c19a0(a2, 0x3702, 1, 0, 0, 1);
        v0 = *(u8 **)(s0 + 0x90);
        if (v0 != NULL) {
            *(f32 *)(v0 + 0x24) = -2.0f;
            av1_s9w15s5_fn_00252ed8(v0);
        }
        av1_s9w15s5_fn_002c3a80(av1_s9w15s5_g_004442a8, 0x2000c, 0, *(u8 **)a0, *(u8 **)(*(u8 **)(a0 + 0x12c) + 0x248));
    }
}
void av1_s9w15s5_002915b8(u8 *a0, s32 a1, s32 a2, f32 f12) {
    u32 i;
    u8 *v1;
    u8 *v0;

    for (i = 0; i < *(u16 *)(*(u8 **)(a0 + 4) + 0x32); i++) {
        v1 = (u8 *)((size_t)(i * 0x1c) + (size_t)*(u8 **)(a0 + 0x18));
        v0 = *(u8 **)(v1 + 0x18);
        (*(void (**)(u8 *, s32, s32, f32))(v0 + 0x14))(v1 + *(s16 *)(v0 + 0x10), a1, a2, f12);
    }
}
void av1_s9w15s5_002cda38(u8 *a0, u8 *a1, u32 a2, s32 a3) {
    av1_s9w15s5_fn_002cd9b8(a0);
    *(s32 *)(a0 + 0x16ac) = 8;
    if (a3 != 0) {
        (*(u8 **)(a0 + 8))[(*(s32 *)(a0 + 0x14))++] = (u8)a2;
        (*(u8 **)(a0 + 8))[(*(s32 *)(a0 + 0x14))++] = (u8)(a2 >> 8);
        (*(u8 **)(a0 + 8))[(*(s32 *)(a0 + 0x14))++] = (u8)(~a2);
        (*(u8 **)(a0 + 8))[(*(s32 *)(a0 + 0x14))++] = (u8)(~a2 >> 8);
    }
    while (a2-- != 0) {
        (*(u8 **)(a0 + 8))[(*(s32 *)(a0 + 0x14))++] = *a1++;
    }
}
void av1_s9w15s5_00369d90(u8 *a0, u8 **a1, s32 *a2, s32 *a3, s32 *t0) {
    s32 v0;
    s32 a0_val;
    s32 t2;

    if (*(s32 *)a0 == 0) {
        *a1 = a0 + (*(s32 *)(a0 + 0x2c) + 4);
        *a2 = 0x28 - *(s32 *)(a0 + 0x2c);
        *a3 = *(s32 *)(a0 + 0x30);
        *t0 = *(s32 *)(a0 + 0x3c);
        return;
    }
    v0 = *(s32 *)(a0 + 0x3c);
    t2 = v0 - *(s32 *)(a0 + 0x38);
    a0_val = *(s32 *)(a0 + 0x34);
    if ((v0 - a0_val) >= t2) {
        *a1 = *(u8 **)(a0 + 0x30) + a0_val;
        *a2 = t2;
        *a3 = 0;
        *t0 = 0;
        return;
    }
    *a1 = *(u8 **)(a0 + 0x30) + a0_val;
    *a2 = *(s32 *)(a0 + 0x3c) - *(s32 *)(a0 + 0x34);
    *a3 = *(s32 *)(a0 + 0x30);
    *t0 = t2 - (*(s32 *)(a0 + 0x3c) - *(s32 *)(a0 + 0x34));
}
