#include "ps2_types.h"

extern void *av1_s9w8s6_fn_00219420(void);
extern void av1_s9w8s6_fn_002194c0(void *a0);
extern s32 av1_s9w8s6_fn_0021a658(s32 a0);
extern s32 av1_s9w8s6_fn_0021a6b0(s32 a0);
extern s32 av1_s9w8s6_fn_0021b4b8(s32 a0, s32 *a1, s32 a2);
extern void av1_s9w8s6_fn_0021b658(s32 a0);
extern s32 av1_s9w8s6_fn_0021b7d0(s32 a0);
extern s32 av1_s9w8s6_fn_0021b828(s32 a0, s32 a1, s32 a2);
extern void av1_s9w8s6_fn_0021c630(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_s9w8s6_fn_0021ca78(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
} S2190B8;

void *av1_s9w8s6_002190b8(s32 a0, u8 a1, s32 a2) {
    S2190B8 *spC;
    s32 sp10;

    if (av1_s9w8s6_fn_0021b4b8(av1_s9w8s6_fn_0021a658(a0), &sp10, a2) == 0 &&
        av1_s9w8s6_fn_0021b4b8(av1_s9w8s6_fn_0021a6b0(a0), &sp10, a2) == 0) {
        return (void *)0;
    }
    spC = (S2190B8 *)av1_s9w8s6_fn_00219420();
    if (spC == (S2190B8 *)0) {
        av1_s9w8s6_fn_0021b658(sp10);
        return (void *)0;
    }
    spC->f04 = av1_s9w8s6_fn_0021b7d0(sp10);
    spC->f14 = 0;
    spC->f08 = a2;
    if (a1 == 0) {
        spC->f00 = 0x11;
        spC->f0c = sp10;
        spC->f10 = 0;
    } else {
        spC->f00 = 0x21;
        spC->f10 = av1_s9w8s6_fn_0021ca78(spC->f04, 0x10, 0);
        if (spC->f10 == 0) {
            av1_s9w8s6_fn_0021b658(sp10);
            av1_s9w8s6_fn_002194c0(spC);
            return (void *)0;
        }
        if (av1_s9w8s6_fn_0021b828(spC->f10, spC->f04, sp10) == 0) {
            av1_s9w8s6_fn_0021b658(sp10);
            av1_s9w8s6_fn_002194c0(spC);
            return (void *)0;
        }
        if (a2 & 2) {
            av1_s9w8s6_fn_0021c630(sp10, -1, 0, 0, 0);
        }
        av1_s9w8s6_fn_0021b658(sp10);
    }
    return spC;
}
