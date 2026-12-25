#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(void *block);
extern void av1_fn_0021d2b8(void *block);
extern void av1_fn_0029b660(void *object);
extern void av1_fn_002dc2c0(void *object, s32 flags);
extern void av1_fn_003643c0(void *object, s32 flags);
extern void av1_fn_00380d34(void *to, const void *from, s32 size);
extern void av1_fn_00380e38(void *to, s32 value, s32 size);
extern u8 av1_g_004140d8[];
extern s32 av1_g_0042861c;

typedef struct Entry_2ee030 {
    s32 next_free;
    u8 unk4[0xc];
    s32 group;
    s32 owner;
    s32 prev;
    s32 next;
} Entry;

typedef struct {
    s32 head;
    s32 tail;
    s32 unk8;
    s32 count;
} EntryList;

typedef struct {
    u8 unk0[0x10];
    EntryList entries;
} Group;

typedef struct {
    s32 items;
    s32 count;
    u8 unk8[8];
    u8 clears_unused;
} Array;

typedef struct {
    s32 array;
    s32 owns_items;
} OwnedArray;

typedef struct {
    u8 unk0[0x40];
    s32 first_free;
    u8 unk44[0xc];
    OwnedArray entries;
} Registry;

typedef struct {
    u8 unk0[0x30];
    s32 vtable;
    u8 unk34[0x184];
    s32 child;
    s32 names;
    s32 values;
} Object;

#define ENTRY(p) ((Entry *)PS2_PTR(p))
#define ARRAY(p) ((Array *)PS2_PTR(p))

/* Address of one item; a negative index means the last one. */
static __inline__ s32 *array_at(const Array *array, s32 index) {
    if (index >= 0) {
        if (index >= array->count) return NULL;
    } else {
        index = array->count - 1;
    }
    return (s32 *)PS2_PTR(array->items) + index;
}

/* Closes the gap an item leaves; returns 0 when there is no such item. */
static __inline__ s32 array_remove(Array *array, s32 index) {
    s32 *hole;
    s32 after;
    s32 next;

    if (index >= 0) {
        if (index >= array->count) return 0;
    } else {
        index = array->count - 1;
    }
    hole = (s32 *)PS2_PTR(array->items) + index;
    next = index + 1;
    after = array->count - next;
    if (after > 0) av1_fn_00380d34(hole, hole + 1, after * 4);
    array->count--;
    if (array->clears_unused) av1_fn_00380e38((s32 *)PS2_PTR(array->items) + array->count, 0, 4);
    return 1;
}

static __inline__ s32 owned_array_remove(OwnedArray *owned, s32 index) {
    if (owned->owns_items) {
        s32 *item = array_at(ARRAY(owned->array), index);
        if (item) av1_fn_0021d2b8(PS2_PTR(*item));
    }
    return array_remove(ARRAY(owned->array), index);
}

static __inline__ void list_unlink(EntryList *list, Entry *entry) {
    if (list->head == PS2_ADDR(entry)) list->head = entry->next;
    else ENTRY(entry->prev)->next = entry->next;
    if (list->tail == PS2_ADDR(entry)) list->tail = entry->prev;
    else ENTRY(entry->next)->prev = entry->prev;
    entry->prev = 0;
    entry->next = 0;
    list->count--;
}

static __inline__ void leave_group(Entry *entry) {
    Group *group = (Group *)PS2_PTR(entry->group);
    if (group) {
        list_unlink(&group->entries, entry);
        entry->group = 0;
    }
}

static __inline__ void recycle(Registry *registry, Entry *entry) {
    if (entry) {
        entry->next_free = registry->first_free;
        registry->first_free = PS2_ADDR(entry);
    }
}

/* Drops the entry that belongs to the object, if it has one. */
static __inline__ void registry_forget(Registry *registry, const Object *object) {
    s32 count = ARRAY(registry->entries.array)->count;
    s32 i;

    for (i = 0; i < count; i++) {
        Entry *entry = ENTRY(*array_at(ARRAY(registry->entries.array), i));
        if (entry->owner == PS2_ADDR(object)) {
            leave_group(entry);
            recycle(registry, entry);
            owned_array_remove(&registry->entries, i);
            return;
        }
    }
}

/* Destroys the object: takes it out of the world's registry, then frees what it owns. */
void func_002EE030(Object *self, s32 flags) {
    self->vtable = PS2_ADDR(av1_g_004140d8);
    if (av1_g_0042861c) {
        registry_forget((Registry *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042861c + 0x10e0)), self);
    }
    av1_fn_0029b660(self);
    if (self->child) av1_fn_003643c0(PS2_PTR(self->child), 3);
    if (self->names) av1_fn_0021d098(PS2_PTR(self->names));
    if (self->values) av1_fn_0021d098(PS2_PTR(self->values));
    av1_fn_002dc2c0(self, flags);
}
