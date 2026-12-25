/* Two-dimensional gradient noise. */
#include "ps2_types.h"

typedef struct { f32 x, y; } Gradient;
typedef struct {
    s32 order[0xa0c];     /* 0x0000: shuffled indices */
    Gradient gradients[1]; /* 0x2830: unit vectors */
} Noise;

#define OFFSET 4096.0f /* keeps the coordinates positive */
#define WRAP 0xff

static __inline__ f32 smooth(f32 t) { return t * t * (3.0f - 2.0f * t); }
static __inline__ f32 blend(f32 t, f32 a, f32 b) { return a + t * (b - a); }
static __inline__ f32 slope(const Gradient *g, f32 x, f32 y) { return x * g->x + y * g->y; }

/* Returns the noise value at a point: the slopes of the four corners around it, smoothly blended. */
f32 func_002718F8(const Noise *noise, f32 x, f32 y) {
    s32 whole_x, whole_y, column, row, next_column, next_row, first, second, corner00, corner10, corner01, corner11;
    f32 fx, fy, top, bottom;

    x += OFFSET;
    y += OFFSET;
    whole_x = (s32)x;
    whole_y = (s32)y;
    column = whole_x & WRAP;
    next_column = (column + 1) & WRAP;
    row = whole_y & WRAP;
    next_row = (row + 1) & WRAP;
    fx = x - (f32)whole_x;
    fy = y - (f32)whole_y;

    first = noise->order[column];
    second = noise->order[next_column];
    corner00 = noise->order[first + row];
    corner10 = noise->order[second + row];
    corner01 = noise->order[first + next_row];
    corner11 = noise->order[second + next_row];

    top = blend(smooth(fx), slope(&noise->gradients[corner00], fx, fy), slope(&noise->gradients[corner10], fx - 1.0f, fy));
    bottom = blend(smooth(fx), slope(&noise->gradients[corner01], fx, fy - 1.0f), slope(&noise->gradients[corner11], fx - 1.0f, fy - 1.0f));
    return blend(smooth(fy), top, bottom);
}
