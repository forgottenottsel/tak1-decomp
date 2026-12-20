#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042b988;
extern f32 av1_fn_003499a0(s32 p0);
extern f32 av1_fn_00349948(s32 a0);

#define F_137C18(o) (*(f32 *)PS2_PTR(a0 + (o)))

static __inline__ void neg_137c18(s32 a0) {
    F_137C18(0x22c) = -F_137C18(0x22c);
    F_137C18(0x228) = -F_137C18(0x228);
}

void func_00137C18(s32 a0, s32 a1, f32 t) {
    if (*(u8 *)PS2_PTR(a0 + 0x224) != 0) return;
    if (a1 != 0) {
        s32 g = av1_gp_0042b988;
        F_137C18(0x23c) = 0.001f;
        F_137C18(0x238) = 0.001f;
        {
            f32 r = av1_fn_003499a0(g);
            s32 g2 = av1_gp_0042b988;
            F_137C18(0x234) = r;
            F_137C18(0x230) = av1_fn_00349948(g2);
        }
    } else {
        F_137C18(0x23c) = F_137C18(0x234);
        F_137C18(0x238) = F_137C18(0x230);
    }
    if (t <= 0.0f) {
        F_137C18(0x22c) = F_137C18(0x230);
        F_137C18(0x228) = F_137C18(0x234);
    } else {
        F_137C18(0x22c) = F_137C18(0x230) / t;
        F_137C18(0x228) = F_137C18(0x234) / t;
    }
    if (a1 != 0) neg_137c18(a0);
    *(u8 *)PS2_PTR(a0 + 0x224) = 1;
}
