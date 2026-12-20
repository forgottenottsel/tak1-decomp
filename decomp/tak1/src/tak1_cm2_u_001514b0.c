#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002bfd28(s32 a0, s32 a1);

static __inline__ s32 nz_1514b0(s32 v) { return v != 0; }

s64 func_001514B0(s32 a0, s32 a1, u8 a2) {
    s32 p;
    s64 r;
    (void)a0;
    p = av1_fn_002bfd28(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a1 + 0xa4) + 0xc), a2);
    r = 0;
    if (p != 0) r = nz_1514b0(*(u8 *)PS2_PTR(p + 0xdc));
    return r;
}
