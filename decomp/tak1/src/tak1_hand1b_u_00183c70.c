#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001847e8(s32, s32);
extern void av1_fn_00189ad8(s32, s32);
extern void av1_fn_002eff90(s32);
extern void av1_fn_0032f068(s32, s32);
extern s32 av1_g_0042ad84;

static inline u8 in_list_00183C70(s32 o) {
    s32 n;
    for (n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 32); n != 0; n = *(s32 *)PS2_PTR(n + 20)) {
        if (o == *(s32 *)PS2_PTR(n)) {
            return 1;
        }
    }
    return 0;
}

void func_00183C70(s32 a0) {
    s32 vt;
    av1_fn_001847e8(a0, 9);
    if (*(s32 *)PS2_PTR(a0 + 1992) == 3) {
        av1_fn_00189ad8(a0, 0);
    }
    vt = *(s32 *)PS2_PTR(a0 + 48);
    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 100))(a0 + *(s16 *)PS2_PTR(vt + 96), 1);
    av1_fn_0032f068(a0, 1);
    if (!in_list_00183C70(a0)) {
        av1_fn_002eff90(a0);
    }
    *(s8 *)PS2_PTR(a0 + 2056) = 0;
}
