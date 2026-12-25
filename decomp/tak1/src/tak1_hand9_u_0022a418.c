#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern s32 av1_fn_0022a7d8(void *self, s32 group);
extern s32 av1_fn_0022ed40(s32 mem, const char *name, s32 a2, s32 a3);
extern void av1_fn_0022f1e0(s32 group);
extern u8 av1_g_003e55a0[];
extern const char av1_g_004283b0[]; /* "global" */

typedef struct {
    s32 items;
    s32 count;
    s32 capacity;
    s32 step;
    u8 clear_unused;
    u8 owned;
} List;

typedef struct {
    s32 list;
    s32 owns_items;
} ListRef;

typedef struct {
    s32 values[4];
} Slot;

typedef struct {
    s32 pad_00;
    s32 is_open;
    ListRef groups;
    s32 current;
    s32 pad_14;
    s32 pad_18;
    s32 slots;
    s32 slot_count;
    s32 pad_24;
} Registry;

#define LIST(ref) ((List *)PS2_PTR((ref)->list))

static __inline__ void ref_init(ListRef *ref, s32 capacity, s32 step, s32 owns_items) {
    List *list = (List *)PS2_PTR(av1_fn_0021d158(sizeof(List)));
    s32 items = av1_fn_0021d208(capacity * 4);
    ref->list = PS2_ADDR(list);
    list->items = items;
    list->capacity = capacity;
    list->step = step;
    list->clear_unused = 0;
    list->owned = 0;
    list->count = 0;
    ref->owns_items = owns_items;
}

static __inline__ s32 *list_at(const List *list, s32 i) {
    if (i >= 0) {
        if (i >= list->count) return NULL;
    } else {
        i = list->count - 1;
    }
    return (s32 *)PS2_PTR(list->items) + i;
}

/* Sets up the registry with its "global" group and the default slots. */
s32 func_0022A418(Registry *self) {
    s32 group;
    s32 i;

    ref_init(&self->groups, 70, 4, 1);
    LIST(&self->groups)->owned = 1;
    self->is_open = 1;
    self->pad_00 = 0;
    group = av1_fn_0022ed40(av1_fn_0021d158(0x34), av1_g_004283b0, 1, 60);
    av1_fn_0022f1e0(group);
    av1_fn_0022a7d8(self, group);
    self->current = *list_at(LIST(&self->groups), 0);
    self->pad_14 = 0;
    self->pad_18 = 0;
    self->slot_count = 10;
    self->slots = av1_fn_0021d208(10 * sizeof(Slot));
    for (i = 0; i < self->slot_count; i++) {
        ((Slot *)PS2_PTR(self->slots))[i] = ((const Slot *)(const void *)av1_g_003e55a0)[i];
    }
    self->pad_24 = 0;
    return PS2_ADDR(self);
}
