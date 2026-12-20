#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00419d20[];
extern void av1_fn_00354528(s32 self);
extern void av1_fn_0021d348(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00353d68(s32 a0, s32 a1);

void func_00354EC8(s32 a0, s32 a1) {
    s32 v = a0 + 0x68;
    *(s32 *)PS2_PTR(a0 + 0x64) = PS2_ADDR(av1_g_00419d20);
    av1_fn_00354528(a0);
    if (*(s32 *)PS2_PTR(v + 8) != 0) {
        s32 n = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(v + 8) + 4);
        s32 i;
        s32 h;
        for (i = 0; i < n; i++) {
            s32 o = i * 4;
            s32 e = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(v + 8)) + o);
            if (e != 0) av1_fn_0021d348(e);
        }
        h = *(s32 *)PS2_PTR(v + 8);
        if (h != 0) {
            if (*(s32 *)PS2_PTR(h) != 0) av1_fn_0021d2b8(*(s32 *)PS2_PTR(h));
            av1_fn_0021d2b8(h);
        }
        *(s32 *)PS2_PTR(v + 8) = 0;
    }
    av1_fn_00353d68(a0, a1);
}
