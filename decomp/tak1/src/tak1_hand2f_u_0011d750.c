#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421548[2];
extern f32 av1_gp_00421558[2];
extern f32 av1_fn_0011d618(s32 a0, f32 f12);
extern f32 av1_gp_00421578[2];
extern f32 av1_gp_00421568[2];
extern f32 av1_fn_0011d628(s32 a0, f32 f12);
extern f32 av1_gp_00421588[2];
extern s32 av1_fn_0011d640(f32 f12, f32 f13);
extern s32 av1_fn_003821d0(s8 *a0, const char *a1, ...);
extern u8 av1_g_00420b48[];
extern u8 av1_g_00421050[];

#define VT_11d750(o, off) (*(s32 *)PS2_PTR((o) + 0x1a0) + (off))
#define VSELF_11d750(o, off) ((o) + *(s16 *)PS2_PTR(VT_11d750(o, off)))
#define VFN_11d750(o, off) (*(s32 *)PS2_PTR(VT_11d750(o, off) + 4))

void func_0011D750(s32 a0, u16 a1, s32 idx, s32 a3) {
    s8 buf[0x80];
    s32 *slot = &av1_gp_00421548[idx];
    if (*slot == 0) {
        f32 x = av1_fn_0011d618(a0, av1_gp_00421558[idx]) + av1_gp_00421578[idx];
        *slot = av1_fn_0011d640(x, av1_fn_0011d628(a0, av1_gp_00421568[idx]) + av1_gp_00421588[idx]);
    }
    if (a1 == 0 && a3 == 0) {
        av1_fn_003821d0(buf, (const char *)av1_g_00420b48);
        PS2_CALLFN(void, (s32), VFN_11d750(*slot, 0x1b8))(VSELF_11d750(*slot, 0x1b8));
        return;
    }
    av1_fn_003821d0(buf, (const char *)av1_g_00421050, a1);
    {
    s32 *p = &av1_gp_00421548[idx];
    PS2_CALLFN(void, (s32, s8 *), VFN_11d750(*p, 0x328))(VSELF_11d750(*p, 0x328), buf);
    PS2_CALLFN(void, (s32, f32, f32), VFN_11d750(*p, 0xe0))(VSELF_11d750(*p, 0xe0), 1.0f, 0.5f);
    PS2_CALLFN(void, (s32), VFN_11d750(*p, 0x1d0))(VSELF_11d750(*p, 0x1d0));
    PS2_CALLFN(void, (s32), VFN_11d750(*p, 0x1a8))(VSELF_11d750(*p, 0x1a8));
    }
}
