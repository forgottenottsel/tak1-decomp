#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[4]; u8 active; } Item;
typedef struct { s32 items; s32 count; } List;
typedef struct { u8 pad0[0x148]; s16 adjust; u8 pad14a[2]; s32 refresh; } GroupTable;
typedef struct { s32 list; u8 pad4[0x1c]; s32 table; } Group;

/* Slot `i` of a list; a negative index means the last one. */
static __inline__ Item **list_at(List *list, s32 i) {
    if (i < 0) {
        i = list->count - 1;
    } else if (i >= list->count) {
        return 0;
    }
    return &((Item **)PS2_PTR(list->items))[i];
}

static __inline__ s32 list_count(const List *list) { return list->count; }

/* Activates every item of the group and refreshes it. */
s32 func_0034D1D8(Group *self) {
    s32 i;

    for (i = 0; i < list_count((List *)PS2_PTR(self->list)); i++) (*list_at((List *)PS2_PTR(self->list), i))->active = 1;
    PS2_CALLFN(void, (void *), ((GroupTable *)PS2_PTR(self->table))->refresh)((u8 *)self + ((GroupTable *)PS2_PTR(self->table))->adjust);
    return 1;
}
