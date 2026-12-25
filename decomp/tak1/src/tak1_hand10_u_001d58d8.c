#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32, f32);
extern void av1_fn_001d4cb8(s32, s32);

typedef struct {
    u8 pad_000[0x298];
    s8 field_298;
    u8 pad_299[3];
    f32 turn;         /* 0x29c */
    f32 turn_rate;    /* 0x2a0 */
    u8 pad_2a4[0xc];
    f32 speed;        /* 0x2b0 */
    f32 speed_rate;   /* 0x2b4 */
    u8 pad_2b8[8];
    s32 drift_active; /* 0x2c0 */
    u8 pad_2c4[0xc];
    ps2_u128 drift;   /* 0x2d0 */
} Pose;

typedef struct {
    s32 owner;
    u8 pad_04[0x98];
    s32 pose;         /* 0x9c: Pose */
    u8 pad_a0[0x39];
    u8 landed;        /* 0xd9 */
    u8 pad_da[0x26];
    f32 turn_scale;   /* 0x100 */
    f32 speed_scale;  /* 0x104 */
    f32 speed_rate;   /* 0x108 */
    f32 turn_rate;    /* 0x10c */
} Rider;

typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;
    u8 pad_050[0x3d0];
    s32 perch;        /* 0x420 */
} Owner;

typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { s32 field_00; s32 vtable; } Perch;

/* What the perch reports: a height range and a place. */
typedef struct {
    f32 field_00;
    f32 low;
    f32 high;
    f32 field_0c;
    ps2_u128 position;
} Spot;

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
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

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

/* Squared length on the ground, height ignored. */
static __inline__ f32 ground_length_squared(ps2_u128 v) {
    ps2_u128 squares;
    f32 f;
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_VBCK(add, z, x, squares, squares, squares);
    PS2_VU0J_QMFC2(f, squares);
    return f;
}

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void pose_set_turn(Pose *pose, f32 turn, f32 rate) {
    pose->field_298 = 0;
    pose->turn = turn;
    pose->turn_rate = rate;
}

static __inline__ void pose_set_speed(Pose *pose, f32 speed, f32 rate) {
    pose->speed = speed;
    pose->speed_rate = rate;
}

static __inline__ void pose_set_drift(Pose *pose, const ps2_u128 *drift) {
    pose->drift_active = 1;
    pose->drift = *drift;
}

static __inline__ void pose_clear_drift(Pose *pose) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    pose->drift = zero;
    pose->drift_active = 0;
}

/* Still more than 0.2 away on the ground, with room of at least 1 between the two heights. */
static __inline__ s32 still_far(ps2_u128 offset, const Spot *spot) {
    s32 far_away = 0;
    if (ground_length_squared(offset) > 0.2f * 0.2f && spot->high - spot->low >= 1.0f) {
        far_away = 1;
    }
    return far_away;
}

#define POSE(self) ((Pose *)PS2_PTR((self)->pose))

/* Steers the rider towards its perch until it has landed there, then lets the stick turn it on the spot. */
void func_001D58D8(Rider *self, f32 turn, f32 speed) {
    Spot spot;
    ps2_u128 offset;
    s32 perch = ((const Owner *)PS2_PTR(self->owner))->perch;
    const Virtual *entry = (const Virtual *)PS2_PTR(((const Perch *)PS2_PTR(perch))->vtable + 0x10);

    PS2_CALLFN(void, (s32, Spot *), entry->code)(perch + entry->delta, &spot);
    if (!self->landed) {
        offset = vec_sub(spot.position, ((const Owner *)PS2_PTR(self->owner))->position);
        av1_fn_0037cdc8(vec_x(offset), vec_z(offset));
        if (still_far(offset, &spot) & 0xff) {
            vec_normalize(&offset);
            vec_scale(&offset, 2.0f);
            pose_set_drift(POSE(self), &offset);
            pose_set_turn(POSE(self), -turn * self->turn_scale, self->turn_rate);
        } else {
            pose_clear_drift(POSE(self));
            pose_set_turn(POSE(self), -turn * self->turn_scale, self->turn_rate);
            pose_set_speed(POSE(self), 0.0f, 0.1f);
            if (spot.high - spot.low < 1.0f) {
                self->landed = 1;
            }
        }
    } else {
        f32 size;
        av1_fn_001d4cb8(self->owner + 0x291c, 1);
        PS2_FPU_ABS_S(size, turn);
        if (size < 0.0001f) {
            turn = 0.0f;
        }
        pose_set_turn(POSE(self), -turn * self->turn_scale, self->turn_rate);
        pose_set_speed(POSE(self), speed * self->speed_scale, self->speed_rate);
    }
}
