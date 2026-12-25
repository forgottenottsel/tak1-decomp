#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00428498[];
extern u8 av1_g_004284e8[];
extern u8 av1_g_004284f8[];
extern void av1_fn_0022a6e0(void *a0, void *fmt, ...);

struct Cmd_22c540 {
    u32 a;
    u32 b;
    s32 c;
    s32 d;
};

s32 func_0022C540(u8 *a0) {
    s32 i;

    av1_fn_0022a6e0(a0, av1_g_004284e8);
    for (i = 0; i < *(s32 *)(a0 + 0x20); i++) {
        av1_fn_0022a6e0(a0, av1_g_004284f8,
                        PS2_PTR(((struct Cmd_22c540 *)*(void **)(a0 + 0x1c))[i].c),
                        PS2_PTR(((struct Cmd_22c540 *)*(void **)(a0 + 0x1c))[i].d));
    }
    av1_fn_0022a6e0(a0, av1_g_00428498);
    return 1;
}
