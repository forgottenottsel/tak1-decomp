#include "ps2_types.h"

extern void *(*av1_s9w9s4_gp_00427e40)(void *, s32);
extern void *av1_s9w9s4_fn_0021d6e0(void *, s32, s32, s32);
extern void av1_s9w9s4_fn_0021e470(void *, void *);
extern void av1_s9w9s4_fn_0021e4f8(void *, void *);

struct s9w9s4_21dbb0_node {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

struct s9w9s4_21dbb0_mgr {
    s32 f0;
    s32 f4;
    void *f8;
    s32 fC;
};

void * av1_s9w9s4_0021dbb0(struct s9w9s4_21dbb0_mgr *arg0, s32 arg1, s32 arg2) {
    s32 spC;
    struct s9w9s4_21dbb0_node *sp10;
    void *sp14;

    sp10 = (struct s9w9s4_21dbb0_node *)av1_s9w9s4_gp_00427e40(arg0->f8, arg1);
    if (sp10 == NULL) {
        return NULL;
    }
    spC = sp10->fC - arg1;
    sp14 = av1_s9w9s4_fn_0021d6e0(arg0, sp10->f4 + spC, arg1, arg2);
    if (sp10->fC == arg1) {
        av1_s9w9s4_fn_0021e470(&arg0->f8, sp10);
        av1_s9w9s4_fn_0021e4f8(&arg0->f4, sp10);
    } else {
        sp10->fC = sp10->fC - arg1;
    }
    av1_s9w9s4_fn_0021e4f8(&arg0->fC, sp14);
    return sp14;
}
