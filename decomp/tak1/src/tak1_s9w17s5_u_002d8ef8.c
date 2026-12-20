#include "ps2_types.h"

extern s32 av1_s9w17s5_fn_0036de30(s32 arg0, s32 arg1, const char *arg2, s32 arg3);
extern s32 av1_s9w17s5_fn_0036dfa0(s32 a0);
extern s32 av1_s9w17s5_fn_0036e750(s32 arg0, s32 arg1, const char *arg2, s32 arg3);
extern s32 av1_s9w17s5_fn_0036e400(s32 a0, s32 *a1, s32 *a2);
extern s32 av1_s9w17s5_fn_0036e538(s32 a0, s32 a1, s32 a2, s32 *a3, s32 a4);

typedef struct S9W17S5_2d8ef8 {
    u8 f00;
    u8 pad01[0x1b];
    s32 f1c[2];
    u8 f24[0x17];
    u8 f3b[0x20];
} S9W17S5_2d8ef8;

s32 av1_s9w17s5_002d8ef8(u8 *a0_raw, s32 a1, s32 a2, s32 *a3) {
    S9W17S5_2d8ef8 *a0 = (S9W17S5_2d8ef8 *)a0_raw;
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 s6;

    (void)a2;
    s6 = *a3;
    if (a0->f00 == 0) {
        return 0xc;
    }
    sp8 = av1_s9w17s5_fn_0036e538(a1, 0, 0, &sp0, 0);
    if (sp8 != 0) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    while (av1_s9w17s5_fn_0036e400(1, &sp4, &sp8) == 0) {
    }
    if (sp8 < -9) {
        a0->f1c[a1] = 1;
        return 1;
    }
    if (sp8 == -2) {
        a0->f1c[a1] = 3;
        return 3;
    }
    sp8 = av1_s9w17s5_fn_0036e750(a1, 0, (const char *)a0->f24, 0);
    if (sp8 != 0) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    while (av1_s9w17s5_fn_0036e400(1, &sp4, &sp8) == 0) {
    }
    if (sp8 < -9) {
        a0->f1c[a1] = 1;
        return 1;
    }
    if (sp8 == -2) {
        a0->f1c[a1] = 3;
        return 3;
    }
    if (sp8 == -4) {
        if (sp0 < s6) {
            a0->f1c[a1] = 4;
            return 4;
        }
        a0->f1c[a1] = 0;
        return 0;
    }
    sp8 = av1_s9w17s5_fn_0036de30(a1, 0, (const char *)a0->f3b, 1);
    if (sp8 != 0) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    while (av1_s9w17s5_fn_0036e400(1, &sp4, &sp8) == 0) {
    }
    if (sp8 < -9) {
        a0->f1c[a1] = 1;
        return 1;
    }
    if (sp8 < -4) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    if (sp8 == -2) {
        a0->f1c[a1] = 3;
        return 3;
    }
    if (sp8 == -4) {
        if (sp0 < s6) {
            a0->f1c[a1] = 4;
            return 4;
        }
        a0->f1c[a1] = 0;
        return 0;
    }
    sp8 = av1_s9w17s5_fn_0036dfa0(sp8);
    if (sp8 != 0) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    while (av1_s9w17s5_fn_0036e400(1, &sp4, &sp8) == 0) {
    }
    if (sp8 < -9) {
        a0->f1c[a1] = 1;
        return 1;
    }
    if (sp8 < -3) {
        a0->f1c[a1] = 0xb;
        return 0xb;
    }
    if (sp8 == -2) {
        a0->f1c[a1] = 3;
        return 3;
    }
    a0->f1c[a1] = 0;
    return 0;
}
