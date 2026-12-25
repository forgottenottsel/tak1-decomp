#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_round.h"
static __inline__ s32 floor_int(f32 x) { return (s32)ps2_floor(x); }
/* Splits a scaled position into the two table entries around it and the part between them. */
void func_002845A0(s32 *low, s32 *high, f32 *part, f32 x, f32 scale) {
    f32 at = x * scale;
    *low = floor_int(at);
    *high = floor_int(at + 1.0f);
    *part = at - (f32)*low;
}
