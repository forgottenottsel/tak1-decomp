#include "ps2_types.h"

extern f32 av1_fn_002c5f90(u8 *g, f32 a, f32 b);
extern s32 av1_fn_00258438(void *a0, s32 a1, void *a2, u32 a3);
extern s32 av1_fn_00258f30(void *a0, void *a1, u32 a2);
extern s32 av1_fn_002c5ee0(u8 *a0, u8 *a1, u8 *a2);
extern u8 *av1_g_004290bc;
extern u8 av1_g_0042cda0[8];
extern u8 av1_g_0042cda8[8];
extern u8 av1_g_0042cdf0[8];
extern u8 av1_g_0045f5d0[];
extern void av1_fn_00258550(void *a0, s32 a1, s32 a2, f32 f12);

s32 func_0018E1C0(s32 *a0, s32 a1, u8 *a2, u8 *a3) {
    s32 tries = 0;
    s32 val;
    s32 i;
    s32 found;

    do {
        found = 0;
        val = av1_fn_002c5ee0(av1_g_0042cdf0, a2, a3);
        for (i = 0; i < a1; i++) {
            if (val == a0[i]) {
                found = 1;
                break;
            }
        }
        tries++;
    } while (found && tries < 20);

    for (i = a1 - 1; i > 0; i--) {
        a0[i] = a0[i - 1];
    }
    a0[0] = val;
    return val;
}
void func_002736A0(u8 *a0, s32 a1, s32 a2, f32 f12) {
    s32 count;
    s32 handle;

    if (av1_g_004290bc[0x28] == 0) {
        return;
    }
    count = *(s32 *)(a0 + 0x68);
    if (count < 2) {
        return;
    }
    handle = *(s32 *)(a0 + 0x6c);
    if (handle == -1) {
        *(s32 *)(a0 + 0x6c) = av1_fn_00258f30(a0 + 0x4c, av1_g_0045f5d0, (u16)(count * 2));
    } else {
        *(s32 *)(a0 + 0x6c) = av1_fn_00258438(a0 + 0x4c, handle, av1_g_0045f5d0, (u16)(count * 2));
    }
    av1_fn_00258550(a0 + 0x4c, a1, a2, f12);
}
f32 func_002A7B08(s32 a0, f32 f12)
{
    if (a0 != 0) {
        f32 r = av1_fn_002c5f90(av1_g_0042cda0, -1.0f, 1.0f);
        if (a0 == 0xff) {
            f12 = f12 * r;
        } else if (f12 >= 0.0f) {
            f12 = f12 + ((f12 * 0.01f) * (f32)a0) * r;
            if (f12 <= 0.0f) {
                f12 = 0.001f;
            }
        } else {
            f12 = f12 + ((f12 * 0.01f) * (f32)a0) * r;
            if (f12 >= 0.0f) {
                f12 = -0.001f;
            }
        }
    }
    return f12;
}
f32 func_002B7F70(s32 a0, f32 f12)
{
    if (a0 != 0) {
        f32 r = av1_fn_002c5f90(av1_g_0042cda8, -1.0f, 1.0f);
        if (a0 == 0xff) {
            f12 = f12 * r;
        } else if (f12 >= 0.0f) {
            f12 = f12 + ((f12 * 0.01f) * (f32)a0) * r;
            if (f12 <= 0.0f) {
                f12 = 0.001f;
            }
        } else {
            f12 = f12 + ((f12 * 0.01f) * (f32)a0) * r;
            if (f12 >= 0.0f) {
                f12 = -0.001f;
            }
        }
    }
    return f12;
}
