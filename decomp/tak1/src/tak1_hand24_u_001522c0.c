#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[4]; s32 flags; } Script;
typedef struct { u8 pad0[0xc]; s32 state; } Anim;
typedef struct { u8 pad0[0x94]; s32 anim; } Model;
typedef struct {
    u8 pad0[0xa4]; s32 model; u8 pada8[0x4c0]; s32 script; u8 pad56c[4]; ps2_u128 home; f32 time; f32 left; f32 speed;
} Hover;

extern void av1_fn_0032d418(void *self);
extern void av1_fn_0030beb8(void *self, f32 y);
extern void av1_fn_00329fd0(void *self, f32 speed);
extern f32 av1_fn_002c5f90(void *rng, f32 lo, f32 hi);
extern s32 av1_fn_002c5ee0(void *rng, s32 lo, s32 hi);
extern f32 av1_g_0043f9bc[];
extern s32 av1_g_00440fa8[];
extern u8 av1_g_0042cdf0[8];

static __inline__ f32 sine(f32 x) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, x);
    return r;
}

static __inline__ f32 add_y(f32 x, ps2_u128 v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, x);
    PS2_VU0J_VBCK(add, y, x, q, q, v);
    PS2_VU0J_QMFC2(r, q);
    return r;
}

/* Bobs the actor around its home height, and picks a new climb speed when the timer runs out. */
void func_001522C0(Hover *self) {
    av1_fn_0032d418(self);
    if (((Script *)PS2_PTR(self->script))->flags & 4) {
        f32 dt = av1_g_0043f9bc[0];
        self->time += dt;
        self->left -= dt;
        if (((Anim *)PS2_PTR(((Model *)PS2_PTR(self->model))->anim))->state == av1_g_00440fa8[0]) {
            f32 t = self->time;
            f32 a = t + t;
            f32 b = t * 3.0f;
            av1_fn_0030beb8(self, add_y((sine(a) + sine(b)) * 0.15f, self->home));
            if (self->left <= 0.0f) {
                self->left = av1_fn_002c5f90(av1_g_0042cdf0, 1.0f, 3.0f);
                if (av1_fn_002c5ee0(av1_g_0042cdf0, 0, 10) < 5) self->speed = 3.0f;
                else self->speed = -3.0f;
            }
            av1_fn_00329fd0(self, self->speed);
        }
    }
}
