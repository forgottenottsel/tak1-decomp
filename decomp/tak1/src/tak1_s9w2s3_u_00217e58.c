#include "ps2_types.h"

extern void *av1_s9w2s3_fn_00218cb0(void);
extern void av1_s9w2s3_fn_00218d50(void *a0);
extern s32 av1_s9w2s3_fn_00219888(void *a0, s32 a1, u8 a2);
extern void av1_s9w2s3_fn_002199a0(void *a0);
extern s32 av1_s9w2s3_fn_00219a70(void *a0);
extern s32 av1_s9w2s3_fn_00219b18(void *a0, s32 a1, void *a2);
extern void *av1_s9w2s3_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_s9w2s3_fn_00380c84(void *a0, void *a1, s32 a2);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} LocalEntry;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 fC[4];
    u32 f10;
    s32 f14;
    LocalEntry *f18;
    u8 *f1C;
    u8 *f20;
} LocalHeader;

void *av1_s9w2s3_00217e58(s32 arg0, u8 arg1, u8 arg2) {
    LocalHeader *sp8;
    u32 spC;
    u32 sp10;
    s32 sp14;

    sp8 = (LocalHeader *)av1_s9w2s3_fn_00218cb0();
    if (sp8 == NULL) {
        return NULL;
    }
    sp8->f4 = 3;
    if (av1_s9w2s3_fn_00219888(sp8, arg0, arg1) == 0) {
        return NULL;
    }
    if (arg2 != 0) {
        sp8->f0 |= 0x1000U;
    }
    if (arg1 == 0) {
        if (av1_s9w2s3_fn_00219b18(&sp8->fC[0], 0xC, sp8) == 0) {
            av1_s9w2s3_fn_00218d50(sp8);
            return NULL;
        }
        sp8->f18 = (LocalEntry *)av1_s9w2s3_fn_0021ca78(sp8->f14, 0x10, 0);
        if (sp8->f18 == NULL) {
            av1_s9w2s3_fn_00218d50(sp8);
            return NULL;
        }
        if (av1_s9w2s3_fn_00219b18(sp8->f18, sp8->f14, sp8) == 0) {
            av1_s9w2s3_fn_00218d50(sp8);
            return NULL;
        }
        sp10 = (u32)((size_t)((u8 *)sp8->f18 - 0xC));
    } else {
        sp14 = av1_s9w2s3_fn_00219a70(sp8);
        sp8->f20 = (u8 *)av1_s9w2s3_fn_0021ca78(sp14 + 0x3F, 0x10, 0);
        sp8->f1C = sp8->f20 + ((((u32)(size_t)sp8->f20 ^ 0x3FU) + 1U) & 0x3FU);
        if (sp8->f1C == NULL) {
            av1_s9w2s3_fn_00218d50(sp8);
            return NULL;
        }
        if (av1_s9w2s3_fn_00219b18(sp8->f1C, sp14, sp8) == 0) {
            av1_s9w2s3_fn_00218d50(sp8);
            return NULL;
        }
        av1_s9w2s3_fn_002199a0(sp8);
        av1_s9w2s3_fn_00380c84(&sp8->fC[0], sp8->f1C, 0xC);
        sp8->f18 = (LocalEntry *)(sp8->f1C + 0xC);
        sp10 = (u32)(size_t)sp8->f1C;
        spC = 0;
        while (spC < sp8->f10) {
            sp8->f18[spC].f4 += sp10;
            spC++;
        }
    }
    spC = 0;
    while (spC < sp8->f10) {
        sp8->f18[spC].f0 += sp10;
        spC++;
    }
    return sp8;
}
