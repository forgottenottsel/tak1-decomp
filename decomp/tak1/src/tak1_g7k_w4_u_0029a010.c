#include "ps2_types.h"

extern s32 av1_fn_0028c0d0(void *a0);
extern s32 av1_fn_0028d600(s32 a0, s32 a1, s32 a2);
extern u32 av1_fn_0028e020(void *a0, u32 a1);
extern void av1_fn_0029a160(u32 a0, s32 a1, u32 *a2);

struct S_29a010 {
    u8 pad0[2];
    u16 f2;
    u32 f4;
} __attribute__((packed));

struct P_29a010 {
    u16 count;
} __attribute__((packed));

s32 func_0029A010(struct P_29a010 *a0, struct S_29a010 *a1, struct P_29a010 **a2, u32 *a3) {
    if ((a1->f2 & 1) != 0) {
        *a2 = (struct P_29a010 *)0;
        *a3 = 0;
        return 1;
    } else {
        u32 i = 0;
        s32 x = av1_fn_0028d600(0x60, av1_fn_0028c0d0(a1), 0);
        u32 tmp = av1_fn_0028e020(a0, a0->count);
        while (i < a0->count) {
            u32 v = av1_fn_0028e020(a0, i);
            i++;
            av1_fn_0029a160(v, x, &tmp);
        }
        a1->f2 &= 0xfffe;
        *a2 = a0;
        *a3 = a1->f4;
        return 1;
    }
}
