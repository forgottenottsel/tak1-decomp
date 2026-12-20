#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002dcdb8(s32 a0, s32 a1);

static __inline__ s32 nz_2dd0f8(s32 v) { return v != 0; }

s64 func_002DD0F8(s32 a0, u8 a1) {
    s32 p;
    s64 r;
    if (a1 == 0xff) return 0;
    p = av1_fn_002dcdb8(a0, a1);
    r = 0;
    if (p != 0) r = nz_2dd0f8(*(u8 *)PS2_PTR(p + 0xdc));
    return r;
}
