#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_fn_002f5e18(void *node, void *pool, f32 smallest, void *entry);
void func_002F6560(void *node, void *nodes, f32 smallest, void *above);
}

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Box;

/* Something with a box that is kept in the tree. */
typedef struct {
    Box box;            /* 0x00 */
    s32 owner;          /* 0x10: Node */
    s32 object;         /* 0x14 */
    s32 prev;           /* 0x18: Entry */
    s32 next;           /* 0x1c: Entry */
} Entry;

typedef struct {
    s32 head;           /* 0x00: Entry */
    s32 tail;           /* 0x04: Entry */
    u8 flag_08;         /* 0x08 */
    s32 count;          /* 0x0c */
} EntryList;

/* Square of the tree: the entries that fit no quarter of it, and its quarters. */
typedef struct {
    union {
        Box box;        /* 0x00 */
        s32 next_free;  /* 0x00: Node, while it is in the pool */
    } u;
    EntryList entries;  /* 0x10 */
    s32 quarters[4];    /* 0x20: Node */
} Node;

/* A growing array of pointers. */
struct PtrList {
    s32 items;          /* 0x00 */
    s32 count;          /* 0x04 */
    s32 capacity;       /* 0x08 */
    s32 grow;           /* 0x0c */
    u8 clear;           /* 0x10: zero the new room when growing */
    u8 flag11;          /* 0x11 */

    PtrList(s32 room, s32 more) {
        items = av1_fn_0021d208(room * 4);
        count = 0;
        capacity = room;
        grow = more;
        clear = 0;
        flag11 = 0;
    }
};

/* Hands out nodes from blocks of a fixed size. */
typedef struct {
    s32 free;           /* 0x00: Node */
    s32 step;           /* 0x04: nodes in a block */
    s32 blocks;         /* 0x08: PtrList */
} Pool;

typedef struct { u8 bytes[4]; } Item;

#define ENTRY(address) ((Entry *)PS2_PTR(address))
#define NODE(address) ((Node *)PS2_PTR(address))

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ bool list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = index * 4;
        s32 new_size = (index + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return false;
        if (list->items != 0) {
            av1_fn_00380c84(items, list->items, old_size);
            if (list->items != 0) av1_fn_0021d2b8(list->items);
        }
        list->items = items;
        list->capacity += list->grow;
        if (list->clear) av1_fn_00380e38(PS2_PTR(items + old_size), 0, (u32)(new_size - old_size));
    }
    slot = list->items + index * 4;
    after = list->count - index;
    if (after != 0) av1_fn_00380d34(slot + 4, slot, after * 4);
    *(Item *)PS2_PTR(slot) = *item;
    list->count++;
    return true;
}

static __inline__ bool list_push(PtrList *list, const Item *item) { return list_insert(list, list->count, item); }

/* Adds one block of nodes to the pool and links them into its free list. */
static __inline__ bool pool_add_block(Pool *pool, s32 count) {
    s32 block = av1_fn_0021d208(count * (s32)sizeof(Node));
    Node *node, *first, *last;
    u32 i;
    if (block == 0) return false;
    if (!list_push((PtrList *)PS2_PTR(pool->blocks), (const Item *)(const void *)&block)) return false;
#if !defined(__mips__)
    first = last = NODE(block);
#endif
    for (i = 0, node = NODE(block); i < (u32)count; i++) {
        if (i == 0) first = node;
        if (i == (u32)count - 1) last = node;
        node->u.next_free = PS2_ADDR(node + 1);
        node++;
    }
    last->u.next_free = pool->free;
    pool->free = PS2_ADDR(first);
    return true;
}

/* Takes a node from the pool; 0 when there is no memory. */
static __inline__ Node *pool_alloc(Pool *pool) {
    Node *node;
    if (pool->blocks == 0) {
        s32 count = pool->step;
        if (count == 0) {
            pool->blocks = PS2_ADDR(PS2_NEW PtrList(1, 0));
        } else {
            pool->blocks = PS2_ADDR(PS2_NEW PtrList(8, 4));
        }
        pool_add_block(pool, count);
    }
    if (pool->free == 0 && (pool->step == 0 || !pool_add_block(pool, pool->step))) return 0;
    node = NODE(pool->free);
    pool->free = node->u.next_free;
    return node;
}

