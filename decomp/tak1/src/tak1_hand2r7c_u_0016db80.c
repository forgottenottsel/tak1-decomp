#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_001c4750(s32 a0, s32 a1, s32 a2, s32 a3);

static __inline__ s32 has_16db80(s32 t, s32 i) {
    s32 r = 0;
    if (*(s32 *)PS2_PTR(t + 792) == i || *(s32 *)PS2_PTR(t + 800) == i || *(s32 *)PS2_PTR(t + i * 12 + 24) != 0) r = 1;
    return r;
}

void func_0016DB80(s32 a0, s32 a1) {
    s32 i = av1_fn_002be098(a0, a1);
    s32 g = av1_fn_002be098(a0, a1);
    u8 ok = has_16db80(*(s32 *)PS2_PTR(g + 15944), i);
    if (ok) {
        av1_fn_001c4750(*(s32 *)PS2_PTR(g + 15944), i, 0, 1);
    }
}
