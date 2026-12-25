#include "ps2_types.h"

extern s32 av1_fn_00122c08(s32 a0, s32 a1, u8 a2);
extern s32 av1_fn_00122d18(s32 a0, s32 a1, u8 a2);
extern u8 *av1_gp_00421f38;
extern u8 av1_g_003fc0b0[];

void func_001C2750(u8 *a0) {
    u8 *base = *((u8 **)(av1_gp_00421f38 + 0x38d8));

    if (base[0x77add] != 0) {
        return;
    }
    if (*((u8 **)a0) == 0) {
        return;
    }
    if (a0[8] != 0) {
        u8 *tbl = av1_g_003fc0b0;
        u8 *end = tbl + 0x90;
        s32 i = 0;
        do {
            u8 *p0 = *((u8 **)(*((u8 **)a0) + i));
            if (p0 != 0 && av1_fn_00122c08(*((s32 *)(a0 + 4)), *((s32 *)tbl), tbl[4])) {
                u8 *o = *((u8 **)(*((u8 **)a0) + i));
                u8 *vt = *((u8 **)o);
                (*((void (**)(void *))(vt + 0xc)))(o + *((s16 *)(vt + 8)));
            }
            if (*((u8 **)(*((u8 **)a0) + i + 4)) != 0 &&
                av1_fn_00122d18(*((s32 *)(a0 + 4)), *((s32 *)tbl), tbl[4])) {
                u8 *o = *((u8 **)(*((u8 **)a0) + i + 4));
                u8 *vt = *((u8 **)o);
                (*((void (**)(void *))(vt + 0xc)))(o + *((s16 *)(vt + 8)));
            }
            tbl += 8;
            i += 8;
        } while ((long)tbl < (long)end);
        {
            u8 *obj = *((u8 **)(*((u8 **)a0) + 0x90));
            if (obj != 0) {
                u8 *vt = *((u8 **)obj);
                u8 *in = *((u8 **)(a0 + 4));
                (*((void (**)(void *, f32, f32))(vt + 0xc)))(obj + *((s16 *)(vt + 8)),
                                                              *((f32 *)(in + 4)), *((f32 *)(in + 8)));
            }
        }
    } else {
        u8 *o = *((u8 **)(*((u8 **)a0) + 0x90));
        if (o != 0) {
            u8 *vt = *((u8 **)o);
            (*((void (**)(void *, f32, f32))(vt + 0xc)))(o + *((s16 *)(vt + 8)), 0.0f, 0.0f);
        }
    }
}
