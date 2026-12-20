#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042a8fc;
extern s32 av1_fn_0010f650(s32 a0);
extern s32 av1_fn_0010f6c0(s32 a0);
extern s32 av1_fn_0010f730(s32 a0);
extern s32 av1_fn_0010f7a0(s32 a0);
extern s32 av1_fn_0010f880(s32 a0);

#define VV_11D390(o, vt, off) PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR((vt) + (off) + 4))((o) + *(s16 *)PS2_PTR((vt) + (off)))
#define VC_11D390(o, vt, off) PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR((vt) + (off) + 4))((o) + *(s16 *)PS2_PTR((vt) + (off)))

void func_0011D390(s32 a0) {
    s32 g;
    if (VC_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x358) == 0) return;
    g = av1_gp_0042a8fc;
    if (PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g) + 0x2c))(g + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(g) + 0x28), 0) == 0) return;
    if (av1_fn_0010f650(-1) != 0) VV_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x398);
    if (av1_fn_0010f6c0(-1) != 0) VV_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x3a0);
    if (av1_fn_0010f730(-1) != 0) VV_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x3a8);
    if (av1_fn_0010f7a0(-1) != 0) VV_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x3b0);
    if (av1_fn_0010f880(-1) != 0) VV_11D390(a0, *(s32 *)PS2_PTR(a0 + 0x1a0), 0x3c0);
}
