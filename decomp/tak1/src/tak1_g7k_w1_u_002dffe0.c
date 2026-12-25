#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_002DFFE0(void *a0) {
    u8 *p = (u8 *)a0;
    s32 s = *(s32 *)(p + 0x14);
    ps2_u128 sv, v1, v2;
    u8 *obj;

    PS2_VU0J_QMTC2(sv, s);
    v1 = PS2_LQ(p + 0x20);
    v2 = PS2_LQ(p + 0x30);
    PS2_VU0J_VBC(sub, x, xyzw, v1, v1, sv);
    PS2_VU0J_VBC(add, x, xyzw, v2, v2, sv);
    obj = *(u8 **)p;
    PS2_SQ(p + 0x20, v1);
    PS2_SQ(p + 0x30, v2);
    if (obj != 0) {
        u8 *vt = *(u8 **)(obj + 0x40);
        s16 off = *(s16 *)(vt + 0x38);
        void (*fn)(void *) = *(void (**)(void *))(vt + 0x3c);
        fn(obj + off);
    }
}
