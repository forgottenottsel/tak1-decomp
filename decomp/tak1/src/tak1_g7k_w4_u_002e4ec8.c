#include "ps2_types.h"

extern u8 av1_g_004140c0[];
extern void av1_fn_002df3e8(u8 *a0, s32 a1);

typedef void (*Cb2E4EC8)(void *ctx, u8 *self);

void func_002E4EC8(u8 *a0, s32 a1) {
    Cb2E4EC8 cb;

    *(u8 **)(a0 + 0x18) = av1_g_004140c0;
    cb = *(Cb2E4EC8 *)(a0 + 0x4c);
    if (cb != 0) {
        cb(*(void **)(a0 + 0x50), a0);
    }

    if (*(u8 **)(a0 + 0x58) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x58) + 0x1dc) + 0x5c) = *(u8 **)(a0 + 0x5c);
    } else if (*(u8 **)(a0 + 0x54) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x54) + 0x1dc) + 0x60) = *(u8 **)(a0 + 0x5c);
    }
    if (*(u8 **)(a0 + 0x5c) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x5c) + 0x1dc) + 0x58) = *(u8 **)(a0 + 0x58);
    }
    while (*(u8 **)(a0 + 0x60) != 0) {
        u8 *child = *(u8 **)(*(u8 **)(a0 + 0x60) + 0x1dc);
        *(u8 **)(a0 + 0x60) = *(u8 **)(child + 0x5c);
        *(u8 **)(child + 0x58) = 0;
        *(u8 **)(child + 0x5c) = 0;
        *(u8 **)(child + 0x54) = 0;
    }

    if (*(u8 **)(a0 + 0x20) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x20) + 0x1dc) + 0x24) = *(u8 **)(a0 + 0x24);
    } else if (*(u8 **)(a0 + 0x1c) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x1c) + 0x1dc) + 0x28) = *(u8 **)(a0 + 0x24);
    }
    if (*(u8 **)(a0 + 0x24) != 0) {
        *(u8 **)(*(u8 **)(*(u8 **)(a0 + 0x24) + 0x1dc) + 0x20) = *(u8 **)(a0 + 0x20);
    }
    while (*(u8 **)(a0 + 0x28) != 0) {
        u8 *cur = *(u8 **)(a0 + 0x28);
        u8 *vt = *(u8 **)(cur + 0x30);
        u8 *child;
        (*(void (**)(u8 *, u8 *))(vt + 0x15c))(cur + *(s16 *)(vt + 0x158), *(u8 **)(a0 + 0x1c));
        child = *(u8 **)(*(u8 **)(a0 + 0x28) + 0x1dc);
        *(u8 **)(a0 + 0x28) = *(u8 **)(child + 0x24);
        *(u8 **)(child + 0x20) = 0;
        *(u8 **)(child + 0x24) = 0;
        *(u8 **)(child + 0x1c) = 0;
    }

    av1_fn_002df3e8(a0, a1);
}
