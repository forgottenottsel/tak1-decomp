#include "ps2_types.h"

extern void av1_s9w7s1_fn_00373800(s32 a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_s9w7s1_fn_00373e48(s32 a0, s32 a1);

struct av1_s9w7s1_pair {
    s32 a;
    s32 b;
};

void av1_s9w7s1_00373660(s32 p0, void *p1_raw, s32 p2, s32 *p3,
                         s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10) {
    struct av1_s9w7s1_pair *p1 = (struct av1_s9w7s1_pair *)p1_raw;

    if (p5 == 1) {
        if (p6 == 0 && p9 == 0) {
            s32 val = av1_s9w7s1_fn_00373e48(p0, 1);
            p3[p4] = val;
            p3[p4 + 2] = val;
        }
        av1_s9w7s1_fn_00373800(p0, &p1[p4], p2, p7, p8, p9, p10, 0);
        p1[p4 + 2].a = p1[p4].a;
        p1[p4 + 2].b = p1[p4].b;
    } else {
        p3[p4] = av1_s9w7s1_fn_00373e48(p0, 1);
        av1_s9w7s1_fn_00373800(p0, &p1[p4], p2, p7, p8, p9, p10, 0);
        p3[p4 + 2] = av1_s9w7s1_fn_00373e48(p0, 1);
        av1_s9w7s1_fn_00373800(p0, &p1[p4 + 2], p2, p7, p8, p9, p10, 0);
    }
}
