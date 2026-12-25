#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_002def18(void *from, s32 object, void *to);
extern void av1_fn_002df018(void *list);
extern void av1_fn_002e56b0(void *space, s32 object);
extern void av1_fn_002e5998(void *space, s32 object);
void func_002F1A20(void *scene);
}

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
        capacity = room;
        count = 0;
        grow = more;
        clear = 0;
        flag11 = 0;
    }
};

/* Entry of an object on the manager's list. */
typedef struct {
    s32 next_free;      /* 0x00 */
    s32 unk_04, unk_08, unk_0c;
    s32 owner;          /* 0x10: Owner */
    s32 object;         /* 0x14 */
    s32 prev;           /* 0x18: Entry */
    s32 next;           /* 0x1c: Entry */
} Entry;

typedef struct {
    s32 head;           /* 0x00: Entry */
    s32 tail;           /* 0x04: Entry */
    s32 unk_08;
    s32 count;          /* 0x0c */
} EntryList;

typedef struct {
    u8 pad_00[0x10];
    EntryList entries;  /* 0x10 */
} Owner;

/* Hands out entries from blocks of a fixed size. */
typedef struct {
    s32 free;           /* 0x00: Entry */
    s32 step;           /* 0x04: entries in a block */
    s32 blocks;         /* 0x08: PtrList */
} Pool;

typedef struct {
    s32 list;           /* 0x00: PtrList */
    s32 owns;           /* 0x04: free the items with the list */
} OwnerList;

typedef struct {
    u8 pad_00[0x40];
    Pool pool;          /* 0x40 */
    u8 pad_4c[4];
    OwnerList entries;  /* 0x50 */
} Manager;

typedef struct {
    u8 pad_0000[0x10e0];
    s32 manager;        /* 0x10e0: Manager */
} Game;

/* Object on one of the scene's lists. */
typedef struct {
    s32 object;         /* 0x00 */
    u8 pad_04[0x10];
    s32 next;           /* 0x14: Link */
} Link;

typedef struct {
    s32 head;           /* 0x00: Link */
    s32 pool;           /* 0x04 */
    s32 unk_08;
} LinkList;

typedef struct {
    u8 pad_00[0x38];
    LinkList waiting;   /* 0x38 */
    LinkList active;    /* 0x44 */
    LinkList waiting2;  /* 0x50 */
    LinkList inactive;  /* 0x5c */
    LinkList added;     /* 0x68 */
    LinkList removed;   /* 0x74 */
    u8 space[4];        /* 0x80 */
} Scene;

typedef struct { u8 bytes[4]; } Item;

#define ENTRY(address) ((Entry *)PS2_PTR(address))
#define LINK(address) ((Link *)PS2_PTR(address))
#define MANAGER() ((Manager *)PS2_PTR(((Game *)PS2_PTR(av1_g_0042861c))->manager))
#define LIST(address) ((PtrList *)PS2_PTR(address))

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = index * 4;
        s32 new_size = (index + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return 0;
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
    return 1;
}

static __inline__ u8 list_push(PtrList *list, const Item *item) { return list_insert(list, list->count, item); }

/* The slot of an item, the last one for a negative index; 0 when there is none. */
static __inline__ s32 list_slot(const PtrList *list, s32 index) {
    if (index < 0) {
        index = list->count - 1;
    } else if (index >= list->count) {
        return 0;
    }
    return list->items + index * 4;
}

/* Takes an item out and closes the gap. */
static __inline__ u8 list_remove_at(PtrList *list, s32 index) {
    s32 slot, next, after;
    if (index < 0) {
        index = list->count - 1;
    } else if (index >= list->count) {
        return 0;
    }
    slot = list->items + index * 4;
    next = index + 1;
    after = list->count - next;
    if (after > 0) av1_fn_00380d34(slot, slot + 4, after * 4);
    list->count--;
    if (list->clear) av1_fn_00380e38(PS2_PTR(list->items + list->count * 4), 0, 4);
    return 1;
}

