#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u16 av1_fn_0025ab70(void);
extern s32 av1_fn_0025ac50(s32, s32, s32);
extern u16 av1_gp_00428ac6;
extern u8 av1_g_0040f518[];
extern void av1_fn_003821d0(s32, s32, ...);
extern void av1_fn_002174f0(s32, ...);
extern void av1_fn_0025ac08(s32, s32);
extern void av1_fn_0025cd50(s32, s32);

s32 func_00253F80(s32 a0) {
    u8 buf[0x70];
    u16 id;
    s32 n;
    s32 i;
    id = av1_fn_0025ab70();
    if (av1_fn_0025ac50(id, 0, a0) == 0) {
        av1_fn_003821d0(PS2_ADDR(buf), PS2_ADDR(av1_g_0040f518), a0 + 0x28, av1_gp_00428ac6);
        av1_fn_002174f0(PS2_ADDR(buf));
        return av1_gp_00428ac6;
    }
    {
        s32 fl = *(s32 *)PS2_PTR(a0);
        av1_gp_00428ac6 = id;
        if (fl & 0x800) {
            av1_fn_0025ac08(id, 4);
        }
    }
    if (*(s32 *)PS2_PTR(a0) & 0x4000) {
        av1_fn_0025ac08(id, 8);
    }
    if (*(s32 *)PS2_PTR(a0) & 0x40) {
        av1_fn_0025ac08(id, 0x10);
    }
    i = 1;
    for (n = *(s32 *)PS2_PTR(a0 + 4); n != 0; n = *(s32 *)PS2_PTR(n + 4)) {
        av1_fn_0025ac50(id, i++, n);
    }
    if (*(u16 *)PS2_PTR(a0 + 8) != 0) {
        av1_fn_0025cd50(id, *(u16 *)PS2_PTR(a0 + 8));
    }
    return id;
}
