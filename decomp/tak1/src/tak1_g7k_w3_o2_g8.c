#include "ps2_types.h"

extern s32 av1_fn_002b2da0(u32 a0);
extern u8 *av1_gp_0042409c;
extern void av1_fn_0021d2b8(void *a0);

void func_0017A258(void) {
    u8 *p = av1_gp_0042409c;
    if (p != 0) {
        s32 i = 0;
        u8 *b0 = p + 0x28;
        u8 *b1 = p + 0x2c;
        u8 *b2 = p + 0x30;
        u32 *arr = (u32 *)(p + 0x94);
        for (; i < 3; i++) {
            s32 off = i * 0x30;
            u32 *p0 = (u32 *)(b0 + off);
            u32 *p1 = (u32 *)(b1 + off);
            u32 *p2;
            u32 *q;
            s32 j;
            av1_fn_002b2da0(*p0);
            p2 = (u32 *)(b2 + off);
            av1_fn_002b2da0(*p1);
            av1_fn_002b2da0(*p2);
            *p0 = 0;
            *p1 = 0;
            *p2 = 0;
            for (q = arr, j = 0; j < 4; j++, q++) {
                if (*q != 0) {
                    av1_fn_002b2da0(*q);
                    *q = 0;
                }
            }
        }
        av1_fn_0021d2b8(p);
        av1_gp_0042409c = 0;
    }
}
