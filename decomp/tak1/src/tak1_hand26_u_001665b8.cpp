#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* object manager */
extern s32 av1_g_0042ad84;
/* largest float */
extern f32 av1_g_00423c70[];
/* creature: class id and mask */
extern s32 av1_g_0042c820[2];
/* player: class id and mask */
extern s32 av1_g_0042c860[2];
extern void av1_fn_002bdf98(void *script, s32 ctx, s32 value);
}

typedef struct {
    s32 flags;
    u8 pad_04[0x3c];
    ps2_u128 position;
    u8 pad_50[0x54];
    s32 owner;
    u8 pad_a8[0x1c0];
    s32 kind;
} Object;
typedef struct {
    s32 object;
    u8 pad_04[0x10];
    s32 next;
} Node;
typedef struct {
    u8 pad_00[0x2c];
    s32 first;
} Manager;
typedef struct {
    u8 pad_00[0x30];
    f32 x, y, z;
} Frame;
typedef struct {
    u8 pad_00[0x10];
    Frame frame;
} Script;

static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
static inline ps2_u128 frame_position(const Frame *frame) { return vector(frame->x, frame->y, frame->z); }

/* Squared distance between two points. */
static inline f32 dist2(const ps2_u128 &a, const ps2_u128 &b) {
    ps2_u128 one;
    ps2_u128 d;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(f, d);
    return f;
}

/* A class id and the flag bits that hold it. */
typedef struct {
    s32 id;
    s32 mask;
} Kind;

static inline bool is_class(const Object *object, const Kind *k) { return (object->flags & k->mask) == k->id; }

/* The list of all objects in the level. */
static inline const Manager *objects(void) { return (const Manager *)PS2_PTR(av1_g_0042ad84); }
/* The node after a node, or the first one. */
static inline const Node *next_node(const Manager *list, const Node *node) {
    if (node != 0) return (const Node *)PS2_PTR(node->next);
    return (const Node *)PS2_PTR(list->first);
}

static inline const Kind *player_kind(void) { return (const Kind *)(const void *)av1_g_0042c860; }
static inline const Kind *creature_kind(void) { return (const Kind *)(const void *)av1_g_0042c820; }
static inline bool is_player(const Object *o) { return is_class(o, player_kind()); }
static inline bool is_creature(const Object *o) { return is_class(o, creature_kind()); }

/* Script function: finds the nearest player or creature and tells what it is. */
extern "C" void func_001665B8(Script *script, s32 ctx) {
    const Node *node = (const Node *)PS2_PTR(objects()->first);
    ps2_u128 position = frame_position(&script->frame);
    f32 best = av1_g_00423c70[0];
    const Object *nearest = 0;

    while (node) {
        const Object *object = (const Object *)PS2_PTR(node->object);
        node = next_node(objects(), node);
        if (is_player(object) || is_creature(object)) {
            f32 distance;
            if (is_creature(object)) {
                s32 kind = object->kind;
                if (kind != 9 && kind != 4 && kind != 2 && kind != 0 && kind != 7 && kind != 12 && kind != 16 && kind != 10 &&
                    kind != 6) {
                    continue;
                }
            }
            distance = dist2(position, object->position);
            if (distance < best && object->owner != PS2_ADDR(script)) {
                best = distance;
                nearest = object;
            }
        }
    }
    s32 what = 0;
    if (is_player(nearest)) {
        what = 1;
    } else if (is_creature(nearest)) {
        switch (nearest->kind) {
        case 9:
            what = 3;
            break;
        case 4:
            what = 4;
            break;
        case 2:
            what = 5;
            break;
        case 0:
            what = 2;
            break;
        case 7:
            what = 6;
            break;
        case 12:
            what = 7;
            break;
        case 16:
            what = 8;
            break;
        case 10:
            what = 9;
            break;
        case 6:
            what = 10;
            break;
        }
    }
    av1_fn_002bdf98(script, ctx, PS2_ADDR(nearest));
    av1_fn_002bdf98(script, ctx, what);
}
