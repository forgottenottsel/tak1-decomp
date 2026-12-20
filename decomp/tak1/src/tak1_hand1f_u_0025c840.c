#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428b10;

s32 func_0025C840(u16 i) {
    u64 k = *(u64 *)PS2_PTR((i << 7) + av1_gp_00428b10 + 0x20) & 0x3c000000;
    switch (k) {
    case 0x00000000: return 0x1;
    case 0x04000000: return 0x2;
    case 0x08000000: return 0x4;
    case 0x0c000000: return 0x8;
    case 0x10000000: return 0x10;
    case 0x14000000: return 0x20;
    case 0x18000000: return 0x40;
    case 0x1c000000: return 0x80;
    case 0x20000000: return 0x100;
    case 0x24000000: return 0x200;
    case 0x28000000: return 0x400;
    case 0x2c000000: return 0x800;
    case 0x30000000: return 0x1000;
    }
    return 0;
}
