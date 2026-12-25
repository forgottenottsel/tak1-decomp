#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001a91e8(const ps2_u128 *focus, f32 *heading, f32 x, f32 z);
extern s32 av1_fn_001ab608(void *self, const ps2_u128 *to, ps2_u128 *hit, f32 radius, f32 margin);
extern void av1_fn_001b0088(void *self, s32 on);
extern void av1_fn_001b00e0(void *self, f32 rate);
extern void av1_fn_002d24e0(const ps2_u128 *from, ps2_u128 *to, f32 heading, f32 distance);

typedef struct {
    u8 pad_00[0x14];
    u32 flags;           /* 0x014 */
    u8 pad_18[0xe0];
    s32 mode;            /* 0x0f8 */
    u8 pad_fc[0x14];
    f32 current;         /* 0x110 */
    u8 pad_114[0x28];
    f32 near_limit;      /* 0x13c */
    f32 distance;        /* 0x140 */
    f32 far_limit;       /* 0x144 */
    u8 pad_148[0x14];
    f32 rest;            /* 0x15c */
    u8 pad_160[8];
    f32 radius;          /* 0x168 */
} Camera;

#define ZOOMED_IN 1U
#define NEAREST (-0.8f)

static __inline__ void clamp(f32 *v, f32 low, f32 high) {
    if (*v < low) {
        *v = low;
    } else if (*v > high) {
        *v = high;
    }
}

static __inline__ f32 absolute(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }

/* How far the camera still is from its rest distance (0 to 1). */
static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

/* Moves the camera in while the zoom is held, and back out to its rest distance after that unless a wall is in the way. */
void func_001B0100(Camera *self, f32 dt, s32 zoom, const ps2_u128 *focus, const ps2_u128 *eye) {
    f32 speed;
    f32 part; /* of the rest distance that the camera has covered */
    if (zoom) {
        if (self->distance < NEAREST) {
            av1_fn_001b0088(self, 1);
            if (self->current > self->rest * 0.75f) {
                part = absolute(self->rest);
                part -= absolute(self->current - self->rest);
                part /= self->rest;
                speed = absolute(part) * 1.6f;
                clamp(&speed, 0.5f, 1.6f);
                av1_fn_001b00e0(self, 2.0f);
            } else {
                speed = 1.6f;
                av1_fn_001b00e0(self, 6.0f);
            }
            self->flags |= ZOOMED_IN;
            if (self->current > self->distance) {
                self->distance = self->current;
            }
            self->distance += speed * dt;
            if (self->distance > NEAREST) {
                self->distance = NEAREST;
            }
        } else {
            self->flags &= ~ZOOMED_IN;
        }
    } else if (self->distance > self->rest) {
        if (self->mode & 8) {
            self->distance = self->rest;
            self->flags &= ~ZOOMED_IN;
            self->near_limit = self->rest + 0.7f;
            self->far_limit = self->rest + -0.3f;
            return;
        }
        if (self->current > self->rest * 0.6f) {
            part = absolute(self->rest);
            part -= absolute(self->current - self->rest);
            part /= self->rest;
            speed = absolute(part) * 1.6f;
            clamp(&speed, 1.0f, 1.6f);
        } else {
            speed = 1.6f;
            av1_fn_001b00e0(self, 14.5f);
        }
        {
            f32 heading;
            ps2_u128 from, to, hit;
            from = *focus;
            speed *= dt;
            speed = -speed;
            av1_fn_001a91e8(focus, &heading, vec_x(*eye), vec_z(*eye));
            av1_fn_002d24e0(&from, &to, heading, speed);
            PS2_VU0J_VBCK_VF0(add, y, y, to, *focus);
            if (av1_fn_001ab608(self, &to, &hit, self->radius, 4.0f) == 1) {
                return;
            }
        }
        self->distance += speed;
        self->flags &= ~ZOOMED_IN;
        if (self->distance < self->rest) {
            self->distance = self->rest;
        }
    } else {
        self->flags &= ~ZOOMED_IN;
    }
    self->near_limit = self->distance + 0.7f;
    self->far_limit = self->distance + -0.3f;
}
