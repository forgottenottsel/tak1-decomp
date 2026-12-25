#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 v; } Vector;
typedef struct { s32 object; u8 pad4[0x10]; s32 next; } Node;
typedef struct { u8 pad0[0x14]; s32 first; } World;
typedef struct { u8 pad0[0x94]; s32 name; } Info;
typedef struct {
    s32 flags; u8 pad4[0x3c]; Vector position; u8 pad50[0x54]; s32 info; u8 pada8[0x1c0]; s32 kind; u8 pad26c[0x54]; Vector angles;
} Object;
typedef struct { u8 pad0[0x18]; u8 name[0x24]; s32 flags; } Level;
typedef struct { s32 level; } Loader;

extern s32 av1_fn_00385298(void *a, void *b);
/* The flags of an object in play, then the mask to compare them under. */
extern const s32 av1_g_0042c820[2];
extern s32 av1_g_0042ad84;
extern const f32 av1_g_0042b840;
extern const f32 av1_g_0042b844;

#define WORLD ((World *)PS2_PTR(av1_g_0042ad84))
#define NODE(p) ((Node *)PS2_PTR(p))

#define START_DISTANCE 3.0f
#define KEEP_START 1
#define LEVEL_ENTRANCE 0x9b

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }

/* From the VU0 micro programs at 0x88 and 0xb0. */
static __inline__ f32 sine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0x88, a); return r; }
static __inline__ f32 cosine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, a); return r; }

static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }

static __inline__ void add_x(Vector *v, f32 by) {
    ps2_u128 x = from_f32(by);
    PS2_VU0J_VBCK(add, x, x, x, v->v, x);
    PS2_VU0J_VBCK_VF0(add, x, x, v->v, x);
}

static __inline__ void add_z(Vector *v, f32 by) {
    ps2_u128 z = from_f32(by);
    PS2_VU0J_VBCK(add, z, x, z, z, v->v);
    PS2_VU0J_VBCK_VF0(add, x, z, v->v, z);
}

static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

static __inline__ const s32 *in_play(void) { return av1_g_0042c820; }
static __inline__ s32 is_kind(const Object *object, const s32 *type) { return (object->flags & type[1]) == type[0]; }

/* The node after this one; the first one when there is none. */
static __inline__ s32 next_node(const World *world, s32 node) {
    if (node != 0) return NODE(node)->next;
    return world->first;
}

/* Finds the entrance named after the level and returns where the player starts and which way they face.
 * Unless the level says otherwise, the start is moved three units forward and the player turned around. */
void func_001233E8(Loader *self, Vector *position, f32 *heading) {
    s32 node;

    for (node = WORLD->first; node != 0;) {
        Object *object = (Object *)PS2_PTR(NODE(node)->object);
        node = next_node(WORLD, node);
        if (is_kind(object, in_play()) && object->kind == LEVEL_ENTRANCE
            && av1_fn_00385298(((Level *)PS2_PTR(self->level))->name,
                               (u8 *)PS2_PTR(((Info *)PS2_PTR(object->info))->name) + 0x20) == 0) {
            *position = object->position;
            *heading = lane_y(object->angles.v);
            if (((const Level *)PS2_PTR(self->level))->flags & KEEP_START) return;
            add_x(position, sine(*heading) * START_DISTANCE);
            add_z(position, cosine(*heading) * START_DISTANCE);
            *heading = wrap_angle(*heading + av1_g_0042b840);
            return;
        }
    }
}
