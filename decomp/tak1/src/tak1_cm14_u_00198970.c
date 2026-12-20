#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00429fc4;
extern s32 av1_g_00440fa8[];
struct F_00198970 {
    __extension__ u64 lo : 32;
    __extension__ u64 b32 : 1;
    __extension__ u64 b33 : 1;
    __extension__ u64 rest : 30;
};

static __inline__ s32 on1(void) { return 1; }

void func_00198970(s32 a0) {
    s32 o;
    s32 vt;
    if (*(f32 *)PS2_PTR(a0 + 0x830) == 0.0f) goto clr;
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xa4) + 0x94) + 0xc) != av1_g_00440fa8[0]) goto clr;
    o = av1_g_00429fc4;
    vt = *(s32 *)PS2_PTR(o);
    if (!(PS2_CALLFN(f32, (s32, ps2_u128), *(s32 *)PS2_PTR(vt + 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10),
                                                                      *(ps2_u128 *)PS2_PTR(a0 + 0x40)) < 1225.0f))
        goto clr;
    ((struct F_00198970 *)PS2_PTR(a0 + 0x830))->b32 = on1();
    ((struct F_00198970 *)PS2_PTR(a0 + 0x830))->b33 = on1();
    return;
clr:
    ((struct F_00198970 *)PS2_PTR(a0 + 0x830))->b33 = 0;
}
