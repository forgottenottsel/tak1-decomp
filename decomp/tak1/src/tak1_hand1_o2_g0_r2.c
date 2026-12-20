#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002b7f70(f32, s32);
extern s32 av1_fn_0010b550(s32);
extern s32 av1_fn_0010c970(s32, s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_002b54a0(s32, s32);
extern s32 av1_fn_002b5690(s32, s32);
extern s32 av1_fn_002df748(s32);
extern s32 av1_fn_00340318(s32, f32, f32);
extern s32 av1_fn_0036fce8(s32);
extern s32 av1_fn_0036fe48(s32, s32, s32, s32);
extern u8 av1_g_00414358[];
extern u8 av1_g_00420b60[];
extern u8 av1_g_00433e20[];
extern void av1_fn_0021d2b8(void);
extern void av1_fn_0021d348(s32);

void func_0010B5C8(s32 a0) {
    f32 k = *(f32 *)av1_g_00420b60;
    s32 saved;
    s32 st;
    s32 c7 = 7;
    s32 c8 = 8;
    for (;;) {
        saved = *(s32 *)PS2_PTR(a0 + 32);
        if (av1_fn_0010c970(a0, 1) == 0) {
            *(f32 *)PS2_PTR(a0 + 224) = k;
            return;
        }
        st = *(s32 *)PS2_PTR(a0 + 332);
        if (st == c7 || st == c8) {
            break;
        }
    }
    *(s32 *)PS2_PTR(a0 + 32) = saved;
    av1_fn_0010b550(a0);
}
s32 func_001BDD30(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    s32 vt = *(s32 *)PS2_PTR(a0 + 48);
    return PS2_CALLFN(s32, (s32, s32, s32, s32, s32, s32, s32, s32), *(s32 *)PS2_PTR(vt + 364))(
        a0 + *(s16 *)PS2_PTR(vt + 360), a1, *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a2)), a3, t0, t1, t2, t3);
}
s32 func_002E7860(s32 a0) {
    s32 n;
    s32 i;
    s32 p;
    if (av1_fn_002df748(a0) != 0) {
        n = *(s32 *)PS2_PTR(a0 + 8);
        p = av1_fn_0021d208(n * 144);
        i = n - 1;
        while (i != -1) {
            i--;
        }
        *(s32 *)PS2_PTR(a0 + 84) = p;
        if (p == 0) {
            if (*(s32 *)PS2_PTR(a0 + 12) != 0) {
                av1_fn_0021d348(*(s32 *)PS2_PTR(a0 + 12));
            }
            *(s32 *)PS2_PTR(a0 + 12) = 0;
            return 0;
        }
    }
    return 1;
}
s32 func_0036FE00(s32 a0, s32 a1, s32 a2) {
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 64) + 372) == 3) {
        return av1_fn_0036fce8(a0);
    }
    return av1_fn_0036fe48(a0, a1, a2, a0);
}
