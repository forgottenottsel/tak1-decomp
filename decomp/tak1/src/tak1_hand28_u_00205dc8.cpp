/* Built with -fno-regmove, as its neighbour 0x206348: with register merging gcc drops the vmove before the lane writes.
 * The nearest functions that break with the flag are 0x203a00, before the ground search 0x203a50 that 0x206348 calls, and 0x22de50. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x18];
    f32 x, y, z;       /* 0x18 */
} Contact;

typedef struct {
    u8 pad00[8];
    u8 valid;          /* 0x08 */
    ps2_u128 point;    /* 0x10 */
} Hit;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position; /* 0x40 */
    Contact contact;   /* 0x50 */
    u8 pad74[0x3ddc];
    u8 body[4];        /* 0x3e50 */
} Actor;

extern "C" {
extern f32 av1_fn_001c6590(const void *body);
extern f32 av1_fn_001c66e0(const void *body);
extern ps2_u128 av1_fn_00205d08(const void *from, const void *to, f32 a, f32 b);
extern u8 av1_fn_00206160(void *self, void *point, void *normal);
}

/* Adds a number to a vector's y. */
static inline void raise(ps2_u128 *v, f32 by) {
    ps2_u128 y;
    ps2_u128 r = *v;
    PS2_VU0J_QMTC2(y, by);
    PS2_VU0J_VBC(add, y, x, y, y, *v);
    PS2_VU0J_VBCK_VF0(add, x, y, r, y);
    *v = r;
}

static inline ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static inline ps2_u128 contact_vector(const Contact *c) { return vec_make(c->x, c->y, c->z); }

static inline bool nearly_zero(f32 f, f32 limit) { PS2_FPU_ABS_S(f, f); return f < limit; }

/* The speed that takes the actor from one point to another. */
static inline ps2_u128 speed_between(const Actor *self, const ps2_u128 *from, const ps2_u128 *to) {
    f32 rise = av1_fn_001c66e0(self->body);
    return av1_fn_00205d08(from, to, rise, av1_fn_001c6590(self->body));
}

/* Works out where the actor's jump goes: to the hit point it is given, to one it finds itself, or onwards. */
extern "C" s32 func_00205DC8(Actor *self, const Hit *hit, ps2_u128 *point_out, ps2_u128 *speed_out, f32 *time_out) {
    ps2_u128 from = self->position;
    ps2_u128 point;
    ps2_u128 speed;
    f32 time;
    s32 found;
    raise(&from, 0.7f);
    if (hit != 0 && hit->valid) {
        point = hit->point;
        speed = speed_between(self, &from, &point);
        time = 1.0f;
        found = 1;
    } else if (av1_fn_00206160(self, &point, &speed)) {
        speed = speed_between(self, &from, &point);
        time = 1.0f;
        found = 1;
    } else {
        speed = contact_vector(&self->contact);
        time = 7.0f;
        if (!nearly_zero(av1_fn_001c66e0(self->body), 1e-7f)) raise(&speed, 1.0f);
        found = 0;
    }
    if (point_out != 0) *point_out = point;
    if (speed_out != 0) *speed_out = speed;
    if (time_out != 0) *time_out = time;
    return found;
}
