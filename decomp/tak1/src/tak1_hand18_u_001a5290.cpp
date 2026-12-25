#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Pair {
    f32 x, y;
    Pair() {}
    Pair(f32 a, f32 b) : x(a), y(b) {}
};

typedef struct {
    u8 pad00[0x5c];
    f32 stiffness;  /* 0x5c */
    u8 pad60[0xc];
    f32 longest;    /* 0x6c: how far the held point can be pulled */
    f32 slack;      /* 0x70: square of the pull from which the rope brakes harder */
    u8 pad74[4];
    f32 load;       /* 0x78: weight that hangs on the rope, 0 for none */
    Pair offset;    /* 0x7c: how far the held point is pulled aside and up */
    Pair speed;     /* 0x84 */
    f32 length;     /* 0x8c: length of offset */
    f32 angle;      /* 0x90: angle of offset from straight down */
    u8 pad94[4];
    Pair old_offset; /* 0x98: both from the last step */
    Pair old_speed; /* 0xa0 */
    u8 pada8[0x30];
    Pair push;      /* 0xd8: outside force */
    u64 flags;      /* 0xe0: bit 2 while the rope keeps its length */
} Rope;

extern "C" {
extern f32 av1_gp_0042b844; /* two pi */
extern f32 av1_gp_00425584; /* 10: length the rope swings at */
extern f32 av1_gp_00425588; /* -1: braking along the rope */
extern f32 av1_gp_0042558c; /* -20: the same when it is pulled out far */
extern f32 av1_gp_00425590; /* -0.5: braking across the rope */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2f */
void func_001A5290(Rope *rope, f32 step);
}

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

static __inline__ f32 square_root(f32 v) {
    f32 r;
    PS2_FPU_SQRT_S(r, v);
    return r;
}

static inline Pair operator+(const Pair &a, const Pair &b) { Pair r; r.x = a.x + b.x; r.y = a.y + b.y; return r; }
static inline Pair operator-(const Pair &a, const Pair &b) { Pair r; r.x = a.x - b.x; r.y = a.y - b.y; return r; }
static inline Pair operator*(const Pair &a, f32 by) { Pair r; r.x = a.x * by; r.y = a.y * by; return r; }
static inline f32 dot(const Pair &a, const Pair &b) { return a.x * b.x + a.y * b.y; }
static inline f32 length_of(const Pair &a) { return square_root(dot(a, a)); }
static inline void scale(Pair &a, f32 by) { a.x *= by; a.y *= by; }
static inline void take(Pair &a, const Pair &b) { a.x -= b.x; a.y -= b.y; }

/* The part of v that points along a direction. */
static inline Pair along(const Pair &v, const Pair &way) { return way * dot(way, v) * (1.0f / dot(way, way)); }

/* A direction turned by a quarter. */
static inline Pair perpendicular(const Pair &a) { return Pair(a.y, -a.x); }
static inline f32 angle_of(const Pair &a) { return av1_fn_0037cdc8(a.x, -a.y); }
static inline void set_by_angle(Pair &a, f32 angle, f32 length) { a.x = sine(angle) * length; a.y = -cosine(angle) * length; }

static inline void clear(Pair &a) { a.x = a.y = 0.0f; }

/* Whether the swinging rope is held at its fixed length. */
static inline s32 keeps_length(const Rope *rope) { return (u8)(rope->flags >> 2) & 1; }

/* Moves the held point of a hanging rope by one step. */
void func_001A5290(Rope *rope, f32 step) {
    if (step == 0.0f) return;
    if (rope->load == 0.0f) {
        f32 rate = av1_gp_0042b844 * 4.0f;
        f32 pull = rate * rate * step;
        f32 part = 1.0f / ((rate * -0.6f + pull) * step + 1.0f);

        rope->speed = (rope->old_speed - rope->old_offset * pull) * part;
        rope->offset = rope->old_offset + rope->speed * step;
        rope->length = length_of(rope->offset);
    } else {
        Pair spring = rope->old_offset * -rope->stiffness;
        Pair weight(0.0f, rope->load * -9.8f);
        Pair brake;
        Pair sway;
        f32 far = dot(rope->old_offset, rope->old_offset);
        f32 size;
        f32 fit;

        if (far != 0.0f && dot(rope->old_speed, rope->old_speed) != 0.0f) {
            Pair out = along(rope->old_speed, rope->old_offset);

            brake = out * av1_gp_00425588;
            Pair side = perpendicular(rope->old_offset);
            Pair across = along(rope->old_speed, side);

            sway = across * av1_gp_00425590;
            if (rope->slack < far && dot(out, rope->old_offset) > 0.0f) {
                brake = out * av1_gp_0042558c;
            }
        } else {
            clear(brake);
            clear(sway);
        }
        Pair force = spring + weight + brake + sway + rope->push;

        if (far == 0.0f || !keeps_length(rope)) {
            size = av1_gp_00425584;
        } else {
            size = length_of(rope->old_offset);
            scale(rope->old_offset, av1_gp_00425584 / size);
        }
        rope->speed = rope->old_speed + force * step;
        rope->offset = rope->old_offset + rope->speed * step;
        fit = size / av1_gp_00425584;
        scale(rope->old_offset, fit);
        scale(rope->offset, fit);
        rope->length = length_of(rope->offset);
        rope->angle = angle_of(rope->offset);
        if (rope->longest < rope->length) {
            rope->length = rope->longest;
            set_by_angle(rope->offset, rope->angle, rope->length);
            if (rope->length != 0.0f) {
                take(rope->speed, along(rope->speed, rope->offset));
            }
        }
    }
}
