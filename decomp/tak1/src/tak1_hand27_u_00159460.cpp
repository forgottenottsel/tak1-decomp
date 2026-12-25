/* Built with -fno-regmove, as its neighbours 0x154e40 and 0x155040 (the lane setters keep a copy there). */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0032d7c8(void *self, f32 step);
extern f32 av1_fn_00159f20(const void *self); /* height of the ground below */
extern void av1_fn_00288c40(s32 model, const void *position);
extern void av1_fn_00288e98(s32 model, const void *angles);
extern f32 av1_fn_002c5f30(void *random); /* 0 to 1 */
extern s32 av1_fn_00331bd8(const void *axes, void *angles); /* the angles of a rotation */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */
extern u8 av1_g_0042cdf0[8]; /* the random numbers */
extern u8 av1_g_0043f9a0[]; /* the clock */
extern u8 av1_gp_00423406;  /* whether a swarm turned its sound up */
extern f32 av1_gp_0042c458; /* how long until it is turned down again */
extern s32 av1_gp_0042c45c; /* whether that time was set up */
}

static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ bool same_sign(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    if (a > 0.0f && b > 0.0f) return true;
    return false;
}
static __inline__ f32 magnitude(const f32 &x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
/* Is a height below the ground? y points down. */
static __inline__ bool is_below(f32 y, f32 ground) { return y > ground; }
/* Is a number further from 0 than `limit`? */
static __inline__ bool is_beyond(f32 x, f32 limit) { return magnitude(x) > limit; }
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

/* A point or a direction. */
class Vector {
public:
    ps2_u128 v;

    Vector() {}
    Vector(ps2_u128 value) { v = value; }
    f32 x() const { f32 f; PS2_MMI_W0_F(f, v); return f; }
    f32 y() const { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
    f32 z() const { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
    void set_x(f32 to) { ps2_u128 q = v; PS2_VU0J_SETI_K(x, q, to); v = q; }
    void set_y(f32 to) { ps2_u128 q = v; PS2_VU0J_SETI_K(y, q, to); v = q; }
    void set_z(f32 to) { ps2_u128 q = v; PS2_VU0J_SETI_K(z, q, to); v = q; }
    Vector operator+(const Vector &by) const { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, v, by.v); return r; }
    Vector operator-(const Vector &by) const { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, v, by.v); return r; }
    void operator+=(const Vector &by) { *this = *this + by; }
    /* One lane less the same lane of another vector, or times a number. */
    void take_x(const Vector &by) { ps2_u128 q = v, r; PS2_VU0J_VBC(sub, x, x, r, q, by.v); PS2_VU0J_VBCK_VF0(add, x, x, q, r); v = q; }
    void take_y(const Vector &by) { ps2_u128 q = v, r; PS2_VU0J_VBC(sub, y, y, r, q, by.v); PS2_VU0J_VBCK_VF0(add, y, y, q, r); v = q; }
    void take_z(const Vector &by) { ps2_u128 q = v, r; PS2_VU0J_VBC(sub, z, z, r, q, by.v); PS2_VU0J_VBCK_VF0(add, z, z, q, r); v = q; }
    void scale_x(f32 by) { ps2_u128 q = v, k; PS2_VU0J_QMTC2(k, by); PS2_VU0J_VBC(mul, x, x, k, q, k); PS2_VU0J_VBCK_VF0(add, x, x, q, k); v = q; }
    void scale_y(f32 by) { ps2_u128 q = v, k; PS2_VU0J_QMTC2(k, by); PS2_VU0J_VBC(mul, y, x, k, k, q); PS2_VU0J_VBCK_VF0(add, x, y, q, k); v = q; }
    void scale_z(f32 by) { ps2_u128 q = v, k; PS2_VU0J_QMTC2(k, by); PS2_VU0J_VBC(mul, z, x, k, k, q); PS2_VU0J_VBCK_VF0(add, x, z, q, k); v = q; }
};

template <class T> class Array {
    s32 items;               /* 0x00 */
    s32 count;               /* 0x04 */
    s32 room;                /* 0x08 */
    s32 growth;              /* 0x0c */
    u8 is_cleared;           /* 0x10 */
public:
    s32 length() const { return count; }
    T &operator[](s32 i) { return ((T *)PS2_PTR(items))[i]; }
};

struct Method { s16 delta; s16 index; s32 fn; };
struct SoundTable {
    u8 pad00[0x78];
    Method set_volume;       /* 0x78 */
    u8 pad80[0x30];
    Method update;           /* 0xb0 */
};
class Sound {
public:
    s32 unk00;
    s32 playing;             /* 0x04 */
    u8 pad08[8];
    f32 distance;            /* 0x10 */
    u8 pad14[8];
    f32 volume;              /* 0x1c */
    u8 pad20[0x5c];
    s32 table;               /* 0x7c */
};
struct Clock {
    u8 pad00[0x1c];
    f32 step;                /* 0x1c */
    u8 pad20[0x1c];
    s32 is_running;          /* 0x3c */
};
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

/* A swarm: a number of small models that fly round one point. */
struct Swarm {
    u8 pad000[0x40];
    Vector position;         /* 0x040 */
    f32 axes[9];             /* 0x050 */
    u8 pad074[0x42c];
    Sound sound;             /* 0x4a0 */
    u8 is_heard;             /* 0x520 */
    u8 pad521[0x43];
    Array<Vector> positions; /* 0x564 */
    Array<s32> models;       /* 0x578 */
    Array<Vector> offsets;   /* 0x58c */
    Array<Vector> velocities; /* 0x5a0 */
    Array<f32> phases;       /* 0x5b4 */
    u8 pad5c8[0x38];
    f32 reach;               /* 0x600: a member turns round beyond it */
    f32 far_distance;        /* 0x604 */
    u8 is_far;               /* 0x608 */
    u8 pad609[3];
    f32 far_volume;          /* 0x60c */
    f32 far_time;            /* 0x610 */
    s32 state;               /* 0x614 */
};

static __inline__ void sound_set_volume(s32 table, Sound *sound, f32 to) {
    const Method *method = &((const SoundTable *)PS2_PTR(table))->set_volume;
    PS2_CALLFN(void, (s32, f32), method->fn)(PS2_ADDR(sound) + method->delta, to);
}
static __inline__ void sound_update(s32 table, Sound *sound) {
    const Method *method = &((const SoundTable *)PS2_PTR(table))->update;
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(sound) + method->delta);
}

