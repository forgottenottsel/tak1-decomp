#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Entering a state in which an actor is carried along a path: how fast it goes and which animation it plays. */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad00[0x28];
    Method kind;          /* 0x28 */
} StateMethods;

typedef struct {
    u8 pad00[0xc];
    s32 methods;          /* 0x0c */
} State;

typedef struct {
    u8 pad00[0x74];
    u8 states[0x10];      /* 0x74 */
    s32 current;          /* 0x84 */
} Animator;

typedef struct {
    u8 pad000[0x560];
    ps2_u128 from;        /* 0x560 */
    ps2_u128 to;          /* 0x570 */
    u8 pad580[0x44];
    u8 is_still : 1;      /* 0x5c4 */
} Path;

typedef struct {
    u8 pad0000[0x28];
    s32 path;             /* 0x0028 */
    u8 pad002c[0x54];
    ps2_u128 velocity;    /* 0x0080 */
    ps2_u128 push;        /* 0x0090 */
    u8 pad00a0[0x3d9c];
    s32 animator;         /* 0x3e3c */
} Actor;

typedef struct {
    s32 actor;            /* 0x00 */
    u8 pad04[4];
    u32 is_done : 1;      /* 0x08 */
    s32 path;             /* 0x0c */
    u8 pad10[8];
    f32 blend;            /* 0x18 */
    f32 rate;             /* 0x1c */
    ps2_u128 speed;       /* 0x20 */
    s32 time;             /* 0x30 */
    u8 pad34[0xc];
    ps2_u128 drift;       /* 0x40 */
    s32 sound;            /* 0x50 */
    u8 pad54[4];
    f32 limit;            /* 0x58 */
    u8 pad5c[4];
    u8 sound_place[0x10]; /* 0x60 */
    u8 name[4];           /* 0x70 */
    u8 effect[0xc];       /* 0x74 */
} CarriedState;

extern s32 av1_g_0042820c;
extern u8 av1_g_00425668[];
extern u8 av1_g_00427228[];
extern f32 av1_fn_001afee0(s32 state);
extern void av1_fn_001afee8(s32 state, f32 rate);
extern void av1_fn_001b0088(s32 state, s32 mode);
extern void av1_fn_002088d8(void *self, f32 time);
extern void av1_fn_00208e58(void *effect);
extern s32 av1_fn_00226b80(s32 states, s32 kind);
extern void av1_fn_002881e0(void *names, s32 actor, void *name);
extern s32 av1_fn_002a8610(void *sound, void *place, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 vec_between(ps2_u128 from, ps2_u128 to) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, to, from); return r; }
/* Dot product, in the low lane. */
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 products;
    ps2_u128 one;
    ps2_u128 sum;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    return sum;
}
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) { f32 r; PS2_VU0J_QMFC2(r, vec_dot(a, b)); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, dot(v, v));
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }

/* Would n / d overflow? */
static __inline__ u8 bad_div(f32 n, f32 d) { u32 e = exponent(d); if (e != 0) return !(exponent(n) < e + 0x7f); return 1; }

static __inline__ f32 inverse(f32 a) { return 1.0f / a; }

/* Gives the vector length 1, unless it is too short for that. */
static __inline__ void normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!bad_div(1.0f, as_float(length)))
        *v = vec_scale(*v, inverse(as_float(length)));
}
/* The part of `v` that goes along `line`. */
static __inline__ ps2_u128 vec_along(ps2_u128 v, ps2_u128 line) {
    ps2_u128 scaled;
    PS2_VU0J_VBC(mul, x, xyzw, scaled, line, vec_dot(line, v));
    return vec_scale(scaled, inverse(dot(line, line)));
}

static __inline__ s32 state_kind(s32 state) {
    const Method *method = &((const StateMethods *)PS2_PTR(((const State *)PS2_PTR(state))->methods))->kind;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)PS2_PTR(state) + method->delta);
}
static __inline__ s32 current_kind(s32 animator) {
    s32 current = ((const Animator *)PS2_PTR(animator))->current;
    s32 kind = 0;
    if (current != 0) kind = state_kind(current);
    return kind;
}
static __inline__ s32 animator_state(s32 animator, s32 kind) {
    return av1_fn_00226b80(PS2_ADDR(((Animator *)PS2_PTR(animator))->states), kind);
}

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define PATH(self) ((const Path *)PS2_PTR((self)->path))

static __inline__ u8 is_still(const Path *path) { return path->is_still; }

void *func_00207BA0(CarriedState *self) {
    s32 animator = ACTOR(self)->animator;
    s32 kind = current_kind(animator);
    s32 leaving = 0;
    s32 state;
    if (kind == 10) leaving = animator_state(animator, 10);
    av1_fn_002881e0(av1_g_00427228, self->actor, self->name);
    self->blend = 0.75f;
    av1_fn_002088d8(self, 0.0f);
    ACTOR(self)->push = vec_zero();
    self->speed = vec_between(PATH(self)->from, PATH(self)->to);
    normalize(&self->speed);
    self->speed = vec_scale(self->speed, 5.0f);
    self->is_done = 0;
    ACTOR(self)->velocity = vec_along(ACTOR(self)->velocity, self->speed);
    if (is_still(PATH(self))) {
        self->speed = vec_zero();
        self->time = 0;
        self->drift = vec_between(PATH(self)->from, PATH(self)->to);
        normalize(&self->drift);
        self->drift = vec_scale(self->drift, 2.0f);
        ACTOR(self)->velocity = vec_zero();
    }
    self->sound = av1_fn_002a8610(av1_g_00425668, self->sound_place, 0, 0, 0, 0, 0, 0, -1);
    self->limit = 2.0f;
    state = animator_state(av1_g_0042820c, 10);
    self->rate = av1_fn_001afee0(state);
    av1_fn_001afee8(leaving, 1.75f);
    av1_fn_001b0088(state, 1);
    av1_fn_00208e58(self->effect);
    ACTOR(self)->path = self->path;
    return self->effect;
}
