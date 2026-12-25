#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002269d0(void *a0, void *a1, void *a2, s32 a3);

void func_00228E10(void *a0, s32 a1) {
    u8 *p = (u8 *)a0;
    ps2_u128 v;
    switch (*(s32 *)(p + 0x10)) {
    case 0: {
        ps2_u128 a = PS2_LQ(p + 0x20);
        ps2_u128 b = PS2_LQ(p + 0x30);
        PS2_VU0J_V3(add, xyzw, b, a, b);
        *(volatile ps2_u128 *)&v = a;
        v = b;
        break;
    }
    case 1:
        v = PS2_LQ(p + 0x40);
        break;
    }
    av1_fn_002269d0(p + 0x20, &v, p + 0x50, a1);
}
