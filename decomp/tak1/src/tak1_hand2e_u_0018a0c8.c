#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00185ed8(s32 a0);
extern s32 av1_fn_002eeab8(s32 a0);
extern s32 av1_gp_0042c820;
extern s32 av1_fn_002eea88(s32 self, s32 a1);
extern void av1_fn_0018a0c8(s32 a0);
extern void av1_fn_00182e08(s32 a0);
extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern void av1_fn_00183c70(s32 a0);
extern u8 av1_g_004442a8[];
extern void av1_fn_002c3920(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);

void func_0018A0C8(s32 a0) {
    s32 o;
    av1_fn_00185ed8(a0);
    o = av1_fn_002eeab8(a0);
    if (o != 0) {
        s32 val = av1_gp_0042c820;
        if ((*(s32 *)PS2_PTR(o) & *(s32 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c820) + 4)) == val) {
            s32 vt = *(s32 *)PS2_PTR(o + 0x30);
            PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x18c))(o + *(s16 *)PS2_PTR(vt + 0x188), a0);
        }
        av1_fn_002eea88(a0, 0);
    }
    if (*(s32 *)PS2_PTR(a0 + 0x804) != 0) {
        av1_fn_0018a0c8(*(s32 *)PS2_PTR(a0 + 0x804));
        *(s32 *)PS2_PTR(a0 + 0x804) = 0;
    }
    av1_fn_00182e08(a0);
    if (*(u32 *)PS2_PTR(a0 + 0x834) == 0xffffffffU && *(u8 *)PS2_PTR(a0 + 0x813) == 0) av1_fn_002dc8b8(a0, 0.0f);
    if (*(u8 *)PS2_PTR(a0 + 0x813) != 0) {
        *(f32 *)PS2_PTR(a0 + 0x7f8) = *(f32 *)PS2_PTR(a0 + 0x818);
        av1_fn_00183c70(a0);
    }
    av1_fn_002c3920(PS2_ADDR(av1_g_004442a8), 0x80024, 0, a0, 0);
}
