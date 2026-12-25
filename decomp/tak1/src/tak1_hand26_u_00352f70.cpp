#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_003534d0(void *self);
extern f32 av1_fn_00352e78(void *self);
extern f32 av1_fn_00352e30(void *self);
extern s32 av1_fn_00355de0(const void *view, ps2_u128 position, f32 *pan, f32 *volume, f32 width, f32 inner, f32 outer);
extern s32 av1_fn_003485f0(s32 barriers, ps2_u128 from, ps2_u128 to, f32 *x, f32 *y);
extern s32 av1_fn_003535e0(void *self);
extern f32 av1_fn_00355d10(ps2_u128 position, ps2_u128 velocity, ps2_u128 ear, ps2_u128 ear_velocity, f32 rate, f32 speed);
extern f32 av1_fn_0037d2f0(f32 x);
s32 func_00352F70(void *self, u32 now);
}

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 pad; s32 function; } Method;
typedef struct { f32 m[9]; } Matrix3;

typedef struct {
    s32 view;               /* 0x00: the matrix to the listener's space */
    u8 pad_04[0xc];
    ps2_u128 position;      /* 0x10 */
    u8 pad_20[0x10];
    ps2_u128 velocity;      /* 0x30 */
} Ear;

typedef struct { u8 pad_00[0xc0]; Method nearest_ear; } SceneMethods;
typedef struct { u8 pad_00[0x20]; s32 methods; /* 0x20: SceneMethods */ } Scene;

typedef struct {
    u8 pad_00[8];
    f32 radius;             /* 0x08: used by sounds that have none of their own */
    f32 width;              /* 0x0c */
    u8 pad_10[4];
    u8 has_doppler;         /* 0x14 */
    u8 pad_15[3];
    f32 sound_speed;        /* 0x18 */
    u8 pad_1c[4];
    s32 barriers;           /* 0x20 */
    u32 long_wait;          /* 0x24 */
    u32 short_wait;         /* 0x28 */
    u8 pad_2c[4];
} Settings;

enum { FIXED, ATTACHED, PLACED };

typedef struct {
    u8 pad_00[0x20];
    s32 scene;              /* 0x20: Scene */
    u8 pad_24[0x1c];
    Settings settings;      /* 0x40 */
    s32 mode;               /* 0x70 */
    Matrix3 rotation;       /* 0x74: when PLACED */
    s32 rotation_from;      /* 0x98: Matrix3, when ATTACHED */
    u8 pad_9c[4];
    ps2_u128 position;      /* 0xa0: when PLACED */
    s32 position_from;      /* 0xb0: ps2_u128, when ATTACHED */
    u8 pad_b4[0xc];
    s32 velocity_from;      /* 0xc0: ps2_u128 or 0 */
} Emitter;

typedef struct { u8 pad_00[0xc]; u32 rate; } Wave;
typedef struct { u8 pad_00[0x18]; s32 wave; /* 0x18: Wave */ } Voice;

typedef struct {
    u8 pad_00[8];
    s32 voice;              /* 0x08: Voice */
    u8 pad_0c[0x54];
    ps2_u128 offset;        /* 0x60: from the emitter */
    ps2_u128 speed;         /* 0x70 */
    s32 offset_from;        /* 0x80: ps2_u128 or 0 */
    s32 speed_from;         /* 0x84 */
    u8 pad_88[8];
    ps2_u128 position;      /* 0x90: in the world */
    ps2_u128 velocity;      /* 0xa0 */
    u8 pad_b0[8];
    f32 radius;             /* 0xb8 */
    f32 volume;             /* 0xbc */
    f32 pan;                /* 0xc0 */
    f32 pitch;              /* 0xc4 */
    f32 muffle_x;           /* 0xc8 */
    f32 muffle_y;           /* 0xcc */
    u32 next_test;          /* 0xd0 */
} Sound;

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * by->m[0] + y * by->m[3] + z * by->m[6], x * by->m[1] + y * by->m[4] + z * by->m[7],
                  x * by->m[2] + y * by->m[5] + z * by->m[8]);
}
static __inline__ ps2_u128 rotate_back(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * by->m[0] + y * by->m[1] + z * by->m[2], x * by->m[3] + y * by->m[4] + z * by->m[5],
                  x * by->m[6] + y * by->m[7] + z * by->m[8]);
}
static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ bool is_zero(f32 v) { return magnitude(v) < 1e-7f; }

