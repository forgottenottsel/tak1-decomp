#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G8 -fno-common).
 */

#if defined(__mips__)
typedef struct {
    u32 u;
    u8 pad[12];
} Av1S8GcG8LuiU32;

#define AV1_S8G8_LUI_U32(sym) (av1_s8gc_lui_##sym.u)
#define AV1_S8G8_DECL_LUI_U32(sym) extern Av1S8GcG8LuiU32 av1_s8gc_lui_##sym
#else
#define AV1_S8G8_LUI_U32(sym) (av1_s8gc_g_##sym)
#define AV1_S8G8_DECL_LUI_U32(sym) extern u32 av1_s8gc_g_##sym
#endif

#define AV1_S8G8_WR_S32(base, off, val) (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8G8_WR_U32(base, off, val) (*(u32 *)((u8 *)(base) + (off)) = (val))

extern u32 av1_s8gc_g_0042ad4c;
AV1_S8G8_DECL_LUI_U32(0042ad48);

extern s32 av1_s8gc_c_001524d8_ip(void *a0);

void av1_s8gc_001532d8(void *a0, u8 *a1) {
    s32 r = av1_s8gc_c_001524d8_ip(a1 + 0x224);
    u32 v;
    (void)a0;
    AV1_S8G8_WR_S32(a1, 0x268, r);
    switch (r) {
    case 9:
        v = AV1_S8G8_LUI_U32(0042ad48);
        break;
    case 14:
        v = av1_s8gc_g_0042ad4c;
        break;
    default:
        return;
    }
    AV1_S8G8_WR_U32(a1, 0x180, v);
}
