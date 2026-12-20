#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0025c760(u32 id, u64 *p1, u64 *p2, u64 *p3, u64 *p4, u64 *p5);
extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern s32 av1_fn_0024d928(s32 a0, s32 a1, s32 a2);

static __inline__ void put_25cff0(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

void func_0025CFF0(s32 a0, s32 a1) {
    u64 r[5];
    if (a1 != 0) {
        av1_fn_0025c760((u16)a1, &r[0], &r[1], &r[2], &r[3], &r[4]);
        put_25cff0(r[0], 0x6);
        put_25cff0(r[1], 0x14);
        put_25cff0(r[2], 0x8);
        if (r[1] & 0x1c) put_25cff0(r[3], 0x34);
    }
    av1_fn_0024d928(a0, 1, a1);
}
