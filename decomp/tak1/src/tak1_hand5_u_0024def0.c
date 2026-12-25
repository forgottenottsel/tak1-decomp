#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002533e0(void);
extern u8 av1_gp_00428a00;
extern void av1_fn_0024ef98(void);
extern u8 av1_g_00428040;
extern u8 av1_g_003e5700[];
extern void av1_fn_00222528(void);
extern void av1_fn_00377660(s32 a0, s32 a1);
extern void av1_fn_003776a8(s32 a0, s32 a1);
extern s32 av1_g_00428ad0;
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);
extern s32 av1_g_00428ad4;

static __inline__ void PUSH(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    n = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_g_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_g_00428ad0 = n;
}

static __inline__ void put(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    pk = (i << 4) + av1_g_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_g_00428ad0 = i + 1;
}

s32 func_0024DEF0(void) {
    u8 *g;
    u8 *h;
    u64 k;
    av1_fn_002533e0();
    if (av1_gp_00428a00) {
        av1_fn_0024ef98();
        av1_gp_00428a00 = 0;
    }
    g = av1_g_003e5700;
    (*(s32 *)(g + 0x3c))++;
    if (av1_g_00428040 == 0) av1_fn_00222528();
    av1_fn_00377660(*(s32 *)g, *(s32 *)(g + 4));
    av1_fn_003776a8(*(s32 *)g, *(s32 *)(g + 4));
    h = av1_g_003e58b0;
    k = 0x6071243571603524UL;
    *(u64 *)(h + 0x48) = k;
    PUSH(k, 0x44);
    PUSH(*(u64 *)(h + 0x58), 0x45);
    put(0, 0x22);
    PUSH(*(u64 *)(h + 0x38), 0x1a);
    PUSH(*(u64 *)(h + 0x40), 0x46);
    PUSH(*(u64 *)(h + 0x20), 0x3b);
    put(0xffffffff00000000UL, 0x62);
    return 1;
}
