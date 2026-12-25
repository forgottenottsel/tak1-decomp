#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 time, value; } Key;
/* Envelope over an emitter's life (0 to 1). */
typedef struct { f32 start; Key keys[2]; f32 end; f32 max; f32 min; u8 kind; u8 pad21[3]; } Curve;
typedef struct { u8 pad00[0x58]; Curve curves[1]; } EmitterType;
typedef struct { u8 pad00[0xc]; s32 type; u8 pad10[0x18]; f32 time_left; f32 rate; } Emitter;

enum { CURVE_BEZIER, CURVE_KEYS, CURVE_LINEAR, CURVE_CONSTANT };

/* Value of one of the emitter's curves at its current age, clamped to the curve's range. */
f32 func_002A7978(const Emitter *self, s32 index) {
    f32 rate = self->rate;
    f32 t = 1.0f - self->time_left * rate;
    const Curve *curve = &((const EmitterType *)PS2_PTR(self->type))->curves[index];
    f32 value;

    switch (curve->kind) {
    case CURVE_BEZIER: {
        f32 u = 1.0f - t;
        f32 p1 = curve->keys[0].value;
        f32 p0 = curve->start;
        value = u * u * u * p0 + u * u * t * p1 + u * (t * t) * curve->keys[1].value + t * t * t * curve->end;
        break;
    }
    case CURVE_KEYS: {
        const Key *first = &curve->keys[0];
        if (t < first->time) {
            value = curve->start + (first->value - curve->start) * t / first->time;
        } else {
            const Key *second = &curve->keys[1];
            if (t < second->time) {
                value = first->value + (second->value - first->value) * (t - first->time) / (second->time - first->time);
            } else {
                value = second->value + (curve->end - second->value) * (t - second->time) / (1.0f - second->time);
            }
        }
        break;
    }
    case CURVE_LINEAR:
        value = curve->start + (curve->end - curve->start) * t;
        break;
    case CURVE_CONSTANT:
        return curve->start;
    default:
        return 1.0f;
    }
    if (curve->max < value) return curve->max;
    if (value < curve->min) return curve->min;
    return value;
}
