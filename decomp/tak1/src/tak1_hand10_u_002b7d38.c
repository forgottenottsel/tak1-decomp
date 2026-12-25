#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 t;
    f32 value;
} Point;

typedef struct {
    f32 start;       /* 0x00: value at t = 0 */
    Point a;         /* 0x04 */
    Point b;         /* 0x0c */
    f32 end;         /* 0x14: value at t = 1 */
    f32 max;         /* 0x18 */
    f32 min;         /* 0x1c */
    u8 type;         /* 0x20 */
    u8 pad_21[3];
} Curve;

typedef struct {
    u8 pad_00[0x10];
    Curve curves[1]; /* 0x10 */
} CurveSet;

enum { CURVE_BEZIER, CURVE_SEGMENTS, CURVE_LINE, CURVE_CONSTANT };

/* Value of one of the curves at t (0 to 1), kept within the curve's limits. */
f32 func_002B7D38(const CurveSet *set, s32 index, f32 t) {
    const Curve *c = &set->curves[index];
    f32 value;
    switch (c->type) {
    case CURVE_BEZIER: {
        f32 p1 = c->a.value;
        f32 p0 = c->start;
        f32 p2 = c->b.value;
        f32 p3 = c->end;
        f32 s = 1.0f - t;
        value = s * s * s * p0 + s * (s * 3.0f) * t * p1 + s * (t * 3.0f) * t * p2 + t * t * t * p3;
        break;
    }
    case CURVE_SEGMENTS: {
        const Point *a = &c->a;
        if (t < a->t) {
            value = c->start + (a->value - c->start) * t / a->t;
        } else {
            const Point *b = &c->b;
            if (t < b->t) {
                value = a->value + (b->value - a->value) * (t - a->t) / (b->t - a->t);
            } else {
                value = b->value + (c->end - b->value) * (t - b->t) / (1.0f - b->t);
            }
        }
        break;
    }
    case CURVE_LINE:
        value = c->start + (c->end - c->start) * t;
        break;
    case CURVE_CONSTANT:
        return c->start;
    default:
        return 1.0f;
    }
    if (value > c->max) {
        return c->max;
    }
    if (value < c->min) {
        return c->min;
    }
    return value;
}
