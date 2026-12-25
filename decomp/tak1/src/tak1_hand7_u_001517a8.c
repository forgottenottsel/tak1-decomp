#include "ps2_types.h"

#define SLOT_COUNT 63

/* Table of slots; slot 0 is reserved, so index 0 means "none". */
typedef struct {
    s32 count;
    s32 slots[SLOT_COUNT];
    u32 last;               /* 0x100: slot handed out last */
} SlotTable_1517a8;

static __inline__ u32 next_slot(u32 i) {
    u32 next = i + 1;
    return next > SLOT_COUNT - 1 ? 1 : next;
}

/* Finds a free slot, starting at the last one used and wrapping around; returns 0 when the table is full. */
u32 func_001517A8(SlotTable_1517a8 *table) {
    u32 i;

    if (table->last != SLOT_COUNT && table->slots[table->last] == 0) {
        return table->last;
    }
    i = next_slot(table->last);
    do {
        if (table->slots[i] == 0) {
            return i;
        }
        i = next_slot(i);
    } while (i != table->last);
    return 0;
}
