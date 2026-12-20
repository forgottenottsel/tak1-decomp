#include "ps2_types.h"

typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x14];
    s32 f1c;
    u8 pad20[4];
} S218E28;

typedef struct {
    u8 pad0[8];
    s32 f08;
} S218E28Ret;

extern u8 *av1_s9w8s6_gp_00427cd8;
extern s32 av1_s9w8s6_gp_00427cdc;
extern s32 av1_s9w8s6_gp_00427cec;

extern void *av1_s9w8s6_fn_002190b8(s32 a0, u8 a1, s32 a2);
extern void *av1_s9w8s6_fn_002192d0(void *a0, s32 a1, u8 a2);
extern void av1_s9w8s6_fn_00219590(s32 a0, char *a1);
extern s32 av1_s9w8s6_fn_00219750(void *a0, char *a1);
extern void av1_s9w8s6_fn_0021ad30(s32 a0);

void *av1_s9w8s6_00218e28(void *a0, s32 a1, u8 a2, s32 a3) {
    S218E28 *sp10;
    u8 sp14;
    void *sp18;
    char sp20[0x80];
    s32 spA0;
    S218E28Ret *spA4;
    s32 spA8;
    s32 spAC;

    sp10 = (S218E28 *)a0;
    sp14 = (u8)(sp10 != (S218E28 *)0 && sp10->f1c != 0);
    if (sp10 == (S218E28 *)0 || sp10->f04 == 3) {
        spA8 = av1_s9w8s6_gp_00427cec;
    } else {
        spA8 = sp10->f04;
    }
    if (sp14 != 0) {
        spA8 = 2;
    }
    if (spA8 == 0) {
        sp18 = av1_s9w8s6_fn_002190b8(a1, a2, a3);
        if (sp18 != (void *)0) {
            return sp18;
        }
    }
    av1_s9w8s6_fn_00219590(a1, sp20);
    if (sp10 != (S218E28 *)0) {
        spA0 = av1_s9w8s6_fn_00219750(sp10, sp20);
    } else {
        spA0 = 0;
        for (spAC = 0; spAC < av1_s9w8s6_gp_00427cdc && spA0 == 0; spAC++) {
            sp10 = &((S218E28 *)av1_s9w8s6_gp_00427cd8)[spAC];
            if ((sp10->f00 & 0x1000) == 0) {
                spA0 = av1_s9w8s6_fn_00219750(sp10, sp20);
            }
        }
    }
    if (spA0 == 0) {
        if (spA8 == 1 && (sp18 = av1_s9w8s6_fn_002190b8(a1, a2, a3)) != (void *)0) {
            return sp18;
        } else {
            return (void *)0;
        }
    }
    spA4 = (S218E28Ret *)av1_s9w8s6_fn_002192d0(sp10, spA0, a2);
    if (spA4 != (S218E28Ret *)0) {
        spA4->f08 = a3;
        av1_s9w8s6_fn_0021ad30(a1);
    }
    return spA4;
}
