#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u16 id; u16 flags; } State;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;     /* 0x040 */
    u8 pad050[0x54];
    s32 state;             /* 0x0a4 */
    u8 pad0a8[5];
    u8 mortal;             /* 0x0ad */
    u8 pad0ae[2];
    s32 health;            /* 0x0b0 */
    u8 pad0b4[0x5a0];
    s32 action;            /* 0x654 */
    u8 pad658[0x30];
    u8 hears_noises;       /* 0x688 */
    u8 reacting;           /* 0x689 */
    u8 pad68a[2];
    f32 reaction_delay;    /* 0x68c */
} Creature;

typedef struct { ps2_u128 position; f32 radius; } Noise;

enum { MESSAGE_NOISE = 0x30016, MESSAGE_STOP = 0x30022 };
enum { STATE_DEAF = 1 };

extern "C" {
extern void av1_fn_0032ef68(void *self, s32 message, const void *data);
extern void av1_fn_002174f0(const char *text, ...);
extern void av1_fn_002dc8b8(void *self, f32 time);
extern const char av1_g_003fab70[];
}

static __inline__ bool has_no_health(const Creature *self) { return self->health <= 0; }
static __inline__ bool is_dead(const Creature *self) { return self->mortal && has_no_health(self); }

static __inline__ bool is_deaf(const Creature *self) { return (((const State *)PS2_PTR(self->state))->flags & STATE_DEAF) != 0; }

static __inline__ f32 distance_squared(const ps2_u128 *a, const ps2_u128 *b) {
    f32 r;
    ps2_u128 from = *b, one, d;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    d = *a;
    PS2_VU0J_V3(sub, xyzw, d, d, from);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(r, one);
    return r;
}
static __inline__ f32 square_root(f32 v) { f32 r; PS2_FPU_SQRT_S(r, v); return r; }

/* Handles a message: a noise in reach makes it react after a delay that grows with the distance. */
extern "C" void func_0018FB50(Creature *self, s32 message, const Noise *noise) {
    av1_fn_0032ef68(self, message, noise);
    if (message == MESSAGE_NOISE && self->hears_noises && !is_dead(self) && !is_deaf(self)) {
        f32 distance = distance_squared(&self->position, &noise->position);
        if (distance < noise->radius * noise->radius) {
            distance = square_root(distance);
            distance *= 0.2f;
            if (self->reacting) {
                if (distance < self->reaction_delay) self->reaction_delay = distance;
            } else {
                self->reaction_delay = distance;
                self->reacting = 1;
            }
        }
    }
    if (message == MESSAGE_STOP) {
        switch (self->action) {
        case 4:
        case 8:
        case 10:
        case 11:
        case 16:
        case 17:
        case 18:
            av1_fn_002174f0(av1_g_003fab70);
            av1_fn_002dc8b8(self, 0.0f);
            break;
        }
    }
}
