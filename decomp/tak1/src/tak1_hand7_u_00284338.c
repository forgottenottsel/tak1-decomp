#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

enum { AXIS_POSITIVE = 3, AXIS_NEGATIVE = 4, AXIS_ABSOLUTE = 5 };

static __inline__ f32 max_f(f32 a, f32 b) {
    f32 r;
    PS2_FPU_MAX_S(r, a, b);
    return r;
}

static __inline__ f32 min_f(f32 a, f32 b) {
    f32 r;
    PS2_FPU_MIN_S(r, a, b);
    return r;
}

static __inline__ f32 abs_f(f32 a) {
    f32 r;
    PS2_FPU_ABS_S(r, a);
    return r;
}

/* Reads one grid sample, clamps it to the axis range and writes the normalised value twice. */
void func_00284338(s32 grid, s32 col, s32 row, s32 bias, s32 axis, f32 *out) {
    s32 cell = row * S32_AT(grid, 0x98) + col;
    s32 tbl = S32_AT(grid, 0xb0);
    f32 v = F32_AT(bias, 0xe0) + F32_AT(S32_AT(tbl, 0x28) + S32_AT(tbl, 0x2c) * cell, 8);
    s32 mode = S32_AT(axis, 0);
    f32 r;
#if !defined(__mips__)
    r = 0.0f; /* retail leaves it unset for any other mode */
#endif
    if (mode == AXIS_POSITIVE)
        r = min_f(max_f(v, F32_AT(axis, 0x40)), F32_AT(axis, 0x44));
    else if (mode == AXIS_NEGATIVE)
        r = min_f(max_f(-v, F32_AT(axis, 0x40)), F32_AT(axis, 0x44));
    else if (mode == AXIS_ABSOLUTE)
        r = min_f(max_f(abs_f(v), F32_AT(axis, 0x40)), F32_AT(axis, 0x44));
    out[1] = out[0] = (r - F32_AT(axis, 0x40)) * F32_AT(axis, 0x48);
}
