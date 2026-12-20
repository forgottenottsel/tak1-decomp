#include "ps2_types.h"

extern void * av1_s9w8s1_fn_00219420(void);

struct av1_s9w8s1_a0_002192d0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
};

struct av1_s9w8s1_a1_002192d0 {
    s32 f0;
    s32 f4;
    s32 f8;
};

struct av1_s9w8s1_res_002192d0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
};

void * av1_s9w8s1_002192d0(struct av1_s9w8s1_a0_002192d0 *arg0, struct av1_s9w8s1_a1_002192d0 *arg1, s8 arg2) {
    struct av1_s9w8s1_res_002192d0 *spC;

    (void)arg2;
    spC = (struct av1_s9w8s1_res_002192d0 *)av1_s9w8s1_fn_00219420();
    if (spC == NULL) {
        return NULL;
    }
    spC->f4 = arg1->f8;
    spC->f14 = 0;
    if (arg0->f1C != 0) {
        if (arg0->f0 & 2) {
            spC->f0 = 0x23;
        } else {
            spC->f0 = 0x22;
        }
        spC->fC = 0;
        spC->f10 = arg1->f4;
    } else {
        if (arg0->f0 & 2) {
            spC->f0 = 0x13;
            spC->fC = arg0->f8;
        } else {
            spC->f0 = 0x12;
            spC->fC = arg0->f8;
        }
        spC->f10 = arg1->f4;
    }
    return spC;
}