static __inline__ void entries_construct(EntryList *list) {
    list->tail = 0;
    list->head = 0;
    list->flag_08 = 0;
    list->count = 0;
}

static __inline__ void entries_append(EntryList *list, Entry *entry) {
    if (list->head == 0) {
        list->tail = PS2_ADDR(entry);
        list->head = PS2_ADDR(entry);
        entry->next = 0;
        entry->prev = 0;
    } else {
        entry->next = 0;
        entry->prev = list->tail;
        ENTRY(list->tail)->next = PS2_ADDR(entry);
        list->tail = PS2_ADDR(entry);
    }
    list->count++;
}

static __inline__ void entries_remove(EntryList *list, Entry *entry) {
    if (list->head == PS2_ADDR(entry)) {
        list->head = entry->next;
    } else {
        ENTRY(entry->prev)->next = entry->next;
    }
    if (list->tail == PS2_ADDR(entry)) {
        list->tail = entry->prev;
    } else {
        ENTRY(entry->next)->prev = entry->prev;
    }
    entry->prev = 0;
    entry->next = 0;
    list->count--;
}

/* Takes all entries off a list. */
static __inline__ void entries_clear(EntryList *list) {
    while (list->head != 0) {
        entries_remove(list, ENTRY(list->head));
    }
}

/* Gives a node back; its list is emptied first. */
static __inline__ void pool_free(Pool *pool, Node *node) {
    if (node != 0) {
        entries_clear(&node->entries);
        node->u.next_free = pool->free;
        pool->free = PS2_ADDR(node);
    }
}

static __inline__ Node *pool_new(Pool *pool) {
    Node *node = pool_alloc(pool);
    if (node == 0) {
        return 0;
    }
    entries_construct(&node->entries);
    return node;
}

static __inline__ void box_set(Box *box, f32 left, f32 top, f32 right, f32 bottom) {
    box->left = left;
    box->top = top;
    box->right = right;
    box->bottom = bottom;
}

static __inline__ f32 box_width(const Box *box) { return box->right - box->left; }

static __inline__ f32 box_height(const Box *box) { return box->bottom - box->top; }

/* Makes a node for a square; 0 when the square is too small or there is no memory. */
static __inline__ Node *node_create(Pool *pool, const Box *box, f32 smallest) {
    Node *node;
    if (box_width(box) * box_height(box) < smallest) {
        return 0;
    }
    node = pool_new(pool);
    if (node == 0) {
        return 0;
    }
    box_set(&node->u.box, box->left, box->top, box->right, box->bottom);
    node->quarters[3] = 0;
    node->quarters[2] = 0;
    node->quarters[1] = 0;
    node->quarters[0] = 0;
    return node;
}

/* The quarter of a square that the middle of a box lies in. */
static __inline__ s32 box_quarter(const Box *square, const Box *box) {
    f32 square_x = (square->left + square->right) * 0.5f;
    f32 square_y = (square->top + square->bottom) * 0.5f;
    f32 x = (box->left + box->right) * 0.5f;
    f32 y = (box->top + box->bottom) * 0.5f;
    if (square_x < x) {
        if (square_y < y) {
            return 0;
        }
        return 3;
    }
    if (square_y < y) {
        return 1;
    }
    return 2;
}

/* The square of a quarter; the four overlap. */
static __inline__ Box quarter_box(const Box *square, s32 quarter) {
    Box box;
    f32 x, y;
    f32 half = (square->right - square->left) * 0.5f;
#if !defined(__mips__)
    x = y = 0.0f;
#endif
    switch (quarter) {
    case 0:
        x = (square->left + square->right) * 0.5f + half * 0.25f;
        y = (square->top + square->bottom) * 0.5f + half * 0.25f;
        break;
    case 1:
        x = (square->left + square->right) * 0.5f - half * 0.25f;
        y = (square->top + square->bottom) * 0.5f + half * 0.25f;
        break;
    case 2:
        x = (square->left + square->right) * 0.5f - half * 0.25f;
        y = (square->top + square->bottom) * 0.5f - half * 0.25f;
        break;
    case 3:
        x = (square->left + square->right) * 0.5f + half * 0.25f;
        y = (square->top + square->bottom) * 0.5f - half * 0.25f;
        break;
    }
    box.left = x - half * 0.5f;
    box.top = y - half * 0.5f;
    box.right = x + half * 0.5f;
    box.bottom = y + half * 0.5f;
    return box;
}

