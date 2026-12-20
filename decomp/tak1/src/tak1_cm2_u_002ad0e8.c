#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002ad0c0(void);
extern s32 av1_g_0044111c[];

static __inline__ s32 nz_2ad0e8(s32 v) { return v != 0; }

s64 func_002AD0E8(void) {
    s64 r = 0;
    if ((av1_g_0044111c[0] & 0x40) == 0) r = nz_2ad0e8(av1_fn_002ad0c0());
    return r;
}
