#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c780;
extern s32 av1_g_0042c784;
extern void av1_fn_00220980(s32 id);
extern void av1_fn_00220ae0(s32 id);
extern void *av1_fn_00234b70(s32 actor, s32 shape, s32 arg);

typedef struct Contact_2342b8 {
    s32 pad00[11];
    s32 owner;      /* 0x2c */
    s32 other;      /* 0x30 */
    s32 next;       /* 0x34 */
    s32 pad38;
    u8 active;      /* 0x3c */
} Contact_2342b8;

typedef struct Body_2342b8 {
    s32 pad00[8];
    s32 contacts;   /* 0x20 */
} Body_2342b8;

typedef struct Node_2342b8 {
    s32 shape;      /* 0x00 */
    s32 pad04[4];
    s32 next;       /* 0x14 */
} Node_2342b8;

typedef struct Actor_2342b8 {
    s32 type;       /* 0x00 */
    s32 pad04[11];
    s32 vtable;     /* 0x30 */
} Actor_2342b8;

typedef struct Method_2342b8 {
    s16 delta;
    s16 pad;
    s32 fn;
} Method_2342b8;

static __inline__ void actor_call(Actor_2342b8 *actor, s32 slot) {
    Method_2342b8 *m = (Method_2342b8 *)PS2_PTR(actor->vtable) + slot;
    PS2_CALLFN(void, (s32), m->fn)(PS2_ADDR(actor) + m->delta);
}

/* Does a type word belong to the given kind? */
static __inline__ s32 type_is(s32 type, s32 mask, s32 kind) {
    return (type & mask) == kind;
}

/* Puts a new contact at the head of a body's list. */
static __inline__ void body_add_contact(Body_2342b8 *body, Contact_2342b8 *c) {
    c->next = body->contacts;
    c->owner = PS2_ADDR(body);
    c->other = 0;
    c->active = 1;
    body->contacts = PS2_ADDR(c);
}

/* Collides an actor with every shape of a list and with the world's two built-in shapes. */
void func_002342B8(s32 world, Body_2342b8 *body, s32 arg, Actor_2342b8 *actor, s32 *list, Node_2342b8 *node) {
    Contact_2342b8 *c;
    s32 special;
    av1_fn_00220980(4);
    special = type_is(actor->type, av1_g_0042c784, av1_g_0042c780);
    if (special) actor_call(actor, 7);
    while (node != 0) {
        c = av1_fn_00234b70(PS2_ADDR(actor), node->shape, arg);
        if (c != 0) body_add_contact(body, c);
        if (node != 0) {
            node = (Node_2342b8 *)PS2_PTR(node->next);
        } else {
            node = (Node_2342b8 *)PS2_PTR(*list);
        }
    }
    c = av1_fn_00234b70(PS2_ADDR(actor), world + 4228, arg);
    if (c != 0) body_add_contact(body, c);
    c = av1_fn_00234b70(PS2_ADDR(actor), world + 52, arg);
    if (c != 0) body_add_contact(body, c);
    if (special) actor_call(actor, 8);
    av1_fn_00220ae0(4);
}
