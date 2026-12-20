#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern void av1_fn_00376438(void);

#define REG32(a) (*(volatile u32 *)PS2_PTR(a))

void func_0036F630(void) {
    av1_fn_00390218();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b000) &= 0xfffffeffU;
    REG32(0x1000b400) &= 0xfffffeffU;
    *(u32 *)PS2_PTR(0x1000f590) = REG32(0x1000f520) & 0xfffeffffU;
    av1_fn_00390260();
    REG32(0x1000b020) = 0;
    REG32(0x1000b420) = 0;
    av1_fn_00376438();
}
