#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Bone lengths of the leg, prepared once. */
typedef struct {
    u8 pad00[8];
    f32 hip;          /* 0x08 */
    s32 pad0c;
    f32 squash;       /* 0x10 */
    u8 pad14[0xc];
    f32 slope;        /* 0x20 */
    f32 short_axis;   /* 0x24 */
    f32 reach;        /* 0x28 */
} LegShape;

typedef struct {
    u8 pad000[0x4a0];
    s32 shape;        /* 0x4a0 */
    u8 pad4a4[0x58];
    f32 scale;        /* 0x4fc */
    f32 goal_x, goal_y; /* 0x500 */
    u8 pad508[0x58];
    s32 state;        /* 0x560: 0 bent, 1 just reached, 2 out of reach */
    f32 reach_squared; /* 0x564 */
    f32 axis;         /* 0x568 */
    f32 knee, foot_x, foot_y; /* 0x56c */
    u8 pad578[0x34];
    f32 last_x, last_y; /* 0x5ac */
} Leg;

extern "C" {
extern s32 av1_fn_002d1308(s32, void *, void *, void *, f32, f32, f32, f32, s32);
extern void av1_fn_0019be78(s32, void *, void *, void *, f32, f32, f32, f32);
}

static __inline__ f32 magnitude(f32 v) {
    f32 size;
    PS2_FPU_ABS_S(size, v);
    return size;
}

static __inline__ bool nearly_zero(f32 v) { return magnitude(v) < 1e-7f; }
static __inline__ bool same(f32 a, f32 b) { return nearly_zero(a - b); }

static __inline__ f32 square(f32 v) { return v * v; }

/* Largest of the `count` values. */
static __inline__ f32 largest(const f32 *values, s32 count) {
    f32 most = values[0];
    s32 i;
    for (i = 1; i < count; i++) {
        if (most < values[i]) most = values[i];
    }
    return most;
}

/* Solves where the knee goes so the foot reaches the goal: a quartic whose largest root is the bend. */
extern "C" void func_0019BF68(Leg *self) {
    f32 quartic[5];
    f32 roots[4], work[10];
    const LegShape *shape;
    f32 x, y, reach, distance, rise, tilt, height, foot, along, bend;
    s32 count;

    f32 scale;

    x = self->goal_x;
    y = self->goal_y;
    scale = self->scale;
    self->last_x = x;
    self->last_y = y;
    if (nearly_zero(scale)) {
        self->reach_squared = 0.0f;
        self->state = 2;
        return;
    }
    shape = (const LegShape *)PS2_PTR(self->shape);
    reach = square(scale * shape->reach);
    self->reach_squared = reach;
    along = x - shape->hip;
    height = shape->squash * along;
    distance = height * height + y * y;
    if (same(distance, reach)) {
        self->state = 1;
        return;
    }
    if (distance > reach) {
        self->state = 2;
        return;
    }
    self->state = 0;
    self->axis = scale * shape->short_axis;
    rise = shape->slope * along;
    foot = y + rise;
    tilt = rise * self->axis;
    quartic[4] = 1.0f;
    quartic[3] = 0.0f;
    quartic[2] = -(height * height) - foot * foot;
    quartic[1] = (tilt + tilt) * foot;
    quartic[0] = -tilt * tilt;
    count = av1_fn_002d1308(4, quartic, roots, work, 0.0f, 0.0f, 0.005f, 0.005f, 100);
    if (count == 0) {
        roots[0] = 0.0f;
        count = 1;
    }
    bend = largest(roots, count);
    av1_fn_0019be78(PS2_ADDR(self), &self->knee, &self->foot_x, &self->foot_y, bend, height, foot, tilt);
}
