#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ s32 elem_002888a0(s32 list, s32 i) {
    if (list != 0 && i >= 0 && i < *(s32 *)PS2_PTR(list + 36)) {
        return *(s32 *)PS2_PTR(list + 44) + i * 48;
    }
    return 0;
}

s32 func_002888A0(s32 a0, s32 a1, s32 a2) {
    s32 obj;
    s32 i;
    s32 e;
    obj = *(s32 *)PS2_PTR(a0 + 2052);
    if (obj == 0) {
        return 0;
    }
    i = *(s32 *)PS2_PTR(a0 + 2056);
    *(s32 *)PS2_PTR(a0 + 2056) = i + 1;
    e = elem_002888a0(*(s32 *)PS2_PTR(obj + 160), i);
    if (e == 0) {
        return 0;
    }
    *(ps2_u128 *)PS2_PTR(a1) = *(ps2_u128 *)PS2_PTR(e + 16);
    *(u8 *)PS2_PTR(a2) = *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(e) + 6);
    return 1;
}
