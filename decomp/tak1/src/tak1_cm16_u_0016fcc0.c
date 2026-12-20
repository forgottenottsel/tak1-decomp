#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c820[2];
extern s32 av1_gp_0042ad84;
extern s32 av1_g_0042ad84;
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00423ed0[];
extern s32 av1_fn_002be098(void);
extern s32 av1_fn_00385390(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002eff90(s32 a0);

static __inline__ void ap(s32 o, f32 t, f32 r) {
    f32 v = *(f32 *)PS2_PTR(o + 0x8c);
    if (t < v) {
        v -= r;
        *(f32 *)PS2_PTR(o + 0x8c) = v;
        if (v < t) *(f32 *)PS2_PTR(o + 0x8c) = t;
    } else if (v < t) {
        v += r;
        *(f32 *)PS2_PTR(o + 0x8c) = v;
        if (t < v) *(f32 *)PS2_PTR(o + 0x8c) = t;
    }
}

void func_0016FCC0(void) {
    s32 z = av1_fn_002be098() != 0;
    s32 m = av1_g_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x2c);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        u8 *rt = av1_g_0043f9a0;
        s32 obj = *(s32 *)PS2_PTR(n);
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x2c);
        if ((*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && av1_fn_00385390(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x94) + 0x20,
                               PS2_ADDR(av1_g_00423ed0), 8) == 0) {
            if (z == 0) {
                ap(*(s32 *)PS2_PTR(obj + 0xa4), 0.0f, *(f32 *)(rt + 0x1c));
                if (*(f32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x8c) == 0.0f) {
                    s32 vt;
                    av1_fn_002eff90(obj);
                    vt = *(s32 *)PS2_PTR(obj + 0x30);
                    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x64))(obj + *(s16 *)PS2_PTR(vt + 0x60), 1);
                }
            } else {
                ap(*(s32 *)PS2_PTR(obj + 0xa4), 1.0f, *(f32 *)(rt + 0x1c));
                if (*(f32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x8c) == 1.0f) {
                    s32 vt = *(s32 *)PS2_PTR(obj + 0x30);
                    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x64))(obj + *(s16 *)PS2_PTR(vt + 0x60), 0);
                }
            }
        }
    }
}
