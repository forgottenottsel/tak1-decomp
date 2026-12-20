#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c1fc8(s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

void func_001E2EC8(s32 a0) {
    switch (W(W(W(a0, 0), 0x3e48), 0x334)) {
    case 7:
        *(u8 *)PS2_PTR(a0 + 0x198) = 0;
        W(a0, 0x19c) = 0;
        break;
    case 9:
        av1_fn_001c1fc8(W(a0, 0), 0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }
}
