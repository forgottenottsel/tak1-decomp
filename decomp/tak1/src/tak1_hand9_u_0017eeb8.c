#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern void av1_fn_002bdf98(s32 thread, s32 stack, s32 value);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(s32 to, s32 value, s32 size);

/* A growing array of 32-bit items. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the slots that become free */
} List;

static __inline__ s32 *list_at(const List *list, s32 index) { return (s32 *)PS2_PTR(list->items + index * 4); }

static __inline__ s32 list_count(const List *list) { return list->count; }

/* Removes the item at an index (negative: the last one). Returns 0 when there is no such item. */
static __inline__ u8 list_remove_at(List *list, s32 index) {
    s32 slot;
    s32 next;
    s32 after;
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
    if (list->clear) av1_fn_00380e38(list->items + list->count * 4, 0, 4);
    return 1;
}

/* Script op: pops an item and a list, removes the item's first occurrence, and pushes its index or -1. */
void func_0017EEB8(s32 thread, s32 stack) {
    s32 found = -1;
    s32 item = av1_fn_002be098(thread, stack);
    List *list = (List *)PS2_PTR(av1_fn_002be098(thread, stack));

    if (list != 0) {
        s32 i;
        for (i = 0; i < list_count(list); i++) {
            if (item == *list_at(list, i)) {
                if (list_remove_at(list, i)) found = i;
                break;
            }
        }
    }
    av1_fn_002bdf98(thread, stack, found);
}
