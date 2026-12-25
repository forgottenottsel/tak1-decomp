#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00434934[];
extern s64 av1_fn_002ad0e8(void);
extern u8 av1_fn_002ad0b0(void);
extern void av1_fn_002aced8(s32 a0, s32 a1);
extern void av1_fn_0034df28(s32 a0, f32 f12);
extern s32 av1_gp_0042b988;
extern u8 av1_g_00422018[];
extern s32 av1_gp_00421628;
extern void av1_fn_00123920(s32 a0, const char *a1, s32 a2);
extern u8 av1_g_0043f9a0[];
extern s32 av1_g_0042a8fc;

typedef struct {
    u8 pad00[0x28];
    f32 value; /* 0x28 */
} Unit_138808;
#define UNIT(p) ((Unit_138808 *)(void *)(p))

void func_00138808(s32 a0, s32 a1, s32 a2) {
    u8 *t;
    u32 i;
    switch (a1) {
    case 0x2f:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 4;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x30:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 5;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x31:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 6;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x32:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 7;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x33:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 8;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x34:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 9;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    case 0x35:
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x24) = 10;
        av1_g_00434934[0] = a1;
        *(u8 *)PS2_PTR(a0 + 0x38f9) = 1;
        break;
    default:
        if (a1 != -1) av1_g_00434934[0] = a1;
        break;
    }
    if (a2 == -1) {
        if (*(u8 *)PS2_PTR(a0 + 0x38f9) == 0) *(u8 *)PS2_PTR(a0 + 0x38f8) = 1;
        *(u8 *)PS2_PTR(a0 + 0x28) = 1;
    } else {
        if (av1_fn_002ad0e8() == 0 && av1_fn_002ad0b0() == 0) {
            av1_fn_002aced8(a2, 0);
            av1_fn_0034df28(av1_gp_0042b988, 1.0f);
        }
        *(u8 *)PS2_PTR(a0 + 0x34) = 1;
        av1_fn_00123920(av1_gp_00421628 + 0x104, (const char *)av1_g_00422018, a2);
        t = av1_g_0043f9a0;
        switch (*(s32 *)(t + 0x3c)) {
        case 0:
            *(f32 *)(t + 0x28) = 0.017f;
            break;
        case 1: {
            s32 n = *(s32 *)(t + 0x40);
            s32 k;
            if (n > 0) {
                k = 0;
                while (1) {
                    UNIT(t)->value += UNIT(t)->value;
                    k++;
                    if (k >= n) break;
                }
            }
            break;
        }
        case 2: {
            s32 n = *(s32 *)(t + 0x40);
            if (n > 0) {
                f32 h = 0.5f;
                f32 f = *(f32 *)(t + 0x28);
                do f *= h; while (--n);
                *(f32 *)(t + 0x28) = f;
            }
            break;
        }
        }
        *(s32 *)(t + 0x3c) = 0;
        *(f32 *)(t + 0x28) = 0.0f;
        *(s32 *)PS2_PTR(a0 + 0x274) = 0;
        *(s32 *)PS2_PTR(a0 + 0x26c) = 0;
    }
    for (i = 0; i < *(u32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x10); i++) {
        s32 o = av1_g_0042a8fc;
        s32 r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o) + 0x2c))(o + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(o) + 0x28), i);
        s32 vt = *(s32 *)PS2_PTR(r + 0x70);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x44))(r + *(s16 *)PS2_PTR(vt + 0x40), 1);
    }
}
