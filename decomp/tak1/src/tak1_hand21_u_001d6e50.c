#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 height, slope, middle; } Drop;     /* a cubic from height down to the end */
typedef struct { f32 split, height, low, slope; } Rise;  /* a parabola up to split, then a cubic */
typedef struct {
    u8 pad000[0xec];
    f32 offset;          /* 0x0ec */
    f32 scale;           /* 0x0f0 */
    Drop drop;           /* 0x0f4: as set */
    Rise rise;           /* 0x100 */
    Drop drop_used;      /* 0x110: last one that gave a good curve */
    Rise rise_used;      /* 0x11c */
    f32 drop_square;     /* 0x12c: factors of the curves */
    f32 drop_cube;       /* 0x130 */
    f32 drop_start;      /* 0x134 */
    f32 rise_square;     /* 0x138 */
    f32 rise_cubic[4];   /* 0x13c */
    f32 origin;          /* 0x14c */
} Curves;

extern f32 av1_g_0042b848;   /* where both curves end */
extern f32 av1_gp_0042b84c;
extern s32 av1_fn_002d2410(f32 *matrix, f32 *values, s32 *order, f32 *work, s32 size, f32 smallest); /* solves equations */

static __inline__ u32 exponent(f32 f) { union { f32 f; u32 u; } b; b.f = f; return (b.u >> 23) & 0xff; }
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ void at_least(f32 *value, f32 limit) { if (*value < limit) *value = limit; }
static __inline__ void at_most(f32 *value, f32 limit) { if (*value > limit) *value = limit; }
static __inline__ f32 limit_to_end(f32 *value) {
    f32 now = *value, end = av1_g_0042b848;
    if (now > end) *value = end;
    return end;
}
static __inline__ void power_row(f32 *row, f32 x) {
    row[3] = 1.0f;
    row[2] = x;
    row[1] = x * x;
    row[0] = x * x * x;
}
static __inline__ void slope_row(f32 *row, f32 x) {
    row[3] = 0.0f;
    row[2] = 1.0f;
    row[1] = x + x;
    row[0] = x * (x * 3.0f);
}
static __inline__ f32 cubic_slope(const f32 *cubic, f32 x) { return (cubic[0] * (x * 3.0f) + 2.0f * cubic[1]) * x + cubic[2]; }

/* Finds the falling curve; the last good one stays when the new values give a bad one. */
static __inline__ void find_drop(Curves *self) {
    f32 end, square, den, bend, cube, sq, m;
    at_least(&self->drop.height, 0.0f);
    at_most(&self->drop.slope, 0.0f);
    at_least(&self->drop.middle, 0.0f);
    end = limit_to_end(&self->drop.middle);
    square = end * end;
    m = self->drop.middle;
    den = square * m * m * (m - end);
    bend = (self->drop.height - self->drop.slope) * m * m;
    sq = bend - square * self->drop.height;
    cube = square * end * self->drop.height - bend * m;
    if (!division_overflows(sq, den) && !division_overflows(cube, den)) {
        cube = cube / den;
        sq = sq / den;
        if (cube <= 0.0f && cube <= av1_gp_0042b84c * (sq * -3.0f)) {
            self->drop_square = sq;
            self->drop_cube = cube;
            self->drop_start = self->drop.height;
            self->drop_used.height = self->drop.height;
            self->drop_used.slope = self->drop.slope;
            self->drop_used.middle = self->drop.middle;
        }
    }
    self->drop.height = self->drop_used.height;
    self->drop.slope = self->drop_used.slope;
    self->drop.middle = self->drop_used.middle;
}
/* The same for the rising curve, whose cubic part is solved from four equations. */
static __inline__ void find_rise(Curves *self) {
    f32 highest, square;
    at_least(&self->rise.split, 0.0f);
    highest = limit_to_end(&self->rise.split);
    at_least(&self->rise.height, 0.0f);
    at_least(&self->rise.low, 0.0f);
    at_most(&self->rise.low, highest);
    at_least(&self->rise.slope, 0.0f);
    square = self->rise.split * self->rise.split;
    if (!division_overflows(self->rise.height, square)) {
        f32 matrix[4][4];
        f32 cubic[4];
        f32 work[4];
        s32 order[4];
        f32 end;
        square = self->rise.height / square;
        cubic[0] = self->rise.height;
        power_row(matrix[0], self->rise.split);
        power_row(matrix[1], self->rise.low);
        end = av1_g_0042b848;
        power_row(matrix[2], end);
        slope_row(matrix[3], self->rise.low);
        cubic[1] = self->rise.slope;
        cubic[2] = 0.0f;
        cubic[3] = 0.0f;
        if (av1_fn_002d2410(matrix[0], cubic, order, work, 4, 0.0001f)) {
            f32 end_slope = cubic_slope(cubic, end);
            if (2.0f * square * self->rise.split <= cubic_slope(cubic, self->rise.split) && end_slope <= 0.0f) {
                self->rise_square = square;
                self->rise_cubic[0] = cubic[0];
                self->rise_cubic[1] = cubic[1];
                self->rise_cubic[2] = cubic[2];
                self->rise_cubic[3] = cubic[3];
                self->rise_used.split = self->rise.split;
                self->rise_used.height = self->rise.height;
                self->rise_used.low = self->rise.low;
                self->rise_used.slope = self->rise.slope;
            }
        }
    }
    self->rise.split = self->rise_used.split;
    self->rise.height = self->rise_used.height;
    self->rise.low = self->rise_used.low;
    self->rise.slope = self->rise_used.slope;
    self->origin = -self->offset / self->scale;
}

/* Works out the factors of both curves after their settings have changed. */
void func_001D6E50(Curves *self) {
    find_drop(self);
    find_rise(self);
}
