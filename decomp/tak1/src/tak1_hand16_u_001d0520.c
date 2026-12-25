#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define NOTHING_BELOW 5000.0f

typedef struct {
    s32 mode;    /* 0x00 */
    s32 submode; /* 0x04 */
} State;

typedef struct {
    s32 rider; /* 0x0000 */
    u8 pad0004[0xf4c];
    u8 grounded; /* 0x0f50 */
    u8 pad0f51[3];
    s32 surfaces; /* 0x0f54 */
    u8 locked; /* 0x0f58 */
    u8 pad0f59;
    u8 skidding; /* 0x0f5a */
    u8 forceSkid; /* 0x0f5b */
    u8 pad0f5c[0x58];
    f32 push; /* 0x0fb4 */
    u8 pad0fb8[8];
    f32 turn; /* 0x0fc0 */
    u8 pad0fc4[8];
    f32 grip; /* 0x0fcc */
    f32 topSpeed; /* 0x0fd0 */
    u8 pad0fd4[0x10];
    f32 leaveHeight; /* 0x0fe4 */
    u8 pad0fe8[0x58];
    f32 turnRate; /* 0x1040 */
    u8 pad1044[0xc];
    State state; /* 0x1050 */
    u8 pad1058[0x1a8];
    ps2_u128 speed; /* 0x1200 */
    u8 pad1210[0xe0];
    f32 heights[4]; /* 0x12f0: height above the ground, oldest last */
} Vehicle;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position; /* 0x40 */
} Rider;

typedef struct {
    s32 field_00;
    s32 found; /* 0x04 */
    u8 pad08[0x18];
    ps2_u128 normal; /* 0x20 */
    u8 pad30[2];
    u8 surface; /* 0x32 */
    u8 pad33[0xd];
} Hit;

typedef struct {
    u8 pad00[4];
    f32 grip; /* 0x04 */
    u8 pad08[0xc];
    f32 push; /* 0x14 */
} Surface;

extern f32 av1_g_0042b860; /* degrees to radians */
extern s32 av1_gp_00426fb8;
extern ps2_u128 av1_fn_001cdeb8(void *self, s32 a);
extern s32 av1_fn_001ce0b8(void *self, ps2_u128 position, ps2_u128 up, void *hit, f32 *depth, s32 flags);
extern s32 av1_fn_001cedc8(void *self, void *hit);
extern s32 av1_fn_001cee30(void *self, void *hit);
extern void *av1_fn_001fe190(s32 table, s32 group, s32 surface);

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 abs_f(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }

static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

static __inline__ f32 radians(f32 degrees) { return av1_g_0042b860 * degrees; }

typedef struct { u8 yes; } Answer;

/* Whether the slope between a normal and straight up is less than an angle in degrees. */
static __inline__ Answer is_flatter(ps2_u128 normal, ps2_u128 up, f32 angle) {
    Answer flatter;
    flatter.yes = 1;
    if (!(vec_dot(normal, up) > cosine(radians(angle)))) flatter.yes = 0;
    return flatter;
}

static __inline__ s32 is_busy(const State *state) { return state->submode; }

/* Decides whether a vehicle is on the ground and whether it skids, and takes its grip and top speed from the surface. */
void func_001D0520(Vehicle *self, f32 dt) {
    Hit hit;
    f32 depth;
    s32 found;
    State *state;

    hit.found = 0;
    found = av1_fn_001ce0b8(self, ((const Rider *)PS2_PTR(self->rider))->position, vec(0.0f, 1.0f, 0.0f), &hit, &depth, 0);
    if (found && av1_fn_001cedc8(self, &hit) && !is_busy(&self->state)) {
        self->skidding = 1;
    } else {
        self->skidding = 0;
    }
    if (self->forceSkid) self->skidding = 1;

    state = &self->state;
    if (self->grounded) {
        s32 leaves = 1;
        f32 newest = self->heights[3], h2 = self->heights[2], h1 = self->heights[1], h0 = self->heights[0];
        f32 limit = self->leaveHeight;
        ps2_u128 speed = self->speed;
        f32 drop = depth;
        s32 mode = self->state.mode;
        s32 held;
        s32 i;

        for (i = 0; i < 3; i++) {
            if (self->heights[i] < NOTHING_BELOW && self->heights[i] < self->heights[3]) leaves = 0;
        }
        if ((h2 - newest) * 0.5f + (h1 - newest) * 0.35f + (h0 - newest) * 0.15f < limit && newest < 0.5f && self->locked) {
            leaves = 0;
        }
        if (abs_f(lane_x(speed)) < 2.0f) leaves = 0;
        held = abs_f(lane_x(speed)) < 10.0f && self->forceSkid;
        if (held) leaves = 0;
        if (drop > 1.0f) leaves = 1;
        if (mode == 3) leaves = 1;
        if (found && !av1_fn_001cee30(self, &hit) && !is_busy(state)) leaves = 1;
        if (leaves && !is_busy(state)) self->grounded = 0;
    } else if (!(self->state.mode == 1 && is_busy(state))) {
        if (found && depth < 0.0f && vec_dot(av1_fn_001cdeb8(self, 0), hit.normal) <= 0.0f) {
            ps2_u128 up;
            s32 lands = 0;

            if (av1_fn_001cee30(self, &hit)) lands = 1;
            up = vec(0.0f, 1.0f, 0.0f);
            if (lands && (!self->skidding || is_flatter(hit.normal, up, 85.0f).yes)) self->grounded = 1;
        }
        if (self->state.mode == 2) self->grounded = 1;
    }

    if (self->grounded && self->state.mode != 2 && found) {
        f32 before = self->topSpeed;
        const Surface *surface = (const Surface *)av1_fn_001fe190(av1_gp_00426fb8, self->surfaces, hit.surface);
        f32 turning, least;

        self->grip = surface->grip;
        self->push = surface->push;
        self->topSpeed = (self->grip - 0.25f) * ((self->push * 0.05f - self->push) * 0.12903226f) + self->push;
        if (self->topSpeed < 1.0f) self->topSpeed = 1.0f;
        turning = self->turnRate * self->turn;
        least = radians(60.0f);
        if (turning > least) {
            self->topSpeed = (turning - least) / (radians(180.0f) - least) * (self->topSpeed * 0.16666667f - self->topSpeed) +
                             self->topSpeed;
        }
        if (self->topSpeed > before && self->topSpeed - before > dt * 5.0f) {
            self->topSpeed = before + dt * 5.0f;
        }
    }
}
