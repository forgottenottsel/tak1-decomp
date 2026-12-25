#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *vm, void *context);
extern s32 av1_fn_0018dfb0(const void *name, const void *model, const void *script, const void *position, s32 owner, f32 heading);
extern s32 av1_fn_002be098(void *vm, void *context);
extern s32 av1_fn_002be530(s32 body, s32 scope, const void *name);
extern s32 av1_g_0042ad84; /* list of all objects */
extern s32 av1_g_0042c820[2]; /* the mark of an actor: value, mask */
extern u8 av1_g_003f95e8[];
extern u8 av1_g_003f9600[];
extern u8 av1_g_004226f0[];
extern u8 av1_g_004240a8[];
extern u8 av1_g_004240e8[];
extern u8 av1_g_004240f8[];
extern u8 av1_g_00424108[];
extern u8 av1_g_00424118[];
extern void av1_fn_002be390(s32 body, s32 scope, const void *name, s32 value);
extern void av1_fn_002be3e0(s32 body, s32 scope, const void *name, f32 value);
extern void av1_fn_002fece0(s32 body);
extern void av1_fn_0032f820(s32 object);

/* An entry of a virtual method table. */
typedef struct { s16 this_offset; s16 pad; s32 function; } Method;

typedef struct {
    s32 flags;         /* 0x000 */
    u8 pad004[0x2c];
    s32 methods;       /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 script;        /* 0x0a4 */
    u8 pad0a8[0x1c0];
    s32 kind;          /* 0x268 */
    u8 pad26c[0x22c];
    s32 owner;         /* 0x498 */
} Actor;

typedef struct { s32 actor; u8 pad04[0x10]; s32 next; } Node;

enum { KIND_MARKER = 0x6b, SCOPE = 3, METHOD_START = 0x170 / 8 };

#define ACTOR(address) ((const Actor *)PS2_PTR(address))
#define NODE(address) ((const Node *)PS2_PTR(address))
#define METHOD(actor, number) ((const Method *)PS2_PTR((actor)->methods) + (number))

static __inline__ void set_x(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(x, *v, f); }
static __inline__ void set_y(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(y, *v, f); }
static __inline__ void set_z(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(z, *v, f); }
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The vector's y plus an amount. */
static __inline__ f32 vec_y_plus(ps2_u128 v, f32 amount) {
    ps2_u128 lane;
    f32 f;
    PS2_VU0J_QMTC2(lane, amount);
    PS2_VU0J_VBC(add, y, x, lane, lane, v);
    PS2_MMI_W0_F(f, lane);
    return f;
}

/* The entry after `node`, or the first one when there is none. */
static __inline__ s32 list_next(s32 list, s32 node) {
    if (node != 0) return NODE(node)->next;
    return NODE(list)->next;
}

static __inline__ s32 is_actor(const Actor *actor) {
    const s32 *mark = av1_g_0042c820;
    return (actor->flags & mark[1]) == mark[0];
}

/* Script call: spawns a new object at every marker that carries the given number. */
void func_0017B818(void *vm, void *context) {
    ps2_u128 position;
    s32 number;
    s32 node;
    set_x(&position, av1_fn_002be0f8(vm, context));
    set_y(&position, av1_fn_002be0f8(vm, context));
    set_z(&position, av1_fn_002be0f8(vm, context));
    number = av1_fn_002be098(vm, context);
    for (node = list_next(av1_g_0042ad84, 0); node != 0; node = list_next(av1_g_0042ad84, node)) {
        const Actor *marker = ACTOR(NODE(node)->actor);
        if (NODE(node)->actor != 0 && is_actor(marker) && marker->kind == KIND_MARKER &&
            av1_fn_002be530(marker->script, SCOPE, av1_g_004240a8) == number) {
            s32 address = av1_fn_0018dfb0(av1_g_003f95e8, av1_g_004226f0, av1_g_003f9600, &position, marker->owner, 0.0f);
            const Actor *actor = ACTOR(address);
            const Method *start;
            av1_fn_002fece0(actor->script);
            av1_fn_002be3e0(actor->script, SCOPE, av1_g_004240e8, vec_x(marker->position));
            av1_fn_002be3e0(actor->script, SCOPE, av1_g_004240f8, vec_y_plus(marker->position, 1.1f));
            av1_fn_002be3e0(actor->script, SCOPE, av1_g_00424108, vec_z(marker->position));
            av1_fn_002be390(actor->script, SCOPE, av1_g_00424118, 1);
            start = METHOD(actor, METHOD_START);
            PS2_CALLFN(void, (s32), start->function)(address + start->this_offset);
            av1_fn_0032f820(address);
        }
    }
}
