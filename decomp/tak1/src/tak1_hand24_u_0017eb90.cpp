#include "ps2_vu0_mmi.h"

#include "ps2_types.h"
#include "ps2_new.h"

/* A growing array of words. */
struct List {
    s32 items;     /* 0x00 */
    s32 count;     /* 0x04 */
    s32 capacity;  /* 0x08 */
    s32 grow_by;   /* 0x0c */
    u8 is_shared;  /* 0x10 */
    u8 is_sorted;  /* 0x11 */

    List(s32 room) {
        items = PS2_ADDR(PS2_NEW s32[room]);
        capacity = room;
        grow_by = room;
        count = 0;
        is_shared = 0;
        is_sorted = 0;
    }
};

extern "C" {
extern void av1_fn_002bdf98(s32 thread, s32 stack, s32 value); /* pushes a script value */
}

/* Script call: returns a new, empty list with room for eight items. */
extern "C" void func_0017EB90(s32 thread, s32 stack) {
    av1_fn_002bdf98(thread, stack, PS2_ADDR(PS2_NEW List(8)));
}
