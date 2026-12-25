#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_0021d348(s32 object);
extern void av1_fn_0026a060(s32 self, s32 node);

/* A growing array of pointers. */
typedef struct {
    s32 items; /* 0x00 */
    s32 count; /* 0x04 */
} PtrList;

typedef struct {
    u8 pad00[8];
    s32 list; /* 0x08: PtrList * */
} ObjectList;

/* A list linked through +0xf4 (previous) and +0xf8 (next) of its nodes. */
typedef struct {
    s32 head;  /* 0x00 */
    s32 tail;  /* 0x04 */
    u8 owns;   /* 0x08 */
    s32 count; /* 0x0c */
} NodeList;

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define PREV(n) S32AT(n, 0xf4)
#define NEXT(n) S32AT(n, 0xf8)
#define LIST(p) ((PtrList *)PS2_PTR(p))

static __inline__ s32 list_slot(const PtrList *list, s32 index) { return list->items + index * 4; }

/* Deletes the objects of a list and the list itself. */
static __inline__ void objects_destroy(ObjectList *objects) {
    if (objects->list != 0) {
        s32 count = LIST(objects->list)->count;
        s32 i;
        for (i = 0; i < count; i++) {
            s32 object = S32AT(list_slot(LIST(objects->list), i), 0);
            if (object != 0) av1_fn_0021d348(object);
        }
        if (objects->list != 0) {
            s32 list = objects->list;
            if (LIST(list)->items != 0) av1_fn_0021d2b8(LIST(list)->items);
            av1_fn_0021d2b8(list);
        }
        objects->list = 0;
    }
}

/* Unlinks the first node, freeing it when the list owns its nodes. */
static __inline__ void nodes_pop(NodeList *nodes) {
    s32 node = nodes->head;
    nodes->head = NEXT(node);
    if (nodes->tail == node) nodes->tail = PREV(node);
    else PREV(NEXT(node)) = PREV(node);
    if (nodes->owns) {
        av1_fn_0021d2b8(node);
    } else {
        PREV(node) = 0;
        NEXT(node) = 0;
    }
    nodes->count--;
}

static __inline__ void nodes_destroy(NodeList *nodes) {
    if (nodes->owns) {
        while (nodes->head != 0) nodes_pop(nodes);
    }
}

/* Destructor: releases the nodes, the object list and, when asked, the object itself. */
void func_00269388(s32 self, s32 flags) {
    s32 node = S32AT(self, 0x34);
    while (node != 0) {
        s32 current = node;
        node = NEXT(node);
        av1_fn_0026a060(self, current);
    }
    objects_destroy((ObjectList *)PS2_PTR(self + 0x44));
    nodes_destroy((NodeList *)PS2_PTR(self + 0x34));
    if (flags & 1) av1_fn_0021d2b8(self);
}
