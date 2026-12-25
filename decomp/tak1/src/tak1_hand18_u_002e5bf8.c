#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 left, top, right, bottom;
} Box;

/* Entry of a C++ virtual table: what to add to `this`, and the function. */
typedef struct {
    s16 adjust;
    s16 pad;
    s32 call;
} Virtual;

typedef struct {
    u8 pad_000[0x150];
    Virtual update;     /* 0x150 */
} NodeTable;

typedef struct {
    u8 pad_000[0x10];
    s32 flags;          /* 0x010 */
    s32 flags2, flags3; /* 0x014 */
    u8 pad_01c[0x14];
    s32 table;          /* 0x030: NodeTable */
    u8 pad_034[0x198];
    Box box;            /* 0x1cc */
} Node;

typedef struct {
    s32 node;           /* 0x00: Node */
    u8 pad_04[0x18];
    s32 parent;         /* 0x1c */
    u8 pad_20[8];
    s32 sibling;        /* 0x28 */
    s32 before[2];      /* 0x2c: Item, neighbours by x and by y */
    s32 after[2];       /* 0x34: Item */
    s32 state;          /* 0x3c */
    s32 layer;          /* 0x40 */
    s32 next;           /* 0x44: Item */
    s32 prev;           /* 0x48: Item */
} Item;

typedef struct {
    s32 head;           /* 0x00: Item */
    s32 tail;           /* 0x04: Item */
} List;

/* Items in order along both axes. */
typedef struct {
    s32 first[2];       /* 0x00: Item */
    s32 last[2];        /* 0x08: Item */
} SortedList;

typedef struct {
    u8 pad_00[0x14];
    SortedList items;   /* 0x14 */
    u8 shown[0xc];      /* 0x24 */
    u8 hidden[0xc];     /* 0x30 */
} Scene;

extern s32 av1_g_0042c698;
extern s32 av1_g_0042c6d0;
extern void av1_fn_002e5a30(void *);
extern void av1_fn_002df488(void *, void *, void *);
extern s32 av1_fn_002e6660(void *, void *, void *, void *);
extern s32 av1_fn_002e6d00(void *, void *);
extern s32 av1_fn_002e60e0(void *);
extern s32 av1_fn_002e6e30(void *);
extern void av1_fn_002e6f80(void *, void *, s32);
extern void av1_fn_002e6600(void *);
extern s32 av1_fn_002f7ae0(const void *);
extern s32 av1_fn_002f7ae8(const void *);

#define ITEM(address) ((Item *)PS2_PTR(address))
#define NODE(item) ((Node *)PS2_PTR((item)->node))

static __inline__ void list_append(List *list, Item *item) {
    if (item != 0) {
        if (av1_fn_002f7ae8(list)) {
            list->tail = PS2_ADDR(item);
            list->head = PS2_ADDR(item);
            item->next = 0;
            item->prev = 0;
        } else {
            item->next = 0;
            item->prev = list->tail;
            ITEM(list->tail)->next = PS2_ADDR(item);
            list->tail = PS2_ADDR(item);
        }
    }
}

static __inline__ void list_remove(List *list, Item *item) {
    if (item != 0) {
        if (list->head == PS2_ADDR(item)) {
            list->head = item->next;
        } else {
            ITEM(item->prev)->next = item->next;
        }
        if (list->tail == PS2_ADDR(item)) {
            list->tail = item->prev;
        } else {
            ITEM(item->next)->prev = item->prev;
        }
        item->prev = 0;
        item->next = 0;
    }
}

static __inline__ void list_clear(List *list) {
    while (av1_fn_002f7ae0(list) != 0) {
        list_remove(list, ITEM(av1_fn_002f7ae0(list)));
    }
}

/* 1 when a is after b along an axis, -1 when it is before, 0 when they are level. */
static __inline__ s32 box_compare(const Box *a, const Box *b, u32 axis) {
    f32 distance;
    if (axis == 0) {
        distance = (a->left + a->right) * 0.5f - (b->left + b->right) * 0.5f;
    } else {
        distance = (a->top + a->bottom) * 0.5f - (b->top + b->bottom) * 0.5f;
    }
    if (distance > 0.0001f) {
        return 1;
    }
    if (distance < -0.0001f) {
        return -1;
    }
    return 0;
}

