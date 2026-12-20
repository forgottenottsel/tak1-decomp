#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428b10;

void func_0025CC80(u32 h, s32 mode) {
    s32 p;
    u64 v;
    u64 t;
    h &= 0xffff;
    if (h == 0) return;
    p = (h << 7) + av1_gp_00428b10;
    v = *(u64 *)PS2_PTR(p + 0x30) & ~(u64)0x1e0;
    *(u64 *)PS2_PTR(p + 0x30) = v;
    if (mode == 1) {
        t = v | 0x20;
        t |= 0x40;
        *(u64 *)PS2_PTR(p + 0x30) = t;
        return;
    }
    if ((u32)(mode - 2) >= 4) return;
    switch (mode) {
    case 2: *(u64 *)PS2_PTR(p + 0x30) = v | 0x80; break;
    case 3: *(u64 *)PS2_PTR(p + 0x30) = v | 0xc0; break;
    case 4: t = v | 0x20; t |= 0x100; *(u64 *)PS2_PTR(p + 0x30) = t; break;
    case 5: t = v | 0x20; t |= 0x140; *(u64 *)PS2_PTR(p + 0x30) = t; break;
    }
}
