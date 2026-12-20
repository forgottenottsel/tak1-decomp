#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00286af8(s32);
extern u8 av1_gp_0042b800;
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_00286d38(s32, s32, s32);
extern s32 av1_fn_00330de8(s32, s32, s32);
extern void av1_fn_0021d348(s32);

s32 func_00330E98(s32 a0, s32 a1) {
    s32 len;
    s32 buf;
    s32 r;
    av1_gp_0042b800 = a1;
    len = av1_fn_00286af8(a0);
    buf = av1_fn_0021d208(len);
    av1_fn_00286d38(a0, buf, len);
    r = av1_fn_00330de8(buf, len, a1);
    if (buf != 0) {
        av1_fn_0021d348(buf);
    }
    return r;
}
