#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 flags; u8 pad04[0xcc]; } Entry;
typedef struct { u8 pad000[0x30c]; s32 entries; u8 pad310[8]; s32 current; } Table;

extern void av1_fn_001c48a8(void *table, s32 entry);
extern void av1_fn_001c4490(void *table);

static __inline__ u64 entry_flags(const Entry *entry) { return entry->flags; }

/* Refreshes a table's current entry; 0 when that entry is not ready, and then no entry is current any more. */
s32 func_001C43D8(Table *self, s32 unused) {
    (void)unused;
    if (self->current != 0) {
        if (!((entry_flags(&((const Entry *)PS2_PTR(self->entries))[self->current]) >> 1) & 1)) {
            av1_fn_001c48a8(self, 0);
            return 0;
        }
        av1_fn_001c4490(self);
    }
    return 1;
}
