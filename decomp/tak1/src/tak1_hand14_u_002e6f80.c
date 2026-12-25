#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x10];
    s32 flags;          /* 0x10 */
} Node;

typedef struct Item {
    s32 node;         /* 0x00 */
    u8 pad_04[0xc];
    s32 previous;       /* 0x10: what is drawn before this */
    u8 pad_14[0x14];
    s32 sibling;        /* 0x28 */
    u8 pad_2c[0x14];
    s32 layer;          /* 0x40 */
    s32 next;  /* 0x44 */
    s32 prev;  /* 0x48 */
} Item;

typedef struct {
    s32 head; /* Item * */
    s32 tail; /* Item * */
} List;

extern s32 av1_g_0042c698;
extern s32 av1_fn_002e73d0(void *, void *, s32, void *, s32, void *);
extern void *av1_fn_002f7ae0(const void *);
extern s32 av1_fn_002f7ae8(const void *);
extern void av1_fn_002df488(void *, s32, void *);
extern void av1_fn_002df550(void *, void *);
extern void av1_fn_002e72b0(void *, s32, void *, s32, void *);
extern void av1_fn_002e7688(void *, s32, void *, s32);

static __inline__ void list_append(List *list, Item *item) {
    if (av1_fn_002f7ae8(list)) {
        list->tail = PS2_ADDR(item);
        list->head = PS2_ADDR(item);
        item->next = 0;
        item->prev = 0;
    } else {
        item->next = 0;
        item->prev = list->tail;
        ((Item *)PS2_PTR(list->tail))->next = PS2_ADDR(item);
        list->tail = PS2_ADDR(item);
    }
}

static __inline__ void list_remove(List *list, Item *item) {
    if (item != 0) {
        if (((Item *)PS2_PTR(list->head)) == item) {
            list->head = item->next;
        } else {
            ((struct Item *)PS2_PTR(item->prev))->next = item->next;
        }
        if (((Item *)PS2_PTR(list->tail)) == item) {
            list->tail = item->prev;
        } else {
            ((struct Item *)PS2_PTR(item->next))->prev = item->prev;
        }
        item->prev = 0;
        item->next = 0;
    }
}

static __inline__ Item *list_pop(List *list) {
    Item *item = (Item *)PS2_PTR(list->head);
    list_remove(list, item);
    return item;
}

static __inline__ Item *list_next(const List *list, const Item *item) {
    if (item != 0) {
        return (struct Item *)PS2_PTR(item->next);
    }
    return (Item *)PS2_PTR(list->head);
}

static __inline__ void list_clear(List *list) {
    while (av1_fn_002f7ae0(list) != 0) {
        list_remove(list, (Item *)av1_fn_002f7ae0(list));
    }
}

/* Puts an item in the draw order after *last. */
static __inline__ void item_link(Item *item, void **last, s32 layer) {
    if (item->layer != layer) {
        av1_fn_002df488(item, layer, *last);
        item->layer = layer;
    } else if (PS2_PTR(item->previous) != *last) {
        av1_fn_002df550(item, *last);
    }
    *last = item;
}

/* Puts all items of a list in the draw order of a layer. Hidden ones wait until one of their relatives was drawn. */
void func_002E6F80(void *self, List *items, s32 layer) {
    List pending;
    void *last;
    Item *item;

    pending.head = 0;
    pending.tail = 0;
    last = 0;
    while ((item = list_pop(items)) != 0) {
        if (((Node *)PS2_PTR(item->node))->flags & av1_g_0042c698) {
            list_append(&pending, item);
        } else {
            item_link(item, &last, layer);
            if (item->sibling != 0) {
                av1_fn_002e72b0(self, item->sibling, &last, layer, &pending);
            }
        }
    }
    item = (Item *)PS2_PTR(pending.head);
    while (item != 0) {
        if (item->sibling != 0 && av1_fn_002e73d0(self, (Node *)PS2_PTR(item->node), item->sibling, &last, layer, &pending)) {
            Item *done = item;
            item = list_next(&pending, item);
            list_remove(&pending, done);
        } else {
            item = list_next(&pending, item);
        }
    }
    while ((item = list_pop(&pending)) != 0) {
        item_link(item, &last, layer);
        if (item->sibling != 0) {
            av1_fn_002e7688(self, item->sibling, &last, layer);
        }
    }
    list_clear(&pending);
}
