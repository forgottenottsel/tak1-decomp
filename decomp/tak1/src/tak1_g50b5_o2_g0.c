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

extern s32 av1_fn_001c19a0(u8 *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern s32 av1_fn_0028b240(u8 *a0);
extern s32 av1_fn_002be8c8(u8 *a0, s32 a1);
extern u8 av1_g_004442a8[];
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_0028e3b0(u8 *obj);
extern void av1_fn_002ae948(u8 *a0, s32 a1);
extern void av1_fn_002c3920(u8 *a0, s32 a1, s32 a2, u8 *a3, u8 *a4);

void av1_g50_0012e918(u8 *a0, s32 a1, s32 a2, s32 a3) {
    u8 *sub = 0;
    switch (a1) {
    case 0: sub = a0 + 0x8c0; break;
    case 1: sub = a0 + 0xa70; break;
    case 2: sub = a0 + 0xc20; break;
    }
    if (sub != 0) {
        s16 *slot = (s16 *)(*(u8 **)(sub + 0x1a0) + 0x10);
        u8 *vt = *(u8 **)(a0 + 0x1a0);
        u8 *self2 = sub + slot[0];
        s32 res = (*(s32 (**)(u8 *))(vt + 0x344))(a0 + *(s16 *)(vt + 0x340));
        (*(void (**)(u8 *, s32, s32, s32, s32, s32))(slot + 2))(
            self2, res, a2, 0, 1, 1);
    }
    {
        u8 *vt = *(u8 **)(a0 + 0x1a0);
        (*(void (**)(u8 *, s32, s32))(vt + 0x354))(a0 + *(s16 *)(vt + 0x350), a1, a3);
    }
}
void av1_g50_001d9518(u8 *a0) {
    u8 *q = *(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380);
    if (q != 0) {
        if (*(s32 *)(q + 0x268) == 0xc) {
            s16 id = (s16)av1_fn_002be8c8(*(u8 **)(*(u8 **)a0 + 0xa4), 0);
            if ((s16)(id & (s16)0xff00) != 0x2d00) {
                u8 *q2;
                *(f32 *)(a0 + 0x11c) = 0.4f;
                av1_fn_001c19a0(*(u8 **)a0, 0x2d00, 1, 1, 0, 1);
                *(u8 *)(a0 + 0x124) = 1;
                q2 = *(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380);
                av1_fn_002c3920(av1_g_004442a8, 0x20087, 0, a0, q2 ? q2 + 0x200 : 0);
            }
        } else {
            av1_fn_002c3920(av1_g_004442a8, 0x20087, 0, a0, q + 0x200);
        }
    }
}
void av1_g50_00297538(u8 *a0, s32 a1) {
    s32 i;
    for (i = 0; i < *(s32 *)(a0 + 4); i++) {
        u8 *obj;
        av1_fn_002ae948(*(u8 **)(a0 + 0xc) + i * 0xb0, 0);
        av1_fn_0028b240(OPENTAK_I2P(u8 *, (i * 0xb0 + *(s32 *)(a0 + 0xc))));
        av1_fn_0028e3b0(OPENTAK_I2P(u8 *, (i * 0xb0 + *(s32 *)(a0 + 0xc))));
        av1_fn_0021d2b8(*(void **)(*(u8 **)(a0 + 0xc) + i * 0xb0 + 0x94));
        obj = *(u8 **)(*(u8 **)(a0 + 0xc) + i * 0xb0 + 0x78);
        if (obj != 0) {
            u8 *vt = *(u8 **)obj;
            (*(void (**)(u8 *, s32))(vt + 0xc))(obj + *(s16 *)(vt + 8), 3);
        }
    }
    if (*(void **)(a0 + 0xc) != 0) {
        av1_fn_0021d348(*(void **)(a0 + 0xc));
    }
    if (a1 & 1) {
        av1_fn_0021d2b8(a0);
    }
}
