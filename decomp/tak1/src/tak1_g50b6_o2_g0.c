#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern s32 av1_fn_002aea88(u8 *a0, u8 *a1);
extern s32 av1_g_00440f30[];
extern u8 *av1_fn_002ae118(u8 *a0);
extern void av1_fn_002aceb0(void);
extern void av1_fn_002ae3e8(u8 *a0, u8 *a1, s32 a2);
extern void av1_fn_002ae948(u8 *a0, u8 *a1);

void av1_g50_002aeb28(u8 *a0, u8 *a1) {
    if (a1 != 0) {
        u8 *obj = av1_fn_002ae118(a1);
        if (obj != 0 && *(s32 *)(obj + 0x8d4) != 0 && av1_fn_002aea88(a0, a1) != 0) {
            av1_fn_002ae948(a0, a1);
            av1_fn_002ae3e8(a0, a1, 0);
        }
    } else {
        u8 *n;
        for (n = OPENTAK_I2P(u8 *, av1_g_00440f30[4]); n != 0; n = *(u8 **)n) {
            u8 *p = *(u8 **)(n + 0x8d0);
            if (p != 0) {
                *(u32 *)(p + 0x14) &= ~0x10000000u;
            }
        }
        for (n = OPENTAK_I2P(u8 *, av1_g_00440f30[4]); n != 0; n = *(u8 **)n) {
            u8 *p = *(u8 **)(n + 0x8d0);
            if (p != 0 && ((*(s32 *)(p + 0x14) >> 0x1c) & 1) == 0) {
                av1_g50_002aeb28(a0, *(u8 **)(n + 4));
                *(u32 *)(*(u8 **)(n + 0x8d0) + 0x14) |= 0x10000000u;
            }
        }
    }
}
s32 av1_g50_0034c5d0(u8 **a0, u32 *a1) {
    if (a1[0] != 0x534d4f44) {
        return 0;
    }
    if (a1[1] != 0x1004) {
        return 0;
    }
    if ((*(s32 (**)(u8 *, u32 *, u32))(a0[3] + 0xc))((u8 *)a0 + *(s16 *)(a0[3] + 8), a1, a1[8]) == 0) {
        return 0;
    }
    {
        s32 i;
        for (i = 0; i < *(s32 *)(a0[2] + 8); i++) {
            s32 off = i * 0x10;
            u8 *vt;
            u32 *entry;
            av1_fn_002aceb0();
            vt = *(u8 **)(a0[0] + 0x20);
            entry = OPENTAK_I2P(u32 *, (off + *(s32 *)(a0[2] + 0x14)));
            {
                u8 *arg2 = (u8 *)a1 + *(s32 *)(a0[2] + 0x20) + entry[0];
                u32 arg3 = entry[1];
                *OPENTAK_I2P(u32 *, (off + *(s32 *)(a0[2] + 0x14) + 0xc)) =
                    (*(u32 (**)(u8 *, u8 **, u8 *, u32))(vt + 0x94))(
                        a0[0] + *(s16 *)(vt + 0x90), a0, arg2, arg3);
            }
        }
    }
    return 1;
}
