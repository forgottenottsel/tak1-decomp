#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042cca4;
extern void av1_fn_0027b368(s32 a0, s32 a1, s32 a2, s32 a3, void *t0);
extern void av1_fn_001fff30(void *a0);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 at_(s32 list, s32 i) {
    if (i >= 0) {
        if (i >= S32AT(list, 4)) return 0;
    } else {
        i = S32AT(list, 4) - 1;
    }
    return S32AT(list, 0) + i * 4;
}

void func_001FFE48(u8 *self) {
    s32 id[4];
    ps2_u128 pos;

    if (*(f32 *)(self + 0xa4) <= 0.0f) {
        s32 o = S32AT(*(s32 *)self, 0x408);
        PS2_CALLFN(void, (s32, void *), S32AT(S32AT(o, 4), 0x14))(o + *(s16 *)PS2_PTR(S32AT(o, 4) + 0x10), id);
        if (id[0] != -1) {
            pos = *(ps2_u128 *)PS2_PTR(*(s32 *)self + 0x80);
            if (S32AT(S32AT(S32AT(at_(S32AT(av1_g_0042cca4, 0), id[0]), 0), 0x10), 4) < 10)
                av1_fn_0027b368(av1_g_0042cca4, 0, id[0], *(s32 *)self + 0x40, &pos);
        }
        av1_fn_001fff30(self);
    }
}
