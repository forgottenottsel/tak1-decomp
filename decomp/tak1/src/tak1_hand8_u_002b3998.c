#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* out = (x, y, z) */
#define SET_VEC3(out, x, y, z) \
    { \
        ps2_u128 q; \
        PS2_MMI_PEXTLW_NV(q, z, x); \
        PS2_MMI_PEXTLW_NV(q, y, q); \
        out = q; \
    }

/* Corners of a screen rectangle (512 x 448) in 0..1 coordinates, clockwise from the top left. */
void func_002B3998(ps2_u128 *corner, f32 x, f32 y, f32 w, f32 h) {
    f32 left = x * (1.0f / 512.0f);
    f32 top = y * (1.0f / 448.0f);
    f32 right = (x + w) * (1.0f / 512.0f);
    f32 bottom = (y + h) * (1.0f / 448.0f);

    SET_VEC3(*corner++, left, top, 0.0f);
    SET_VEC3(*corner++, right, top, 0.0f);
    SET_VEC3(*corner++, right, bottom, 0.0f);
    SET_VEC3(*corner, left, bottom, 0.0f);
}
