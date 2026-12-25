#include "ps2_types.h"
extern u32 av1_fn_00373e48(void *d, s32 n);
struct Obj374798 { u8 pad0[0x13C]; s32 f13C; u8 pad140[0x34]; s32 f174; s32 f178; u8 pad17C[8]; s32 f184; u8 pad188[4]; u32 f18C[3]; u32 f198[3]; };
void func_00374798(struct Obj374798 *a0) {
    s32 n;
    s32 i;
    if (a0->f13C != 0) {
        if (a0->f184 != 0) n = (a0->f178 != 0) ? 3 : 2;
        else n = 1;
    } else if (a0->f174 != 3) {
        n = 1;
    } else if (a0->f184 != 0) {
        n = 3;
    } else {
        n = 2;
    }
    for (i = 0; i < n; i++) {
        a0->f18C[i] = av1_fn_00373e48(a0, 16);
        av1_fn_00373e48(a0, 1);
        a0->f198[i] = av1_fn_00373e48(a0, 16);
        av1_fn_00373e48(a0, 1);
    }
}
