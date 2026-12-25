#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w8s1_fn_0021e8a8(void *a0);
extern s32 av1_s9w8s1_fn_0021e920(void *a0);
extern void * av1_s9w8s1_fn_0021d5a0(s32 a0);

struct av1_s9w8s1_obj_0021e990 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

void av1_s9w8s1_0021e990(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    struct av1_s9w8s1_obj_0021e990 *sp14;

    sp14 = (struct av1_s9w8s1_obj_0021e990 *)av1_s9w8s1_fn_0021d5a0(arg0);
    if (sp14 != NULL) {
        if (arg1 != NULL) {
            *arg1 = av1_s9w8s1_fn_0021e8a8(PS2_PTR(sp14->f8));
        }
        if (arg2 != NULL) {
            *arg2 = av1_s9w8s1_fn_0021e920(PS2_PTR(sp14->f8));
        }
        if (arg3 != NULL) {
            *arg3 = av1_s9w8s1_fn_0021e8a8(PS2_PTR(sp14->fC));
        }
        if (arg4 != NULL) {
            *arg4 = av1_s9w8s1_fn_0021e920(PS2_PTR(sp14->fC));
        }
    } else {
        if (arg1 != NULL) {
            *arg1 = 0;
        }
        if (arg2 != NULL) {
            *arg2 = 0;
        }
        if (arg3 != NULL) {
            *arg3 = 0;
        }
        if (arg4 != NULL) {
            *arg4 = 0;
        }
    }
}
