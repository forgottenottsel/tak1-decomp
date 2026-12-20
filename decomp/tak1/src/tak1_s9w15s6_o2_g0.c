#include "ps2_types.h"

extern u8 *av1_s9w15s6_fn_0021d208(s32 a0);
extern u8 av1_s9w15s6_g_00426270[];
extern u8 av1_s9w15s6_g_00426280[];
extern u8 av1_s9w15s6_g_00426290[];
extern void av1_s9w15s6_fn_00100f40(u8 *a0);
extern void av1_s9w15s6_fn_0021d348(void *a0);
extern void av1_s9w15s6_fn_00288208(u8 *a0, u8 *a1, f32 f12, f32 f13, s32 a2);
extern void av1_s9w15s6_fn_002a2f48(u8 *a0, u8 *a1, f32 f12, f32 f13, s32 a2, s32 a3, s32 t0, s32 t1, f32 f14, f32 f15, s32 t2, s32 t3, s32 s0);

void av1_s9w15s6_001d28a0(u8 *a0) {
    f32 v;

    *(f32 *)(a0 + 0xffc) = 0.0f;
    v = *(f32 *)(a0 + 0xffc);
    if (*(f32 *)(a0 + 0x100c) < v) {
        *(f32 *)(a0 + 0x100c) = v;
    }
    if (*(u8 *)(a0 + 0xf5a) != 0) {
        av1_s9w15s6_fn_00288208(av1_s9w15s6_g_00426270, *(u8 **)a0, 1.0f, v, 0);
    } else {
        av1_s9w15s6_fn_00288208(av1_s9w15s6_g_00426280, *(u8 **)a0, 1.0f, v, 0);
        av1_s9w15s6_fn_002a2f48(av1_s9w15s6_g_00426290, *(u8 **)a0 + 0x40, v, 1.0f, 0, 0, 0, 0, 1.0f, 1.0f, 0, -1, 0);
    }
    av1_s9w15s6_fn_00100f40(a0 + 0x1050);
}
void av1_s9w15s6_001fe1e8(u8 *a0, s32 a1) {
    size_t off;
    s32 n;

    if (*(void **)(a0 + 0x2c) != NULL) {
        av1_s9w15s6_fn_0021d348(*(void **)(a0 + 0x2c));
    }
    *(u8 **)(a0 + 0x2c) = av1_s9w15s6_fn_0021d208(a1 * 0x28);
    if (a1 > 0) {
        off = 0;
        n = a1;
        do {
            n--;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x00) = 5.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x04) = 1.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x08) = 6.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x0c) = 0.05f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x10) = 1.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x14) = 5.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x18) = 1.0f;
            *(f32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x1c) = 1.0f;
            *(s32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x20) = 0;
            *(s32 *)(off + (size_t)*(u8 **)(a0 + 0x2c) + 0x24) = 0;
            off += 0x28;
        } while (n != 0);
    }
}
