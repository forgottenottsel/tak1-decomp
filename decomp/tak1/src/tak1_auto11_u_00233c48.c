#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} Hand6Rect;

Hand6Rect *func_00233C48(Hand6Rect *out, u8 **a1)
{
    u8 *p = *a1;
    if (p != 0) {
        Hand6Rect t;
        f32 d = *(f32 *)(p + 0x18);
        f32 a = *(f32 *)(p + 0x4);
        f32 b = *(f32 *)(p + 0xc);
        f32 c = *(f32 *)(p + 0x10);
        t.x0 = a;
        t.y0 = b;
        t.x1 = c;
        t.y1 = d;
        *out = t;
    } else {
        f32 lo = -10000.0f;
        f32 hi = 10000.0f;
        out->y0 = lo;
        out->y1 = hi;
        out->x0 = lo;
        out->x1 = hi;
    }
    return out;
}
