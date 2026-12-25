#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;

static __inline__ void PUSH(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    n = av1_gp_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_gp_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_gp_00428ad0 = n;
}

void func_00255880(void) {
    u8 *h = av1_g_003e58b0;
    PUSH(*(u64 *)(h + 0x18), 0x42);
    PUSH(*(u64 *)(h + 0x40), 0x46);
    PUSH(*(u64 *)(h + 0x48), 0x44);
    PUSH(*(u64 *)(h + 0x58), 0x45);
    PUSH(*(u64 *)(h + 0x08), 0x4c);
    PUSH(*(u64 *)(h + 0x38), 0x1a);
    PUSH(*(u64 *)(h + 0x30), 0x40);
    PUSH(*(u64 *)(h + 0x00), 0x47);
    PUSH(*(u64 *)(h + 0x20), 0x3b);
    PUSH(*(u64 *)(h + 0x28), 0x18);
    PUSH(*(u64 *)(h + 0x10), 0x4e);
    av1_fn_003949b0();
}
