#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0025c840(s32);
extern s32 av1_fn_0025c9a0(s32);
extern void av1_fn_0025c7e8(s32, s32 *, s32);
extern s32 av1_fn_0025cb48(s32);
extern void av1_fn_0024f668(s32, s32, s32, s32);
extern void av1_fn_00257b70(s32, s32, s32, s32);
extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;

static __inline__ void pR(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

void func_0025CE98(u16 id, s32 a1) {
    s32 w;
    s32 h;
    s32 buf[4];
    w = av1_fn_0025c840(id);
    h = av1_fn_0025c9a0(id);
    av1_fn_0025c7e8(id, buf, 0);
    av1_fn_0024f668(buf[0], w, h, av1_fn_0025cb48(id));
    av1_fn_00257b70(0, 0, w, h);
    if (a1 != 0) {
        return;
    }
    pR(1, 0x4a);
}
