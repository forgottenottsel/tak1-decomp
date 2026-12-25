#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* what Jump.value means */
enum { JUMP_SPEED = 1, JUMP_ABOVE_TARGET = 3, JUMP_ABOVE_HIGHER = 4 };

typedef struct {
    ps2_u128 target; /* 0x00 */
    s32 kind;        /* 0x10 */
    f32 value;       /* 0x14: take-off speed, or height of the jump */
} Jump;

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position; /* 0x40 */
    u8 pad0050[0x30];
    ps2_u128 velocity; /* 0x80 */
    u8 pad0090[0x290];
    f32 gravity;       /* 0x320 */
} Actor;

typedef struct { s32 actor; } Mover;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))

extern void av1_fn_001b5000(void *self, const void *target, f32 speed);

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ ps2_u128 splat(f32 s) { ps2_u128 r; PS2_VU0J_QMTC2(r, s); return r; }
static __inline__ ps2_u128 sub_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, x, x, r, a, b); return r; }
static __inline__ ps2_u128 sub_y(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, y, y, r, a, b); return r; }
static __inline__ ps2_u128 sub_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, z, z, r, a, b); return r; }
static __inline__ ps2_u128 mul_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, x, x, r, a, b); return r; }
static __inline__ ps2_u128 mul_y(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, y, x, r, a, b); return r; }
static __inline__ ps2_u128 mul_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, z, x, r, a, b); return r; }
static __inline__ ps2_u128 add_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(add, x, x, r, a, b); return r; }
static __inline__ f32 square_root(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }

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

/* Reads the x lane. The result goes through a pointer, as in the original: gcc then reloads the actor and the target. */
static __inline__ void get_x(f32 *out, ps2_u128 v) {
    f32 f;
    PS2_VU0J_QMFC2(f, v);
    *out = f;
}
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) {
    ps2_u128 xz, r;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(r, y, xz);
    return r;
}
static __inline__ s32 is_below(ps2_u128 a, ps2_u128 b) { return vec_y(a) < vec_y(b); }


static __inline__ s32 target_is_higher(const Mover *self, const Jump *jump) {
    u8 higher = is_below(ACTOR(self)->position, jump->target);
    return higher;
}

/* Gives the actor the velocity that carries it to the jump's target, and turns it that way. Returns 0 when the target is too
 * high to reach. */
s32 func_001B4DF8(Mover *self, const Jump *jump) {
    Actor *actor;
    f32 speed, gravity, root, time;

    if (jump->kind == JUMP_SPEED) {
        speed = jump->value;
    } else {
        f32 height = jump->value;
        if (jump->kind == JUMP_ABOVE_TARGET || (jump->kind == JUMP_ABOVE_HIGHER && target_is_higher(self, jump))) {
            height += vec_y(sub_y(jump->target, ACTOR(self)->position));
        }
        if (height < 0.0f) return 0;
        speed = square_root(2.0f * ACTOR(self)->gravity * height);
    }
    actor = ACTOR(self);
    gravity = actor->gravity;
    root = lane_x(add_x(splat(speed * speed), mul_y(splat(2.0f * gravity), sub_y(actor->position, jump->target))));
    if (root < 0.0f) return 0;
    time = (speed + square_root(root)) / gravity;
    if (!division_overflows(1.0f, time)) {
        time = 1.0f / time;
    } else {
        time = 0.0f;
    }
    {
        f32 x, z;
        get_x(&x, mul_x(splat(time), sub_x(jump->target, ACTOR(self)->position)));
        get_x(&z, mul_z(splat(time), sub_z(jump->target, ACTOR(self)->position)));
        ACTOR(self)->velocity = vec_pack(x, speed, z);
    }
    av1_fn_001b5000(self, &jump->target, 1000.0f);
    return 1;
}
