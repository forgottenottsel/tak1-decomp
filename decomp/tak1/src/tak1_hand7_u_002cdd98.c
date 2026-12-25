#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define SAMPLES 9
#define SAMPLE_STEP (1.0f / 9.0f)

/* A curve key and the two handles that shape the segment up to the next key. */
typedef struct {
    f32 time, value;
    f32 out_time, out_value;
    f32 in_time, in_value;
} CurveKey;

typedef struct {
    s32 pad[4];
    s32 last;
    f32 start;
    f32 end;
    CurveKey keys[1];
} Curve;

typedef struct {
    s32 curve;
    s32 key;
    f32 times[SAMPLES + 1]; /* time at evenly spaced points of the current segment */
    s32 sample;
    u8 sampled;
} CurvePlayer;

static __inline__ f32 bezier(f32 t, f32 p0, f32 p1, f32 p2, f32 p3) {
    f32 s = 1.0f - t;
    return s * s * s * p0 + s * s * (t * 3.0f) * p1 + s * (t * t * 3.0f) * p2 + t * t * t * p3;
}

#define KEY(p) ((CurveKey *)PS2_PTR((p)->key))

/* Value of the curve at `time`. Moves to the segment holding `time`, samples its time axis once, then interpolates. */
f32 func_002CDD98(CurvePlayer *p, f32 time) {
    Curve *curve = (Curve *)PS2_PTR(p->curve);
    s32 i;
    f32 u;

    if (time <= curve->start) {
        return curve->keys[0].value;
    }
    if (curve->end <= time) {
        return curve->keys[curve->last].value;
    }
    if (time < KEY(p)->time) {
        p->sampled = 0;
        p->key = PS2_ADDR(&curve->keys[0]);
    }
    if (KEY(p)[1].time < time) {
        CurveKey *key;
        do {
            key = KEY(p);
            p->sampled = 0;
            p->key = PS2_ADDR(key + 1);
        } while (key[2].time < time);
    }
    if (!p->sampled) {
        f32 t = SAMPLE_STEP;
        p->times[0] = KEY(p)[0].time;
        p->times[SAMPLES] = KEY(p)[1].time;
        for (i = 1; i < SAMPLES; i++) {
            p->times[i] = bezier(t, KEY(p)[0].time, KEY(p)[0].out_time, KEY(p)[0].in_time, KEY(p)[1].time);
            t += SAMPLE_STEP;
        }
        p->sample = 0;
        p->sampled = 1;
    }
    while (p->times[p->sample + 1] < time) {
        p->sample++;
    }
    u = (f32)p->sample * SAMPLE_STEP +
        (time - p->times[p->sample]) / (p->times[p->sample + 1] - p->times[p->sample]) * SAMPLE_STEP;
    return bezier(u, KEY(p)[0].value, KEY(p)[0].out_value, KEY(p)[0].in_value, KEY(p)[1].value);
}
