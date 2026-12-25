#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be908(void *curve, u16 time, s32 key, f32 scale);

typedef struct {
    u16 time;
    s16 value;
} Key;

typedef struct {
    u16 count;       /* 0x00 */
    u16 current;     /* 0x02: the key that the last lookup ended at */
    s32 keys;        /* 0x04: Key[] */
    f32 value;       /* 0x08: result of the last lookup */
    u16 time;        /* 0x0c: time of the last lookup */
} Curve;

#define KEYS(c) ((const Key *)PS2_PTR((c)->keys))

/* Value of a curve at a time. The search starts at the key that the last lookup found. */
f32 func_002BE990(Curve *c, u16 time, f32 scale) {
    u32 i;
    s32 j;
    if (time >= KEYS(c)[c->count - 1].time) {
        return (f32)KEYS(c)[c->count - 1].value * scale;
    }
    if (time <= KEYS(c)[0].time) {
        return (f32)KEYS(c)[0].value * scale;
    }
    if (time == c->time) {
        return c->value;
    }
    if (time >= KEYS(c)[c->current].time) {
        for (i = c->current; i < (u32)(c->count - 1); i++) {
            if (KEYS(c)[i].time == time) {
                c->current = (u16)i;
                c->value = (f32)KEYS(c)[i].value * scale;
                break;
            }
            if (KEYS(c)[i + 1].time == time) {
                c->current = (u16)(i + 1);
                c->value = (f32)KEYS(c)[i + 1].value * scale;
                break;
            }
            if (KEYS(c)[i + 1].time > time) {
                c->current = (u16)i;
                c->value = av1_fn_002be908(c, time, (s32)i, scale);
                break;
            }
        }
    } else {
        for (j = c->current - 1; j >= 0; j--) {
            if (KEYS(c)[j].time == time) {
                c->current = (u16)j;
                c->value = (f32)KEYS(c)[j].value * scale;
                break;
            }
            if (KEYS(c)[j + 1].time == time) {
                c->current = (u16)(j + 1);
                c->value = (f32)KEYS(c)[j + 1].value * scale;
                break;
            }
            if (KEYS(c)[j].time < time) {
                c->current = (u16)j;
                c->value = av1_fn_002be908(c, time, j, scale);
                break;
            }
        }
    }
    c->time = time;
    return c->value;
}
