#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 items; s32 count; u8 pad8[8]; u8 clear_unused; } List;
typedef struct { s32 list; s32 owns_items; } Registry;
typedef struct { u8 pad0[8]; Registry entries; } Console;

extern s32 av1_fn_0022c040(void *self, const char *name);
extern void av1_fn_0022ee80(void *item, s32 flags);
extern void av1_fn_00380d34(void *dst, const void *src, s32 size);
extern void av1_fn_00380e38(void *dst, s32 value, s32 size);

/* Slot `i` of a list; a negative index means the last one. */
static __inline__ void **list_at(List *list, s32 i) {
    if (i < 0) {
        i = list->count - 1;
    } else if (i >= list->count) {
        return 0;
    }
    return &((void **)PS2_PTR(list->items))[i];
}

/* Removes slot `i` and closes the gap. */
static __inline__ s32 list_remove(List *list, s32 i) {
    void **slot;
    s32 next;
    s32 after;

    if (i < 0) {
        i = list->count - 1;
    } else if (i >= list->count) {
        return 0;
    }
    slot = &((void **)PS2_PTR(list->items))[i];
    next = i + 1;
    after = list->count - next;
    if (after > 0) av1_fn_00380d34(slot, slot + 1, after * 4);
    list->count--;
    if (list->clear_unused) av1_fn_00380e38(&((void **)PS2_PTR(list->items))[list->count], 0, 4);
    return 1;
}

static __inline__ s32 registry_remove(Registry *self, s32 i) {
    if (self->owns_items) {
        void **slot = list_at((List *)PS2_PTR(self->list), i);
        if (slot != 0 && *slot != 0) av1_fn_0022ee80(*slot, 3);
    }
    return list_remove((List *)PS2_PTR(self->list), i);
}

/* Unregisters a console entry by name; entry 0 is permanent. Returns whether one was removed. */
s32 func_0022A950(Console *self, const char *name) {
    s32 i = av1_fn_0022c040(self, name);

    if (i < 0) return 0;
    if (i == 0) return 0;
    return registry_remove(&self->entries, i);
}
