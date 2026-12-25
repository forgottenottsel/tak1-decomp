#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define SHAKEN (1ULL << 32)

typedef struct {
    u8 pad000[0x4a4];
    s32 noPath;       /* 0x4a4 */
    u8 pad4a8[8];
    ps2_u128 pathFrom; /* 0x4b0 */
    ps2_u128 pathTo;   /* 0x4c0 */
    ps2_u128 pathSide; /* 0x4d0 */
    u8 pad4e0[0x68];
    f32 swayX;        /* 0x548 */
    f32 swayY;        /* 0x54c */
    u8 pad550[0x98];
    f32 driftX;       /* 0x5e8 */
    f32 driftY;       /* 0x5ec */
    u8 pad5f0[0x44];
    f32 turn;         /* 0x634 */
    u8 pad638[0x1f8];
    u64 flags;        /* 0x830 */
} Actor;

extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_g_0042cdf0;

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

static __inline__ ps2_u128 scaled(ps2_u128 v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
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

/* The point of the line from `from` to `to` that is closest to p. */
static __inline__ ps2_u128 closest_on_line(ps2_u128 p, ps2_u128 from, ps2_u128 to) {
    ps2_u128 along = minus(to, from);
    return plus(from, scaled(along, dot(minus(p, from), along) / dot(along, along)));
}

static __inline__ s32 is_behind_path(const Actor *self, ps2_u128 p) {
    return dot(self->pathSide, minus(p, closest_on_line(p, self->pathFrom, self->pathTo))) < 0.0f;
}

#define RANDOM(low, high) av1_fn_002c5f90(&av1_g_0042cdf0, low, high)

/* Shakes an actor by random amounts and turns it towards its path. */
void func_001985D0(Actor *self, ps2_u128 position) {
    self->swayX += RANDOM(-3.0f, 2.0f);
    self->swayY += RANDOM(-2.0f, 3.0f);
    self->driftX += RANDOM(-3.0f, 2.0f);
    self->driftY += RANDOM(-2.0f, 3.0f);
    if (self->noPath == 0) {
        f32 turn = RANDOM(0.5f, 1.5f);
        if (!is_behind_path(self, position)) turn = -turn;
        self->turn += turn;
    }
    self->flags = (self->flags & ~SHAKEN) | SHAKEN;
}
