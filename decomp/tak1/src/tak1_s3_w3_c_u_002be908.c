#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u16 x;
    s16 y;
} Key2BE908;

typedef struct {
    u8 pad[4];
    s32 keys; /* Key2BE908 * */
} Curve2BE908;

f32 func_002BE908(Curve2BE908 *a0, u16 a1, s32 a2, f32 scale) {
    f32 x0 = (f32)((Key2BE908 *)PS2_PTR(a0->keys))[a2].x;
    f32 x1 = (f32)((Key2BE908 *)PS2_PTR(a0->keys))[a2 + 1].x;
    f32 y0 = (f32)((Key2BE908 *)PS2_PTR(a0->keys))[a2].y * scale;
    f32 y1 = (f32)((Key2BE908 *)PS2_PTR(a0->keys))[a2 + 1].y * scale;
    f32 t = ((f32)a1 - x0) / (x1 - x0);
    return t * (y1 - y0) + y0;
}
