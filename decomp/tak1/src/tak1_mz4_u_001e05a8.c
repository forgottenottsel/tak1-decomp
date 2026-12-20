#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b864;
extern s32 av1_fn_001c19a0(s32 self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern void av1_fn_002d24e0(void *a0, s32 a1, f32 f12, f32 f13);

void av1_mz4_001e05a8(s32 a0) {
    s32 p;
    ps2_u128 z;
    s32 obj;
    *(u8 *)PS2_PTR(a0 + 9) = 0;
    *(u32 *)PS2_PTR(a0 + 0xc) &= ~1U;
    av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 0xa01, 0, 0, 0, 1);
    p = *(s32 *)PS2_PTR(a0);
    PS2_MMI_ZERO_NV(z);
    av1_fn_002d24e0(&z, p + 0x80, *(f32 *)PS2_PTR(p + 0x384) * av1_g_0042b864 + 180.0f, 1.25f);
    obj = *(s32 *)PS2_PTR(a0 + 0x18);
    if (obj != 0) {
        s32 vt = *(s32 *)PS2_PTR(obj + 0x30);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x18c))(
            obj + *(s16 *)PS2_PTR(vt + 0x188), *(s32 *)PS2_PTR(a0));
        *(s32 *)PS2_PTR(a0 + 0x18) = 0;
    }
}
