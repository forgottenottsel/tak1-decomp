#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Vector {
    ps2_u128 q;
    Vector() {}
    Vector(ps2_u128 from) { q = from; }
};
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position; /* 0x40 */
} Actor;
typedef struct {
    s32 actor;
    u8 pad04[0x10];
    s32 next; /* 0x14 */
} Node;
typedef struct { u8 pad00[0x2c]; s32 actors; } World;

extern "C" {
extern const f32 av1_g_00422db8[]; /* farther than anything */
extern f32 av1_g_0042b860;                   /* pi / 180 */
extern s32 av1_g_0042ad84;                  /* the world */
extern s32 av1_fn_0014a208(void *self, void *actor);
extern s32 av1_fn_0014a280(void *self, void *actor, s32 groups, s32 kinds, s32 flags); /* its rank, below 1 if it does not count */
}

#define WORLD ((World *)PS2_PTR(av1_g_0042ad84))

static __inline__ f32 to_radians(f32 degrees) { return degrees * av1_g_0042b860; }
/* A float from its bits. */
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }

/* Cosine of an angle, computed by a VU0 program. */
static __inline__ f32 cosine(f32 angle) {
    f32 result;
    PS2_VU0J_MICRO1(result, 0xb0, angle);
    return result;
}
static __inline__ ps2_u128 minus(Vector a, Vector b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a.q, b.q); return r; }
static __inline__ f32 dot(Vector a, Vector b) {
    ps2_u128 one, v;
    f32 sum;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, v, a.q, b.q);
    PS2_VU0J_ADDAY_T(acc, v);
    PS2_VU0J_MADDZK_T(v, one, acc, v);
    PS2_VU0J_QMFC2(sum, v);
    return sum;
}
static __inline__ f32 length_of(Vector v) {
    f32 root;
    s32 bits;
    PS2_FPU_SQRT_S(root, dot(v, v));
    PS2_FPU_MFC1(bits, root);
    return as_float(bits);
}
static __inline__ ps2_u128 times(Vector v, f32 by) {
    ps2_u128 k, scaled = v.q;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, scaled, scaled, k);
    return scaled;
}

/* A vector of this length made one long. */
static __inline__ ps2_u128 normalized(Vector v, f32 length) { return times(v, 1.0f / length); }
/* Whether a direction is less than the angle with this cosine away from another. */
static __inline__ bool is_ahead(Vector to, Vector direction, f32 cosine) { return cosine < dot(to, direction); }
#define NODE ((Node *)PS2_PTR(node))
static __inline__ s32 next_node(s32 node) {
    if (node != 0) return NODE->next;
    return WORLD->actors;
}


/* The best target for an actor within a cone: highest rank first, then the nearest. */
extern "C" s32 func_0014A3E8(void *self, const Actor *from, ps2_u128 position, ps2_u128 direction, f32 range, f32 angle, s32 groups, s32 kinds, s32 flags) {
    f32 cone = cosine(to_radians(angle));
    f32 nearest = av1_g_00422db8[0];
    s32 best = 0;
    s32 best_rank = 1;
    s32 node;
    for (node = WORLD->actors; node != 0; node = next_node(node)) {
        s32 actor = NODE->actor;
        s32 rank = av1_fn_0014a280(self, PS2_PTR(actor), groups, kinds, flags);
        if (rank >= best_rank) {
            const Actor *target = (const Actor *)PS2_PTR(actor);
            ps2_u128 offset = minus(target->position, position);
            f32 distance_to = length_of(offset);
            offset = normalized(offset, distance_to);
            if (distance_to < range && is_ahead(offset, direction, cone)) {
                offset = minus(target->position, from->position);
                f32 distance = dot(offset, offset);
                if (av1_fn_0014a208(self, PS2_PTR(actor)) == 0 && (best_rank < rank || distance < nearest)) {
                    best = actor;
                    nearest = distance;
                    best_rank = rank;
                }
            }
        }
    }
    return best;
}
