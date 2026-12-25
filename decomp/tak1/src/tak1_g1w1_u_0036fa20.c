#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
struct E { s32 fn; s32 arg; };
struct T { u8 pad[0xc]; struct E e[1]; };
s32 func_0036FA20(u8 *a0, s32 *a1) {
    s32 r = 0;
    if (a0 != 0) {
        struct T *t = *(struct T **)(a0 + 0x40);
        if (t != 0 && t->e[*a1].fn != 0) {
            r = PS2_CALLFN(s32, (void *, s32 *, s32), t->e[*a1].fn)(a0, a1, t->e[*a1].arg);
        }
    }
    return r;
}
