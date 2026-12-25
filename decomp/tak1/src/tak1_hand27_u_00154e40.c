/* Built with -fno-regmove, as its neighbours 0x155040 and 0x159460 (the lane setters keep a copy there). */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { STATE_SPIN = 0x18 };

/* What a body does at the moment. */
typedef struct {
    u8 pad000[0x320];
    s32 state;               /* 0x320 */
} Moves;

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct {
    u8 pad000[0x108];
    Method has_hit;          /* 0x108 */
} BodyTable;

typedef struct {
    u32 type;                /* 0x0000 */
    u8 pad0004[0x2c];
    s32 table;               /* 0x0030: BodyTable */
    u8 pad0034[0x4c];
    ps2_u128 velocity;       /* 0x0080 */
    u8 pad0090[0x3db8];
    s32 moves;               /* 0x3e48: Moves */
} Body;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;       /* 0x40 */
} Mushroom;

extern const f32 av1_g_0042b840; /* pi */
extern s32 av1_g_0042820c;       /* the camera */
extern u32 av1_g_0042c860[2];    /* the players: a class is an id under a mask */
extern const char av1_g_00423310[]; /* name of the effect */
extern void av1_fn_00155f08(void *self, const void *push); /* bursts */
extern void av1_fn_002273c0(void *camera, ps2_u128 position, f32 amount, f32 time, f32 speed, f32 near_edge, f32 far_edge);
extern void av1_fn_002a2f48(const char *name, const void *position, const void *velocity, s32 a3, s32 a4, f32 delay, f32 red, s32 a7,
                            f32 green, f32 blue, s32 a10, s32 a11, s32 a12);

static __inline__ ps2_u128 one_vector(void) { ps2_u128 one; PS2_VU0J_ONE(one); return one; }
static __inline__ ps2_u128 multiply(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(mul, xyzw, r, a, b); return r; }
/* The dot product, in the x lane. */
static __inline__ ps2_u128 dot_lane(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d = multiply(a, b);
    ps2_u128 one = one_vector();
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    return d;
}
static __inline__ f32 dot(const ps2_u128 *a, const ps2_u128 *b) {
    s32 bits;
    f32 r;
    PS2_VU0J_QMFC2(bits, dot_lane(*a, *b));
    PS2_FPU_MTC1(r, bits);
    return r;
}
/* The length of a vector, as the bits of the number. */
static __inline__ s32 length_bits(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_VU0J_QMFC2(length, dot_lane(v, v));
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ ps2_u128 scale(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}
static __inline__ void normalize(ps2_u128 *v) {
    f32 length;
    PS2_FPU_MTC1(length, length_bits(*v));
    *v = scale(*v, 1.0f / length);
}
static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}

static __inline__ s32 is_a(const Body *body, const u32 *type) { return (body->type & type[1]) == type[0]; }
static __inline__ s32 is_doing(const Body *body, s32 state) { return ((const Moves *)PS2_PTR(body->moves))->state == state; }
/* Tells the body what it has hit. */
static __inline__ void tell_hit(Body *body, const Mushroom *what, s32 how) {
    const Method *method = &((const BodyTable *)PS2_PTR(body->table))->has_hit;
    PS2_CALLFN(void, (s32, s32, s32), method->fn)(PS2_ADDR(body) + method->delta, PS2_ADDR(what), how);
}

/* A player has hit a puff mushroom: when they spin fast enough, it shakes the camera and bursts. Returns 1 if it did. */
s32 func_00154E40(Mushroom *self, Body *body, s32 how) {
    ps2_u128 push;

    if (is_a(body, av1_g_0042c860)) {
        const ps2_u128 *velocity;

        if (!is_doing(body, STATE_SPIN)) return 0;
        velocity = &body->velocity;
        push = *velocity;
        if (dot(&push, &push) > 25.0f) {
            set_y(&push, 0.0f);
            normalize(&push);
            set_y(&push, 0.2f);
            av1_fn_00155f08(self, &push);
            av1_fn_002273c0(PS2_PTR(av1_g_0042820c), self->position, 0.6f, 0.3f, av1_g_0042b840 * 8.0f, 3.0f, 10.0f);
            av1_fn_002a2f48(av1_g_00423310, &self->position, velocity, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
            tell_hit(body, self, how);
            return 1;
        }
    }
    return 0;
}
