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

/* Script op: pops an index and a list, removes that item, and pushes whether it worked. */
void func_0017EFF0(s32 thread, s32 stack) {
    s32 removed = 0;
    s32 index = av1_fn_002be098(thread, stack);
    List *list = (List *)PS2_PTR(av1_fn_002be098(thread, stack));

    if (list != 0 && index >= 0) removed = list_remove_at(list, index);
    av1_fn_002bdf98(thread, stack, removed);
}
