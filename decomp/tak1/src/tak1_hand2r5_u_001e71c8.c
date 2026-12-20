#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00425808[];
extern s32 av1_fn_001be230(s32 a0, const char *a1, s32 a2);
extern u8 av1_g_003fb8a0[];
extern ps2_u128 av1_fn_002dce40(s32 self, s32 idx);
extern f32 av1_fn_001ba3f8(s32 a0);

void func_001E71C8(s32 a0) {
    f32 m = 0.0f;
    f32 old;
    *(u8 *)PS2_PTR(a0 + 0xfea) = av1_fn_001be230(*(s32 *)PS2_PTR(a0), (const char *)av1_g_00425808, 0) == 0;
    *(u8 *)PS2_PTR(a0 + 0xfeb) = av1_fn_001be230(*(s32 *)PS2_PTR(a0), (const char *)av1_g_003fb8a0, 0) == 0;
    *(u8 *)PS2_PTR(a0 + 0x10c0) = *(u8 *)PS2_PTR(a0 + 0xfec);
    if (*(u8 *)PS2_PTR(a0 + 0x10c6) != 0) {
        f32 t;
        PS2_MMI_PROT3W_W1_NV(m, av1_fn_002dce40(*(s32 *)PS2_PTR(a0), *(u8 *)PS2_PTR(a0 + 0x10d0)));
        PS2_MMI_PROT3W_W1_NV(t, av1_fn_002dce40(*(s32 *)PS2_PTR(a0), *(u8 *)PS2_PTR(a0 + 0x10d1)));
        if (t < m) m = t;
        t = av1_fn_001ba3f8(*(s32 *)PS2_PTR(a0));
        if (t < m) m = t;
        if (m < 0.0f) m = 0.0f;
    }
    old = *(f32 *)PS2_PTR(a0 + 0x10c8);
    *(f32 *)PS2_PTR(a0 + 0x10c8) = m;
    *(f32 *)PS2_PTR(a0 + 0x10cc) = m - old;
}
