#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00268f78(s32, s32);
extern s32 av1_fn_00363138(void *, s32, s32);
extern s32 av1_fn_00363668(void *);
extern s32 av1_fn_003636d8(void *);
extern s32 av1_fn_003811d0(s32, s32);
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00441408[];
extern void av1_fn_002b2e78(void);
extern void av1_fn_002b33d0(void);
extern void av1_fn_00363638(void *, s32);
extern void av1_fn_00363670(void *);
extern void av1_fn_00380e38(s32, s32, s32);
extern void av1_fn_0038131c(s32, s32);

void func_0020C658(s32 a0, s32 a1, f32 f12, f32 f13) {
    s32 t;
    if (f12 == 0.0f || f13 == 0.0f) a1 = 0;
    *(f32 *)PS2_PTR(a0 + 8) = f13;
    t = (u32)(a1 - 4) < 2;
    *(s32 *)PS2_PTR(a0 + 0) = a1;
    *(f32 *)PS2_PTR(a0 + 4) = f12;
    if (t) av1_fn_00268f78(a0 + 12, 128);
}
void func_002B16C0(void) {
    s32 i;
    s32 g;
g = PS2_ADDR(av1_g_00441408); av1_fn_002b2e78(); *(s32 *)PS2_PTR(g + 44) = 0; *(s32 *)PS2_PTR(g + 40) = 0; av1_fn_00380e38(g + 244, 0, 80); av1_fn_002b33d0();
    for (i = 39; i >= 0; i--) { ((s32 *)PS2_PTR(g + 80))[i] = 0; } av1_g_00441408[240] = 0;
}
void func_002D6E30(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 g;
    *(s32 *)PS2_PTR(a0 + 16) = a1;
    *(s32 *)PS2_PTR(a0 + 28) = 0;
    *(s32 *)PS2_PTR(a0 + 32) = 0;
    *(s32 *)PS2_PTR(a0 + 24) = 0;
    *(s32 *)PS2_PTR(a0 + 20) = 0;
    if (a2 != 0) {
        av1_fn_0038131c(a0 + 36, a2);
    }
    *(s32 *)PS2_PTR(a0 + 164) = a3;
    g = PS2_ADDR(av1_g_0043f9a0);
    *(s32 *)PS2_PTR(g + 0) = 0;
    *(s32 *)PS2_PTR(g + 8) = 0;
    *(s32 *)PS2_PTR(g + 16) = 17;
    *(s32 *)PS2_PTR(g + 20) = 0;
    *(s32 *)PS2_PTR(g + 24) = 0;
    *(f32 *)PS2_PTR(g + 28) = 0.017f;
    *(s32 *)PS2_PTR(g + 32) = 0;
    *(s32 *)PS2_PTR(g + 36) = 0;
    *(f32 *)PS2_PTR(g + 40) = 0.017f;
    *(s32 *)PS2_PTR(g + 44) = 0;
    *(s32 *)PS2_PTR(g + 48) = 0;
    *(s32 *)PS2_PTR(g + 60) = 3;
}
void func_003340C8(s32 a0, s32 a1, s32 a2, s32 a3) {

s32 a3_1 = 0;
s32 v0 = 0;

(void)a3_1;
(void)v0;
(void)a0;
(void)a1;
(void)a2;
PS2_VU0_LQC2(vf5, 48, a0);
a3_1 = a3 << 4;
PS2_VU0_LQC2(vf4, 0, a0);
v0 = a2 + a3_1;
PS2_VU0_LQC2(vf3, 16, a0);
PS2_VU0_LQC2(vf2, 32, a0);
PS2_VU0_LQC2(vf1, 0, a1);
do {
PS2_VU0_ABC(mul, x, xyzw, vf4, vf1);
a1 = a1 + 16;
PS2_VU0_ABC(madd, y, xyzw, vf3, vf1);
PS2_VU0_ABC(madd, z, xyzw, vf2, vf1);
PS2_VU0_VBC(madd, w, xyzw, vf1, vf5, vf0);
PS2_VU0_SQC2(vf1, 0, a2);
a2 = a2 + 16;
PS2_VU0_LQC2(vf1, 0, a1);
} while (a2 != v0);
return;
}
s32 func_00363198(s32 a0, s32 a1, s32 a2) {
    u8 it[16];
    s32 e;
    s32 r;
    if (*(s32 *)PS2_PTR(a0 + 24) != 0) {
        if (a2 != 0) {
            for (av1_fn_00363138(it, a0, a1); !av1_fn_003636d8(it); av1_fn_00363670(it)) {
                e = av1_fn_00363668(it);
                r = 0;
                if (*(s32 *)PS2_PTR(e + 4) != 0) {
                    r = 1;
                    if (a2 != 0) {
                        r = av1_fn_003811d0(*(s32 *)PS2_PTR(e + 4), a2);
                    }
                }
                if (r == 0) {
                    av1_fn_00363638(it, 2);
                    return e;
                }
            }
            av1_fn_00363638(it, 2);
            return 0;
        } else {
            for (av1_fn_00363138(it, a0, a1); !av1_fn_003636d8(it); av1_fn_00363670(it)) {
                e = av1_fn_00363668(it);
                av1_fn_00363638(it, 2);
                return e;
            }
            av1_fn_00363638(it, 2);
        }
    }
    return 0;
}
