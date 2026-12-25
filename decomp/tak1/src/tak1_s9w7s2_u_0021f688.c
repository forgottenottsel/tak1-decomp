#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w7s2_fn_00217308(void *a0, s32 a1, void *a2, s32 a3, s32 a4);
extern void av1_s9w7s2_fn_002219c0(u8 *a0, void *a1);
extern void av1_s9w7s2_fn_00221ac8(u8 *a0, void *a1);
extern u8 av1_s9w7s2_g_0042cae0[];
extern u8 av1_s9w7s2_g_0042caf0[];
extern void *av1_s9w7s2_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void *av1_s9w7s2_fn_00221988(u8 *a0);
extern void av1_s9w7s2_fn_00380e38(void *dst, s32 val, u32 len);

struct av1_s9w7s2_obj_21f688 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2C[4];
};

void *av1_s9w7s2_0021f688(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct av1_s9w7s2_obj_21f688 *sp1C;

    sp1C = (struct av1_s9w7s2_obj_21f688 *)av1_s9w7s2_fn_00221988(av1_s9w7s2_g_0042caf0);
    if (sp1C == NULL) {
        return NULL;
    }
    sp1C->f10 = arg2;
    sp1C->f14 = arg3;
    sp1C->f18 = 0;
    sp1C->f28 = 0;
    sp1C->fC = arg1;
    sp1C->f1C = arg4;
    sp1C->f20 = arg5;
    sp1C->f24 = arg6;
    sp1C->f0 = PS2_ADDR(av1_s9w7s2_fn_0021ca78(arg4 + arg5, 0x10, 0));
    av1_s9w7s2_fn_00380e38(PS2_PTR(sp1C->f0), 0, (u32)(arg4 + arg5));
    av1_s9w7s2_fn_00217308(sp1C->f2C, arg0, PS2_PTR(sp1C->f0), arg4, arg5);
    av1_s9w7s2_fn_002219c0(av1_s9w7s2_g_0042caf0, sp1C);
    av1_s9w7s2_fn_00221ac8(av1_s9w7s2_g_0042cae0, sp1C);
    return sp1C;
}