static __inline__ bool box_contains(const Box *outer, const Box *inner) {
    return inner->left >= outer->left && inner->right <= outer->right && inner->top >= outer->top &&
           inner->bottom <= outer->bottom;
}

static __inline__ void node_add(Node *self, Entry *entry) {
    entry->owner = PS2_ADDR(self);
    entries_append(&self->entries, entry);
}

/* Puts an entry into the smallest square of the tree that holds it. */
static __inline__ void node_insert(Node *self, Pool *pool, f32 smallest, Entry *entry) {
    s32 quarter = box_quarter(&self->u.box, &entry->box);
    Box box = quarter_box(&self->u.box, quarter);
    if (box_contains(&box, &entry->box)) {
        if (self->quarters[quarter] == 0) {
            self->quarters[quarter] = PS2_ADDR(node_create(pool, &box, smallest));
        }
        if (self->quarters[quarter] != 0) {
            av1_fn_002f5e18(NODE(self->quarters[quarter]), pool, smallest, entry);
            return;
        }
    }
    node_add(self, entry);
}

/* Hands an entry that has left the square to the square above. Returns whether it did. */
static __inline__ bool node_pass_up(Node *self, Entry *entry, Node *above) {
    if (!box_contains(&self->u.box, &entry->box)) {
        if (above != 0) {
            entries_remove(&self->entries, entry);
            node_add(above, entry);
            return true;
        }
    }
    return false;
}

/* Moves an entry into the quarter that holds it, if one does. */
static __inline__ void node_pass_down(Node *self, Pool *pool, f32 smallest, Entry *entry) {
    s32 quarter = box_quarter(&self->u.box, &entry->box);
    Box box = quarter_box(&self->u.box, quarter);
    if (box_contains(&box, &entry->box)) {
        if (self->quarters[quarter] == 0) {
            self->quarters[quarter] = PS2_ADDR(node_create(pool, &box, smallest));
        }
        if (self->quarters[quarter] != 0) {
            entries_remove(&self->entries, entry);
            node_insert(NODE(self->quarters[quarter]), pool, smallest, entry);
        }
    }
}

/* Gives a quarter back to the pool when nothing is left in it. */
static __inline__ void node_trim(Node *self, Pool *pool, s32 quarter) {
    Node *node = NODE(self->quarters[quarter]);
    if (node != 0 && node->quarters[0] == 0 && node->quarters[1] == 0 && node->quarters[2] == 0 &&
        node->quarters[3] == 0 && node->entries.head == 0) {
        pool_free(pool, node);
        self->quarters[quarter] = 0;
    }
}

/* Brings a part of the tree up to date after its entries have moved. */
void func_002F6560(void *node, void *nodes, f32 smallest, void *above) {
    Node *self = (Node *)node;
    Pool *pool = (Pool *)nodes;
    Entry *entry, *next;
    if (self->quarters[0] != 0) func_002F6560(NODE(self->quarters[0]), pool, smallest, self);
    if (self->quarters[1] != 0) func_002F6560(NODE(self->quarters[1]), pool, smallest, self);
    if (self->quarters[2] != 0) func_002F6560(NODE(self->quarters[2]), pool, smallest, self);
    if (self->quarters[3] != 0) func_002F6560(NODE(self->quarters[3]), pool, smallest, self);
    for (entry = ENTRY(self->entries.head); entry != 0; entry = next) {
        next = ENTRY(entry->next);
        if (!node_pass_up(self, entry, (Node *)above)) {
            node_pass_down(self, pool, smallest, entry);
        }
    }
    node_trim(self, pool, 0);
    node_trim(self, pool, 1);
    node_trim(self, pool, 2);
    node_trim(self, pool, 3);
}
