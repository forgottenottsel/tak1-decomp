#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_001c1950(ps2_u128 pos);
extern u8 av1_fn_001b9440(void *p);
extern s32 av1_gp_00421628;

static __inline__ s32 busy(u8 *w)
{
    return (*(s32 *)(w + 0x318) ^ 0x1a) == 0 || (*(s32 *)(w + 0x320) ^ 0x1a) == 0 || *(s32 *)(w + 0x150) != 0;
}

static __inline__ s32 notb(u8 x) { return x ^ 1; }
s32 func_00187CC8(u8 *self)
{
    if ((u8)busy((u8 *)PS2_PTR(*(s32 *)((u8 *)av1_fn_001c1950(*(ps2_u128 *)(self + 0x40)) + 0x3e48)))) {
        return 1;
    }
    if ((u8)notb(av1_fn_001b9440(av1_fn_001c1950(*(ps2_u128 *)(self + 0x40))))) {
        return 1;
    }
    return (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421628 + 0x51dc) + 0x2c) >> 11) & 1;
}