static __inline__ f32 random_part(void) { return av1_fn_002c5f30(av1_g_0042cdf0) * 0.001f - 0.0005f; }

/* Moves the members of a swarm, and makes it louder for a while when it gets far away. */
extern "C" void func_00159460(Swarm *self, f32 step) {
    s32 i;
    f32 ground;
    av1_fn_0032d7c8(self, step);
    if (!CLOCK->is_running) return;
    ground = av1_fn_00159f20(self);
    for (i = 0; i < self->models.length(); i++) {
        Vector angles;
        Vector old = self->positions[i];
        self->positions[i] = self->position + self->offsets[i];
        if (is_below(self->positions[i].y(), ground)) self->positions[i].set_y(ground - 0.3f);
        av1_fn_00288c40(self->models[i], &self->positions[i]);
        Vector way = old - self->positions[i];
        (void)av1_fn_0037cdc8(way.x(), way.z());
        self->phases[i] += CLOCK->step;
        av1_fn_00331bd8(self->axes, &angles);
        angles.set_x(wrap_angle(angles.x()));
        angles.set_y(wrap_angle(angles.y()));
        angles.set_z(wrap_angle(angles.z()));
        av1_fn_00288e98(self->models[i], &angles);
        self->offsets[i] += self->velocities[i];
        if (is_beyond(self->offsets[i].x(), self->reach)) {
            if (same_sign(self->offsets[i].x(), self->velocities[i].x())) {
                self->offsets[i].take_x(self->velocities[i]);
                self->velocities[i].scale_x(-0.01f);
            }
        }
        if (is_beyond(self->offsets[i].y(), self->reach)) {
            if (same_sign(self->offsets[i].y(), self->velocities[i].y())) {
                self->offsets[i].take_y(self->velocities[i]);
                self->velocities[i].scale_y(-0.01f);
            }
        }
        if (is_beyond(self->offsets[i].z(), self->reach)) {
            if (same_sign(self->offsets[i].z(), self->velocities[i].z())) {
                self->offsets[i].take_z(self->velocities[i]);
                self->velocities[i].scale_z(-0.01f);
            }
        }
        f32 x = random_part();
        f32 y = random_part();
        f32 z = random_part();
        self->velocities[i] += vec(x, y, z);
    }
    Sound *sound = &self->sound;
    if (!av1_gp_0042c45c) {
        av1_gp_0042c45c = 1;
        av1_gp_0042c458 = self->far_time;
    }
    if (self->is_heard && !self->is_far && self->sound.distance > self->far_distance) {
        f32 louder = sound->volume * self->far_volume;
        self->is_far = 1;
        sound_set_volume(self->sound.table, sound, louder);
        av1_gp_00423406 = 1;
        av1_gp_0042c458 = self->far_time;
    } else if (self->sound.distance < self->far_distance) {
        self->is_far = 0;
    }
    if (av1_gp_00423406) {
        av1_gp_0042c458 -= step;
        if (av1_gp_0042c458 < 0.0f) {
            f32 volume = sound->volume;
            av1_gp_00423406 = 0;
            sound_set_volume(self->sound.table, sound, volume / self->far_volume);
            av1_gp_0042c458 = 0.0f;
        } else {
            av1_gp_0042c458 -= step;
        }
    }
    if (sound->playing && self->state == 1) sound_update(self->sound.table, sound);
}
