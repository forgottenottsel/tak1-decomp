#include "ps2_vu0_mmi.h"

extern u8 av1_g_0043f9a0[];

void func_002DF110(s32 a0) {
    s32 n;
    s32 obj;
    s32 vt;
    s32 g;
    f32 total;
    f32 step;
    f32 used;
    f32 d;
    n = *(s32 *)PS2_PTR(a0);
    if (n != 0) {
        g = PS2_ADDR(av1_g_0043f9a0);
        do {
            obj = *(s32 *)PS2_PTR(n);
            if (*(u8 *)PS2_PTR(obj + 180) != 0) {
                total = *(f32 *)PS2_PTR(g + 28);
                step = *(f32 *)PS2_PTR(obj + 160);
                used = 0.0f;
                do {
                    d = total - used;
                    if (step < d) {
                        d = step;
                    }
                    vt = *(s32 *)PS2_PTR(obj + 48);
                    used += step;
                    PS2_CALLFN(void, (s32, f32), *(s32 *)PS2_PTR(vt + 132))(obj + *(s16 *)PS2_PTR(vt + 128), d);
                } while (used < total);
            }
            n = *(s32 *)PS2_PTR(n + 20);
        } while (n != 0);
    }
}