/* Adds one block of entries to the pool and links them into its free list. */
static __inline__ u8 pool_add_block(Pool *pool, s32 count) {
    s32 block = av1_fn_0021d208(count * (s32)sizeof(Entry));
    Entry *entry, *first, *last;
    u32 i;
    if (block == 0) return 0;
    if (!list_push((PtrList *)PS2_PTR(pool->blocks), (const Item *)(const void *)&block)) return 0;
#if !defined(__mips__)
    first = last = ENTRY(block);
#endif
    for (i = 0, entry = ENTRY(block); i < (u32)count; i++) {
        if (i == 0) first = entry;
        if (i == (u32)count - 1) last = entry;
        entry->next_free = PS2_ADDR(entry + 1);
        entry++;
    }
    last->next_free = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

/* Takes an entry from the pool; 0 when there is no memory. */
static __inline__ Entry *pool_alloc(Pool *pool) {
    Entry *entry;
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
    entry = ENTRY(pool->free);
    pool->free = entry->next_free;
    return entry;
}

static __inline__ void pool_free(Pool *pool, Entry *entry) {
    if (entry != 0) {
        entry->next_free = pool->free;
        pool->free = PS2_ADDR(entry);
    }
}

static __inline__ Link *link_next(const LinkList *list, const Link *link) {
    if (link != 0) {
        return LINK(link->next);
    }
    return LINK(list->head);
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

static __inline__ void entry_leave(Entry *entry) {
    Owner *owner = (Owner *)PS2_PTR(entry->owner);
    if (owner != 0) {
        entries_remove(&owner->entries, entry);
        entry->owner = 0;
    }
}

static __inline__ u8 owner_list_remove(OwnerList *self, s32 index) {
    if (self->owns) {
        s32 slot = list_slot(LIST(self->list), index);
        if (slot != 0) {
            av1_fn_0021d2b8(*(s32 *)PS2_PTR(slot));
        }
    }
    return list_remove_at(LIST(self->list), index);
}

/* Takes the entry of an object off the manager's list. */
static __inline__ void manager_remove(Manager *self, s32 object) {
    s32 i, count = LIST(self->entries.list)->count;
    for (i = 0; i < count; i++) {
        Entry *entry = ENTRY(*(s32 *)PS2_PTR(list_slot(LIST(self->entries.list), i)));
        if (entry->object == object) {
            entry_leave(entry);
            pool_free(&self->pool, entry);
            owner_list_remove(&self->entries, i);
            break;
        }
    }
}

static __inline__ Entry *entry_construct(Entry *entry, s32 object) {
    entry->next_free = 0;
    entry->object = object;
    entry->unk_04 = 0;
    entry->unk_08 = 0;
    entry->unk_0c = 0;
    entry->owner = 0;
    return entry;
}

/* What the pool hands out: an entry, or 0 when there was no memory. */
class EntryRef {
public:
    s32 entry;          /* 0x00: Entry */

    EntryRef(const Entry *from) : entry(PS2_ADDR(from)) {}
};

static __inline__ EntryRef pool_new(Pool *pool) {
    Entry *entry = pool_alloc(pool);
    if (entry == 0) {
        return EntryRef(0);
    }
    return EntryRef(entry);
}

/* Puts an object on the manager's list. */
static __inline__ void manager_add(Manager *self, s32 object) {
    Entry *entry = ENTRY(pool_new(&self->pool).entry);
    if (entry != 0) {
        s32 address = PS2_ADDR(entry_construct(entry, object));
        list_push(LIST(self->entries.list), (const Item *)(const void *)&address);
    }
}

/* Takes the objects that were removed out of the scene and brings those that were added into it. */
void func_002F1A20(void *scene) {
    Scene *self = (Scene *)scene;
    Link *link = 0;
    while ((link = link_next(&self->removed, link)) != 0) {
        s32 object = link->object;
        if (av1_fn_002def18(&self->waiting, object, &self->waiting2) == 0) {
            av1_fn_002def18(&self->active, object, &self->inactive);
            av1_fn_002e5998(self->space, object);
            manager_remove(MANAGER(), object);
        }
    }
    av1_fn_002df018(&self->removed);
    while ((link = link_next(&self->added, link)) != 0) {
        s32 object = link->object;
        if (av1_fn_002def18(&self->waiting2, object, &self->waiting) == 0) {
            av1_fn_002def18(&self->inactive, object, &self->active);
            av1_fn_002e56b0(self->space, object);
            manager_add(MANAGER(), object);
        }
    }
    av1_fn_002df018(&self->added);
}
