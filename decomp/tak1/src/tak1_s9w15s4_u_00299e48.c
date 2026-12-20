#include "ps2_types.h"

extern s32 av1_s9w15s4_fn_0028c0d0(void *a0);
extern s32 av1_s9w15s4_fn_0028d600(s32 a0, s32 a1, s32 a2);
extern void av1_s9w15s4_fn_0028df88(void *t);
extern s32 av1_s9w15s4_fn_0028e020(void *a0, u16 a1);
extern void av1_s9w15s4_fn_00299f78(s32 a0, s32 a1);

typedef struct OPENTAK_PACKED Av1S4_00299e48_A0 {
    u16 count;
} Av1S4_00299e48_A0;

typedef struct OPENTAK_PACKED Av1S4_00299e48_A1 {
    u16 f0;
    u16 f2;
    s32 f4;
} Av1S4_00299e48_A1;

s32 av1_s9w15s4_00299e48(void *a0, void *a1, void **a2, s32 *a3) {
    Av1S4_00299e48_A0 *p0 = (Av1S4_00299e48_A0 *)a0;
    Av1S4_00299e48_A1 *p1 = (Av1S4_00299e48_A1 *)a1;
    s32 s3;
    u16 i;

    av1_s9w15s4_fn_0028df88(a0);
    s3 = av1_s9w15s4_fn_0028d600(0x22, av1_s9w15s4_fn_0028c0d0(a1), 0);
    if (s3 == 0) {
        s3 = av1_s9w15s4_fn_0028d600(0x23, av1_s9w15s4_fn_0028c0d0(a1), 0);
    }
    for (i = 0; i < p0->count; i++) {
        av1_s9w15s4_fn_00299f78(av1_s9w15s4_fn_0028e020(a0, i), s3);
    }
    p1->f2 &= (u16)~1;
    *a2 = a0;
    *a3 = p1->f4;
    return 1;
}
