#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern f32 func_002BE0F8(void *a0, s32 a1);
extern void func_0032A160(void *a0, void *a1);

void func_003048D0(u8 *a0, s32 a1) {
    f32 x = func_002BE0F8(a0, a1);
    f32 y = func_002BE0F8(a0, a1);
    f32 z = func_002BE0F8(a0, a1);
    ps2_u128 t;
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(t, x, z);
    PS2_MMI_PEXTLW_NV(v, y, t);
    func_0032A160(*(void **)(a0 + 0xc8), &v);
}
