#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c824[];
extern void av1_fn_001b0088(void *self, s32 mode);
extern void av1_fn_001b00e0(void *self, f32 rate);

typedef struct {
    s32 type;             /* 0x000 */
    u8 pad_004[0x264];
    s32 kind;             /* 0x268 */
    u8 pad_26c[0xb4];
    s32 pose;             /* 0x320 */
    u8 pad_324[0x5c];
    s32 rider;            /* 0x380 */
    u8 pad_384[0xc6c];
    s32 held;             /* 0xff0 */
} Actor;

typedef struct {
    u8 pad_000[0x32c];
    s32 state;            /* 0x32c */
    u8 pad_330[0xfc];
    s32 actors[0xe87];    /* 0x42c: Actor, one for each state */
    s32 model;            /* 0x3e48: Actor */
} Player;

typedef struct {
    u8 pad_000[0x10];
    s32 player;           /* 0x010: Player */
    u32 flags;            /* 0x014 */
    u8 pad_018[0x28];
    ps2_u128 position;    /* 0x040 */
    u8 pad_050[0xa8];
    u32 options;          /* 0x0f8 */
    u8 pad_0fc[0x14];
    f32 pitch;            /* 0x110 */
    u8 pad_114[0x18];
    f32 distance;         /* 0x12c */
    f32 acceleration;     /* 0x130 */
    f32 speed;            /* 0x134 */
    f32 max_speed;        /* 0x138 */
    u8 pad_13c[8];
    f32 threshold;        /* 0x144 */
    u8 pad_148[0x11];
    u8 close;             /* 0x159 */
    u8 riding;            /* 0x15a */
    u8 locked;            /* 0x15b */
} Follower;

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 f;
    PS2_MMI_PROT3W_W1_NV(f, v);
    return f;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ f32 vec_magnitude(ps2_u128 v) {
    f32 f;
    s32 bits = vec_length(v);
    PS2_FPU_MTC1(f, bits);
    return f;
}

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

static __inline__ void limit(f32 *value, f32 max) {
    if (*value >= max) {
        *value = max;
    }
}

static __inline__ u8 in_pose(const Actor *actor, s32 pose) {
    return actor->pose == pose;
}

static __inline__ s32 is_less(f32 a, f32 b) {
    s32 less = 1;
    if (!(a < b)) {
        less = 0;
    }
    return less;
}

/* Moves a camera towards target at its own speed, and stops it once it is near. The result is written to target. */
void func_001AE660(Follower *self, ps2_u128 *target, f32 dt, f32 scale) {
    u8 falls_short;
    Player *player = (Player *)PS2_PTR(self->player);
    s32 state = player->state;
    const Actor *actor = (const Actor *)PS2_PTR(player->actors[state]);
    const Player *owner;
    ps2_u128 way, direction, step;
    f32 distance, left, speed;
    u8 kind_match;
    self->riding = 0;
    if (state == 3) {
        const Actor *rider = (const Actor *)PS2_PTR(actor->rider);
        if (rider != 0 && rider->kind == 12) {
            self->riding = 1;
        }
    }
    way = self->position;
    way = vec_sub(*target, way);
    direction = way;
    vec_normalize(&direction);
    distance = self->distance;
    kind_match = 0;
    left = vec_magnitude(way);
    owner = (const Player *)PS2_PTR(self->player);
    if (self->close != 0 && state == 9) {
        const Actor *held = (const Actor *)PS2_PTR(((const Actor *)PS2_PTR(owner->actors[owner->state]))->held);
        if (held != 0 && (held->type & av1_g_0042c824[0]) == av1_gp_0042c820) {
            kind_match = held->kind == 0x37;
        }
    }
    if (left < __builtin_fabsf(self->threshold) && distance < 0.5f && !(self->flags & 0xa0200) &&
        (state != 3 || self->riding != 0) && state != 5 && state != 1 && state != 4 && self->close != 0 && kind_match == 0 &&
        !in_pose((const Actor *)PS2_PTR(owner->model), 0x18)) {
        av1_fn_001b0088(self, 1);
    } else if (!(self->options & 4) || (self->flags & 0x200)) {
        if (self->speed < self->max_speed) {
            self->speed += dt * self->acceleration;
        }
        if (state != 3 || self->riding != 0) {
            if (distance < 14.5f) {
                limit(&self->speed, 14.5f);
            }
            if (self->speed > self->max_speed) {
                self->speed = self->max_speed;
            }
        } else if ((self->flags & 0x180040) && self->locked == 0) {
            av1_fn_001b0088(self, 1);
            av1_fn_001b00e0(self, 6.0f);
        } else {
            av1_fn_001b00e0(self, 35.0f);
        }
    }
    if (distance < self->max_speed && __builtin_fabsf(self->pitch) < __builtin_fabsf(self->threshold) &&
        vec_y(direction) < 0.8f) {
        speed = self->speed;
    } else {
        speed = self->speed + self->speed;
    }
    speed *= scale * dt;
    step = vec_scaled(direction, speed);
    falls_short = is_less(vec_magnitude(step), left);
    if (falls_short) {
        *target = vec_add(self->position, step);
    }
}
