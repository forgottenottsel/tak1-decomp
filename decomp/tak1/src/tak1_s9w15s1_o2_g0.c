#include "ps2_types.h"

extern s32 av1_s9w15s1_fn_001c19a0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern s32 av1_s9w15s1_fn_002be8c8(s32 a0, s32 a1);
extern u32 av1_s9w15s1_fn_00253cc0(void);
extern u8 *av1_s9w15s1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern u8 *av1_s9w15s1_fn_0021cd30(u8 *arg0, s32 arg1, u32 arg2);
extern u8 *av1_s9w15s1_fn_00254738(u32 a0);
extern u8 av1_s9w15s1_g_00426390[];
extern u8 av1_s9w15s1_g_004442a8[];
extern void av1_s9w15s1_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w15s1_fn_00252ed8(u8 *a0);
extern void av1_s9w15s1_fn_002c3920(u8 *a0, s32 a1, s32 a2, u8 *a3, u8 *t0);
extern void av1_s9w15s1_fn_002c3a80(u8 *obj, s32 a1, s32 a2, u8 *a3, u8 *t0);

void av1_s9w15s1_001d5fa8(u8 *a0) {
    if ((s16)av1_s9w15s1_fn_002be8c8(*(s32 *)(*(u8 **)a0 + 0xa4), 1) == 0x100) {
        u8 *tmp;
        av1_s9w15s1_fn_001c19a0(*(u8 **)a0, 0x700, 1, 1, 1, 1);
        tmp = *(u8 **)(a0 + 0x9c);
        av1_s9w15s1_fn_002c3a80(av1_s9w15s1_g_004442a8, 0x2009f, 0, a0, *(u8 **)(tmp + 0x380));
        *(s32 *)(a0 + 0x144) = 2;
        av1_s9w15s1_fn_001be1d8(*(u8 **)a0, av1_s9w15s1_g_00426390, 1, 1);
    }
}
void av1_s9w15s1_001f57a8(u8 *a0) {
    u8 *p;

    if ((*(u32 *)(a0 + 0xdc) & 4) == 0) {
        return;
    }
    if ((*(u32 *)(a0 + 0xdc) & 0x200) != 0) {
        return;
    }
    *(u32 *)(*(u8 **)(*(u8 **)a0 + 0x4328) + 0x180) = *(u32 *)(a0 + 0xd8);
    *(u32 *)(a0 + 0xdc) |= 0x200;
    *(u8 *)(*(u8 **)(*(u8 **)a0 + 0x4328) + 0x567) = 1;
    av1_s9w15s1_fn_001c19a0(*(u8 **)a0, 0x1801, 1, 0, 0, 1);
    p = *(u8 **)(*(u8 **)a0 + 0x4328);
    av1_s9w15s1_fn_002c3920(av1_s9w15s1_g_004442a8, 0x2001b, 0, *(u8 **)a0, p != NULL ? p + 0x200 : NULL);
}
void av1_s9w15s1_001fc550(u8 *a0) {
    u8 *s0;
    u8 *a2;

    s0 = *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x12c) + 0x248) + 0xa4);
    if (*(u8 **)(s0 + 0x90) == NULL) {
        *(u8 **)(s0 + 0x90) = av1_s9w15s1_fn_00254738(av1_s9w15s1_fn_00253cc0());
    }
    a2 = *(u8 **)a0;
    if (*(s16 *)(*(u8 **)(*(u8 **)(a2 + 0xa4) + 0xf0) + 0xa) == 0x3702) {
        u8 *v0;
        av1_s9w15s1_fn_001c19a0(a2, 0x3701, 1, 0, 0, 1);
        v0 = *(u8 **)(s0 + 0x90);
        if (v0 != NULL) {
            *(s32 *)(v0 + 0x24) = 0;
            av1_s9w15s1_fn_00252ed8(v0);
        }
        av1_s9w15s1_fn_002c3a80(av1_s9w15s1_g_004442a8, 0x2000d, 0, *(u8 **)a0, *(u8 **)(*(u8 **)(a0 + 0x12c) + 0x248));
    }
}
void av1_s9w15s1_002597e8(u8 *a0, u16 a1, u16 a2, s32 a3, s32 t0, s32 t1) {
    u32 idx;
    u32 cap;
    u8 *entry;

    idx = *(u32 *)(a0 + 0x18);
    cap = *(u32 *)(a0 + 0x1c);
    *(u32 *)(a0 + 0x18) = idx + 1;
    if (idx >= cap) {
        if (*(u8 **)(a0 + 0x2c) == NULL) {
            *(u8 **)(a0 + 0x2c) = av1_s9w15s1_fn_0021ca78(0x3c0, 0x10, 0);
            *(u32 *)(a0 + 0x1c) = 0x28;
        } else {
            *(u32 *)(a0 + 0x1c) = cap + 10;
            *(u8 **)(a0 + 0x2c) = av1_s9w15s1_fn_0021cd30(*(u8 **)(a0 + 0x2c), (s32)(cap + 10) * 0x18, 0x10);
        }
    }
    entry = *(u8 **)(a0 + 0x2c) + idx * 0x18;
    *(s32 *)(entry + 0x0) = t0;
    *(s32 *)(entry + 0x4) = a3;
    *(s32 *)(entry + 0x8) = a3 * *(s32 *)(a0 + 0x14);
    *(s32 *)(entry + 0xc) = t1;
    *(u32 *)(entry + 0x10) = a1;
    *(u32 *)(entry + 0x14) = a2;
}