/* Exchanges an item and the one after it. */
static __inline__ void sorted_swap(SortedList *self, Item *item, u32 axis) {
    Item *other = ITEM(item->after[axis]);
    s32 before = item->before[axis];
    s32 after;
    other->before[axis] = before;
    if (before != 0) {
        ITEM(before)->after[axis] = PS2_ADDR(other);
    } else {
        self->first[axis] = PS2_ADDR(other);
    }
    after = other->after[axis];
    item->after[axis] = after;
    if (after != 0) {
        ITEM(after)->before[axis] = PS2_ADDR(item);
    } else {
        self->last[axis] = PS2_ADDR(item);
    }
    other->after[axis] = PS2_ADDR(item);
    item->before[axis] = PS2_ADDR(other);
}

/* Sorts all items along both axes. */
static __inline__ void sorted_sort(SortedList *self) {
    u32 axis;
    for (axis = 0; axis < 2; axis++) {
        s32 sorted;
        do {
            Item *item;
            sorted = 1;
            item = ITEM(self->first[axis]);
            while (item != 0 && item->after[axis] != 0) {
                if (box_compare(&NODE(item)->box, &NODE(ITEM(item->after[axis]))->box, axis) > 0) {
                    sorted_swap(self, item, axis);
                    sorted = 0;
                } else {
                    item = ITEM(item->after[axis]);
                }
            }
        } while (!sorted);
    }
}

typedef struct { u8 v; } Flag;

static __inline__ Flag node_is_flagged(const Node *node, s32 flag) {
    Flag flagged;
    flagged.v = (node->flags2 & flag) || (node->flags3 & flag);
    return flagged;
}

static __inline__ Flag item_is_alone(const Item *item) {
    Flag alone;
    alone.v = item->parent == 0 && item->sibling == 0;
    return alone;
}

/* Takes an item out of its layer. */
static __inline__ void scene_release(Scene *self, Item *item) {
    if (item->layer != 0) {
        if (NODE(item)->flags & av1_g_0042c698) {
            av1_fn_002df488(item, self->hidden, 0);
        } else {
            av1_fn_002df488(item, self->shown, 0);
        }
        item->layer = 0;
    }
}

/* Moves all items on, sorts them, and gives those that belong together a layer. */
void func_002E5BF8(Scene *self, f32 time) {
    List roots;
    Item *item;
    av1_fn_002e5a30(self);
    for (item = ITEM(self->items.first[0]); item != 0; item = ITEM(item->after[0])) {
        const Virtual *v = &((const NodeTable *)PS2_PTR(NODE(item)->table))->update;
        PS2_CALLFN(void, (s32, f32), v->call)(item->node + v->adjust, time);
    }
    sorted_sort(&self->items);
    roots.head = 0;
    roots.tail = 0;
    for (item = ITEM(self->items.first[0]); item != 0; item = ITEM(item->after[0])) {
        if (!node_is_flagged(NODE(item), av1_g_0042c6d0).v && item_is_alone(item).v) {
            item->state = 0;
            scene_release(self, item);
        } else if (item->parent == 0) {
            list_append(&roots, item);
            item->state = 2;
        } else {
            item->state = 1;
        }
    }
    while ((item = ITEM(roots.head)) != 0) {
        List items;
        items.head = 0;
        items.tail = 0;
        if (!av1_fn_002e6660(self, item, &roots, &items)) {
            scene_release(self, item);
        } else {
            s32 layer = av1_fn_002e6d00(self, &items);
            if (layer == 0) {
                layer = av1_fn_002e60e0(self);
                if (layer == 0) {
                    layer = av1_fn_002e6e30(self);
                }
            }
            av1_fn_002e6f80(self, &items, layer);
        }
        av1_fn_002e6600(self);
        list_clear(&items);
    }
    list_clear(&roots);
}
