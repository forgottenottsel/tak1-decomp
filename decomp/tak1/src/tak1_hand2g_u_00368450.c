#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00368720[];
extern s32 av1_fn_003689f8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern void av1_fn_0021d2b8(s32 a0);

s32 func_00368450(s32 a0, s32 a1) {
    s32 n;
    s32 l;
    if (*(s32 *)PS2_PTR(a0) == 0) return 0;
    n = *(s32 *)PS2_PTR(a0 + 4);
    l = a0 + 4;
    if (n == 0) return 0;
    *(s32 *)PS2_PTR(l) = *(s32 *)PS2_PTR(n + 0x88);
    if (*(s32 *)PS2_PTR(l + 4) == n) {
        *(s32 *)PS2_PTR(l + 4) = *(s32 *)PS2_PTR(n + 0x84);
    } else {
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(n + 0x88) + 0x84) = *(s32 *)PS2_PTR(n + 0x84);
    }
    *(s32 *)PS2_PTR(n + 0x84) = 0;
    *(s32 *)PS2_PTR(n + 0x88) = 0;
    *(s32 *)PS2_PTR(l + 0xc) = *(s32 *)PS2_PTR(l + 0xc) - 1;
    if (*(u8 *)PS2_PTR(n + 0x80) != 0) {
        av1_fn_003689f8(*(s32 *)PS2_PTR(a0), n, a1, PS2_ADDR(av1_g_00368720), a0);
    } else {
        av1_fn_003689f8(*(s32 *)PS2_PTR(a0), n, a1, 0, 0);
    }
    av1_fn_0021d2b8(n);
    return *(s32 *)PS2_PTR(a0 + 4) != 0;
}
