#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x50]; f32 rotation[9]; u8 pad74[0x310]; f32 heading; } Actor;
typedef struct {
    s32 actor;           /* 0x0000 */
    u8 pad0004[0xf4c];
    u8 on_ground;        /* 0x0f50 */
    u8 pad0f51[0x67];
    f32 pitch;           /* 0x0fb8, degrees */
    f32 bank;            /* 0x0fbc, degrees */
} Board;
typedef struct { f32 sine, cosine; } SineCosine;

extern f32 av1_g_0042b860; /* degrees to radians */
extern f32 av1_g_0042b864; /* radians to degrees */
extern f32 av1_fn_0037cbc8(f32 cosine); /* acosf */
extern void av1_fn_002d24e0(const void *from, void *to, f32 degrees, f32 distance);

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))

static __inline__ f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    if (x < low) x = low;
    if (x > high) x = high;
    return x;
}
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void clear(ps2_u128 *v) { PS2_MMI_ZERO_NV(*v); }
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}
/* The rotation for a pitch about x, a heading about y and a bank about z. */
static __inline__ void set_rotation(f32 *m, ps2_u128 angles) {
    f32 sx, cx, sy, cy, sz, cz;
    sine_cosine(vec_x(angles), &sx, &cx);
    sine_cosine(vec_y(angles), &sy, &cy);
    sine_cosine(vec_z(angles), &sz, &cz);
    m[0] = cy * cz;
    m[1] = sz;
    m[2] = -sy * cz;
    m[3] = -cx * cy * sz + sx * sy;
    m[4] = cx * cz;
    m[5] = cx * sy * sz + sx * cy;
    m[6] = sx * cy * sz + cx * sy;
    m[7] = -sx * cz;
    m[8] = -sx * sy * sz + cx * cy;
}
/* The angle in degrees between the ground's normal and the level direction `degrees`. */
static __inline__ f32 ground_angle(ps2_u128 normal, ps2_u128 along) {
    return av1_fn_0037cbc8(clamp(vec_dot(normal, along), -1.0f, 1.0f)) * av1_g_0042b864;
}

/* Tilts the board to the ground it is on; with `smooth` the pitch moves at most 30 degrees a second. */
void func_001D0F98(Board *self, const ps2_u128 *normal, s32 smooth, f32 speed, f32 step) {
    f32 pitch, bank, change;

    (void)speed;
    if (self->on_ground) {
        ps2_u128 origin, along;
        f32 heading;

        clear(&origin);
        heading = ACTOR(self)->heading * av1_g_0042b864;

        av1_fn_002d24e0(&origin, &along, heading, 1.0f);
        PS2_VU0J_SETI_K(y, along, 0.0f);
        pitch = 90.0f - ground_angle(*normal, along);
        av1_fn_002d24e0(&origin, &along, heading + 90.0f, 1.0f);
        PS2_VU0J_SETI_K(y, along, 0.0f);
        bank = ground_angle(*normal, along) - 90.0f;
    } else {
        pitch = self->pitch;
        bank = self->bank;
    }
    change = self->pitch - pitch;
    if (smooth && absolute(change) > step * 30.0f) {
        pitch = change < 0.0f ? step * 30.0f : step * -30.0f;
        if (absolute(pitch) > absolute(change)) pitch = change;
        self->pitch = self->pitch + pitch;
    } else {
        self->pitch = pitch;
    }
    self->bank = bank;
    set_rotation(ACTOR(self)->rotation, vector(self->pitch * av1_g_0042b860, ACTOR(self)->heading, self->bank * av1_g_0042b860));
}
