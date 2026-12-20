#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern u32 av1_arr_0042c8a0[];
extern u32 av1_g_0042c8a0;

static inline s32 obj_id(s32 o) {
    s32 id = -1;
    if (*(u8 *)PS2_PTR(o + 0x5e0)) id = *(s32 *)PS2_PTR(o + 0x5e4);
    return id;
}

s32 func_00153750(s32 a0, s32 a1) {
    s32 n;
    s32 o;
    s32 cnt = 0;
    u32 *tbl;
    (void)a0;
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x14);
    for (; n != 0;) {
        s32 g = av1_g_0042ad84;
        tbl = av1_arr_0042c8a0;
        o = *(s32 *)PS2_PTR(n);
        if (o != 0 && (*(u32 *)PS2_PTR(o) & tbl[1]) == av1_g_0042c8a0 && obj_id(o) == a1) cnt++;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x14);
    }
    return cnt;
}
