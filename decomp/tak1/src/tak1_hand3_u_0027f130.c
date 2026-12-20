#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x;
    f32 y;
    f32 vx;
    f32 vy;
    f32 t;
    f32 pad;
} Elem_0027F130;

void func_0027F130(s32 a0, f32 f12) {
    s32 i;
    f32 inv;
    Elem_0027F130 *p;
    inv = 1.0f / *(f32 *)PS2_PTR(a0 + 708);
    for (i = 0; i < *(s32 *)PS2_PTR(a0 + 692); i++) {
        ((Elem_0027F130 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 684)))[i].t -= f12 * inv;
        p = (Elem_0027F130 *)PS2_PTR(i * 24 + *(s32 *)PS2_PTR(a0 + 684));
        p->x += p->vx * f12;
        p->y += p->vy * f12;
    }
}
