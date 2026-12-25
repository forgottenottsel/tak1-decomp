#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A round spot that moves around in the field. */
typedef struct {
    f32 x;                  /* 0x00 */
    f32 y;                  /* 0x04 */
    u8 pad_08[8];
    f32 strength;           /* 0x10: negative = not in use */
    f32 fade;               /* 0x14 */
} Spot;

typedef struct {
    u8 pad_00[0x2ac];
    s32 spots;              /* 0x2ac */
    s32 pad_2b0;
    s32 count;              /* 0x2b4 */
    f32 range_squared;      /* 0x2b8 */
    u8 pad_2bc[0x20];
    f32 boost;              /* 0x2dc */
    u8 active;              /* 0x2e0 */
} SpotField;

typedef struct { f32 x, y; } Vec2;

static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }

static __inline__ void vec2_sub(Vec2 *out, const Vec2 *a, const Vec2 *b) {
    Vec2 r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    *out = r;
}

static __inline__ f32 length_squared(const Vec2 *v) { return v->x * v->x + v->y * v->y; }

static __inline__ const Spot *spot_at(const SpotField *self, s32 i) {
    return (const Spot *)PS2_PTR(i * (s32)sizeof(Spot) + self->spots);
}

/* How strongly the point (x, y) is covered by the field's spots; the field turns itself off when none is in use. */
f32 func_0027F1C0(SpotField *self, f32 unused, f32 x, f32 y) {
    Vec2 point;
    s32 i;
    u8 active;
    f32 best;

    (void)unused;
    if (!self->active) {
        return 0.0f;
    }
    active = 0;
    best = 0.0f;
    point.x = x;
    point.y = y;
    for (i = 0; i < self->count; i++) {
        const Spot *spot = spot_at(self, i);
        f32 range, distance;
        Vec2 offset;

        if (spot->strength < 0.0f) {
            continue;
        }
        active = 1;
        range = self->range_squared;
        vec2_sub(&offset, (const Vec2 *)(const void *)spot, &point);
        distance = length_squared(&offset);

        if (distance < range) {
            f32 closeness = (range - distance) * (1.0f / range);
            f32 strength = spot->strength;

            strength *= self->boost + 1.0f;

            if (strength > 1.0f) {
                strength = 1.0f - (strength - 1.0f);
            }
            best = larger(best, closeness * strength * spot->fade);
        }
    }
    self->active = active;
    return best;
}
