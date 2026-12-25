#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x10]; f32 length; } Segment;
typedef struct {
    u8 pad000[0x4a0];
    s32 segment;       /* 0x4a0 */
    u8 pad4a4[0xc4];
    f32 start;         /* 0x568 */
} Mover;

static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }

/* Would n / d overflow? */
static __inline__ u8 bad_div(f32 n, f32 d) { u32 e = exponent(d); if (e != 0) return !(exponent(n) < e + 0x7f); return 1; }

/* The position along the segment, and the line rise / run + offset; a flat line when it would be too steep. */
void func_0019BE78(const Mover *self, f32 *along, f32 *slope, f32 *offset, f32 run, f32 rise, f32 factor, f32 value) {
    *along = (run - self->start) / ((const Segment *)PS2_PTR(self->segment))->length;
    if (bad_div(rise, run)) {
        *slope = 0.0f;
        *offset = 1.0f;
        return;
    }
    *slope = rise / run;
    *offset = value - factor * run;
    run *= run;
    if (bad_div(*offset, run)) {
        *slope = 0.0f;
        *offset = 1.0f;
        return;
    }
    *offset = *offset / run;
}
