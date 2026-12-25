#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 value; s32 mask; } TypeTest;
typedef struct { s32 object; u8 pad04[0x10]; s32 next; } Node;
typedef struct { u8 pad00[0x2c]; s32 first; } ObjectList;
typedef struct { s32 type; u8 pad004[0x264]; s32 state; } Object;

extern s32 av1_g_0042ad84;            /* the list of objects */
extern u8 av1_g_0042c850[8];   /* its type record: value and mask */

#define OBJECTS ((const ObjectList *)PS2_PTR(av1_g_0042ad84))
#define NODE(address) ((const Node *)PS2_PTR(address))

/* The node after this one, or the first of the list. */
static __inline__ s32 list_next(const ObjectList *list, s32 node) {
    if (node != 0) return NODE(node)->next;
    return list->first;
}

static __inline__ const TypeTest *wanted_type(void) { return ((const TypeTest *)(const void *)av1_g_0042c850); }
static __inline__ s32 is_a(const Object *object) { const TypeTest *t = wanted_type(); return (object->type & t->mask) == t->value; }

/* Is any object of the type in state 12? */
s32 func_0018C6C0(void) {
    const ObjectList *list = (const ObjectList *)PS2_PTR(av1_g_0042ad84);
    s32 node = list->first;

    while (node != 0) {
        const Object *object = (const Object *)PS2_PTR(NODE(node)->object);
        node = list_next(OBJECTS, node);
        if (is_a(object) && object->state == 12) return 1;
    }
    return 0;
}