#define VECTOR(address) ((const ps2_u128 *)PS2_PTR(address))
#define ROTATION(address) ((const Matrix3 *)PS2_PTR(address))

/* Takes a place given relative to the emitter to the world. */
static __inline__ ps2_u128 place_of(const Emitter *emitter, ps2_u128 v) {
    if (emitter->mode == FIXED) return v;
    if (emitter->mode == ATTACHED) return add(rotate(ROTATION(emitter->rotation_from), v), *VECTOR(emitter->position_from));
    if (emitter->mode == PLACED) return add(rotate(&emitter->rotation, v), emitter->position);
    return v;
}

/* The same for a speed. */
static __inline__ ps2_u128 speed_of(const Emitter *emitter, ps2_u128 v) {
    ps2_u128 r;
    if (emitter->mode == FIXED) {
        r = v;
    } else if (emitter->mode == ATTACHED) {
        r = rotate_back(ROTATION(emitter->rotation_from), v);
    } else if (emitter->mode == PLACED) {
        r = rotate_back(&emitter->rotation, v);
    }
#if !defined(__mips__)
    else r = v;
#endif
    if (emitter->velocity_from != 0) r = add(r, *VECTOR(emitter->velocity_from));
    return r;
}

static __inline__ const Ear *nearest_ear(const Scene *scene, ps2_u128 position) {
    const Method *method = &((const SceneMethods *)PS2_PTR(scene->methods))->nearest_ear;
    return (const Ear *)PS2_PTR(PS2_CALLFN(s32, (const void *, ps2_u128), method->function)((const u8 *)scene + method->this_offset, position));
}

/* Works out where a sound in the world is and how it is heard: pan, volume, pitch and what stands in between.
 * Returns whether it can be heard. */
s32 func_00352F70(void *object, u32 now) {
    Sound *self = (Sound *)object;
    if (self->offset_from != 0) self->offset = *VECTOR(self->offset_from);
    if (self->speed_from != 0) self->speed = *VECTOR(self->speed_from);

    const Emitter *emitter = (const Emitter *)PS2_PTR(av1_fn_003534d0(self));
    self->position = place_of(emitter, self->offset);
    self->velocity = speed_of(emitter, self->speed);

    const Ear *ear = nearest_ear((const Scene *)PS2_PTR(emitter->scene), self->position);
    const Settings *settings = &emitter->settings;
    f32 own = self->radius;
    f32 outer = is_zero(own) ? settings->radius : own;
    f32 inner = outer * av1_fn_00352e78(self);
    f32 width = settings->width;
    width *= 1.0f - av1_fn_00352e30(self);
    s32 heard = av1_fn_00355de0(PS2_PTR(ear->view), self->position, &self->pan, &self->volume, width, inner, outer);

    s32 barriers = settings->barriers;
    if (heard && barriers != 0) {
        if (now == 0 || self->next_test < now) {
            av1_fn_003485f0(barriers, self->position, ear->position, &self->muffle_x, &self->muffle_y);
            u32 wait = av1_fn_003535e0(self) ? settings->long_wait : settings->short_wait;
            if (wait != 0) self->next_test = now + wait;
        }
        heard = !is_zero(self->muffle_x);
    }
    if (!settings->has_doppler || self->voice == 0 || !heard) {
        self->pitch = 0.0f;
    } else {
        f32 rate = (f32)((const Wave *)PS2_PTR(((const Voice *)PS2_PTR(self->voice))->wave))->rate;
        f32 shifted = av1_fn_00355d10(self->position, self->velocity, ear->position, ear->velocity, rate, settings->sound_speed);
        self->pitch = av1_fn_0037d2f0(shifted / rate) * 39.863136f;
    }
    return heard;
}
