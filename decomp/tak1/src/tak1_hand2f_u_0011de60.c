#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421508;
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0033f410(s32 a0);
extern s32 av1_gp_004214c4;
extern f32 av1_fn_0011d618(s32 a0, f32 f12);
extern f32 av1_fn_0011d628(s32 a0, f32 f12);
extern void av1_fn_0011d750(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_0011d8e8(s32 a0, s32 a1, s32 a2);

#define VT_11de60(o, off) (*(s32 *)PS2_PTR(o + 0x1a0) + (off))
#define VSELF_11de60(o, off) ((o) + *(s16 *)PS2_PTR(VT_11de60(o, off)))
#define VFN_11de60(o, off) (*(s32 *)PS2_PTR(VT_11de60(o, off) + 4))

void func_0011DE60(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    s32 o;
    f32 x;
    (void)a0;
    if (a2 < 0) return;
    if (av1_gp_00421508 != 0) {
        PS2_CALLFN(void, (s32, s32), VFN_11de60(av1_gp_00421508, 8))(VSELF_11de60(av1_gp_00421508, 8), 3);
        av1_gp_00421508 = 0;
    }
    {
        s32 p = av1_fn_0033f410(av1_fn_0021d158(0x1b0));
        s32 vt = *(s32 *)PS2_PTR(p + 0x1a0) + 0x10;
        s32 self = p + *(s16 *)PS2_PTR(vt);
        s32 fn = *(s32 *)PS2_PTR(vt + 4);
        s32 g = av1_gp_004214c4;
        av1_gp_00421508 = p;
        PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32), fn)(self, g, a2, 0, 1, 1);
    }
    o = av1_gp_00421508;
    {
        s32 vt = *(s32 *)PS2_PTR(o + 0x1a0) + 0xa0;
        s32 self = o + *(s16 *)PS2_PTR(vt);
        x = av1_fn_0011d618(a1, 0.95f);
        PS2_CALLFN(void, (s32, f32, f32), *(s32 *)PS2_PTR(vt + 4))(self, x, av1_fn_0011d628(a1, 0.2f));
    }
    PS2_CALLFN(void, (s32, f32, f32), VFN_11de60(av1_gp_00421508, 0xe0))(VSELF_11de60(av1_gp_00421508, 0xe0), 0.5f, 0.5f);
    PS2_CALLFN(void, (s32), VFN_11de60(av1_gp_00421508, 0x1d0))(VSELF_11de60(av1_gp_00421508, 0x1d0));
    PS2_CALLFN(void, (s32), VFN_11de60(av1_gp_00421508, 0x38))(VSELF_11de60(av1_gp_00421508, 0x38));
    av1_fn_0011d750(a1, (u16)a3, 2, 0);
    av1_fn_0011d8e8(a1, t0, 2);
}
