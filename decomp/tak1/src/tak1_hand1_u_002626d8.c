#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00268f78(s32, s32);

typedef struct {
    s32 t;
    f32 x;
    f32 y;
    s32 buf;
} S_002626D8;

void func_002626D8(s32 a0, s32 a1, f32 f12, f32 f13) {
    s32 c;
    S_002626D8 *p = (S_002626D8 *)PS2_PTR(a0 + 268);
    if (f12 == 0.0f || f13 == 0.0f) {
        a1 = 0;
    }
    p->y = f13;
    c = (u32)(a1 - 4) < 2;
    p->t = a1;
    p->x = f12;
    if (c) {
        av1_fn_00268f78(PS2_ADDR(&p->buf), 128);
    }
}
