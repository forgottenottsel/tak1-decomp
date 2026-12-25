#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u8 *av1_g_0042820c;
extern void av1_fn_002bdf98(s32 a0, void *a1, s32 a2);

static inline s32 get_val(u8 *obj) {
    u8 *vt;
    if (obj == 0) {
        return 0;
    }
    vt = *(u8 **)(obj + 0x0c);
    return (*(s32 (**)(void *))(vt + 0x2c))(obj + *(s16 *)(vt + 0x28));
}

void func_00180A20(s32 a0, void *a1) {
    u8 *obj = *(u8 **)(av1_g_0042820c + 0x84);
    if (get_val(obj) == 10) {
        av1_fn_002bdf98(a0, a1, 1);
    } else {
        av1_fn_002bdf98(a0, a1, 0);
    }
}
