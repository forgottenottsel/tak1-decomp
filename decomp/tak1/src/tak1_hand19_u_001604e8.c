#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 av1_g_00423bfc[]; /* a huge squared distance to start from */
extern const char av1_g_00423bf0[];
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042c820[2]; /* value, mask */
extern s32 av1_g_0042c980[2];
#define HAS_FLAG(actor, flag) (((actor)->flags & (flag)[1]) == (flag)[0])
extern s32 av1_fn_00385298(const char *a, const char *b);
extern s32 av1_fn_002be530(s32 script, s32 type, const char *name);

typedef struct {
    s32 flags;         /* 0x000 */
    u8 pad004[0x3c];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 script;        /* 0x0a4 */
    u8 pad0a8[0x17c];
    char name[0x44];   /* 0x224 */
    s32 kind;          /* 0x268 */
    u8 pad26c[0x324];
    u8 busy;           /* 0x590 */
    u8 pad591[0x67];
    f32 cooldown;      /* 0x5f8 */
    u8 pad5fc[0x64];
    u8 taken;          /* 0x660 */
} Actor;
typedef struct { s32 actor; u8 pad04[0x10]; s32 next; } Node;
typedef struct { u8 pad00[0x20]; s32 idle; u8 pad24[8]; s32 active; } World;
#define WORLD ((World *)PS2_PTR(av1_g_0042ad84))
#define NODE(address) ((Node *)PS2_PTR(address))

/* The entry after `node`, or when there is none the one that `first` names. */
static __inline__ s32 list_next(const s32 *first, s32 node) {
    if (node != 0) return NODE(node)->next;
    return *first;
}

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 sub_y(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, y, y, d, a, b); return vec_y(d); }
static __inline__ f32 distance_squared(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 result;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, b, a);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(result, one);
    return result;
}

/* Nearest actor with the given name, other than `self` and `other`. With `check` set, actors that are taken,
 * or that a kind 0 `self` cannot use right now, are left out too. */
s32 func_001604E8(const char *name, s32 self_address, s32 other, s32 check) {
    const Actor *self = (const Actor *)PS2_PTR(self_address);
    f32 best = av1_g_00423bfc[0];
    s32 nearest = 0;
    s32 active = 1;
    s32 node = WORLD->active;

    while (node != 0) {
        s32 candidate = NODE(node)->actor;
        const Actor *actor = (const Actor *)PS2_PTR(candidate);
        f32 distance;

        /* On to the next node: the active actors first, then the idle ones. */
        if (active) {
            node = list_next(&WORLD->active, node);
            if (node == 0) {
                active = 0;
                node = WORLD->idle;
            }
        } else {
            node = list_next(&WORLD->idle, node);
        }
        if (candidate == self_address || candidate == other) continue;
        if (!HAS_FLAG(actor, av1_g_0042c820)) continue;
        if (av1_fn_00385298(actor->name, name) != 0) continue;
        if (check) {
            if (HAS_FLAG(actor, av1_g_0042c980) && actor->taken) continue;
            if (actor->kind == 1) {
                if (self->kind == 0) {
                    s32 owner = av1_fn_002be530(actor->script, 3, av1_g_00423bf0);
                    if (owner != 0 && owner != self_address) continue;
                }
            } else if (actor->kind == 6) {
                if (self->kind == 0 && actor->busy) continue;
            } else if (actor->kind == 0xa1 && self->kind == 0) {
                if (__builtin_fabsf(sub_y(self->position, actor->position)) > 1.0f) continue;
                if (actor->cooldown > 0.0f) continue;
            }
        }
        distance = distance_squared(actor->position, self->position);
        if (distance < best) {
            best = distance;
            nearest = candidate;
        }
    }
    return nearest;
}
