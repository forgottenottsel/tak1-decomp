#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428210;
extern u8 av1_g_0040df30[];
extern void av1_fn_00340248(s32 fader, f32 rate, f32 limit);
extern s32 av1_fn_00343a58(s32 fader);
extern void av1_fn_00345770(s32 fader, f32 v);

#define W_228468(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_228468(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Constructor: takes the next id, sets a 60x120 box at the origin and two faders. */
s32 func_00228468(s32 self) {
    s32 a = self + 0x40;
    s32 b = self + 0x240;

    W_228468(self, 0) = 0;
    W_228468(self, 4) = 0;
    W_228468(self, 8) = 0;
    W_228468(self, 0xc) = PS2_ADDR(av1_g_0040df30);
    av1_fn_00343a58(a);
    av1_fn_00343a58(b);
    W_228468(self, 0x10) = av1_gp_00428210++;
    F_228468(self, 0x30) = 0.0f;
    F_228468(self, 0x34) = 0.0f;
    F_228468(self, 0x38) = 60.0f;
    F_228468(self, 0x3c) = 120.0f;
    {
        s32 x = W_228468(self, 0x30);
        ps2_u128 q;
        PS2_MMI_PEXTLW_NV(q, x, x);
        PS2_MMI_PEXTLW_NV(q, x, q);
        *(ps2_u128 *)PS2_PTR(self + 0x20) = q;
    }
    av1_fn_00345770(a, 25.0f);
    av1_fn_00340248(a, 10.0f, 320.0f);
    av1_fn_00345770(b, 25.0f);
    av1_fn_00340248(b, 10.0f, 295.0f);
    *(u8 *)PS2_PTR(self + 0x440) = 0;
    return self;
}
