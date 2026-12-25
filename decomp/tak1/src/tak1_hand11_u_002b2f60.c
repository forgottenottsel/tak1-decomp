#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441408[]; /* Manager */
extern void av1_fn_00217798(void *list, void *node);
extern void av1_fn_00217960(void *list, void *node);
extern void av1_fn_00217a18(void *list, void *node, void *before);

typedef struct {
    s32 next;        /* 0x00: Entry */
    s32 previous;    /* 0x04: Entry */
    u32 flags;       /* 0x08 */
    u8 pad_0c[8];
    u16 priority;    /* 0x14 */
} Entry;

typedef struct {
    u8 pad_00[0x18];
    s32 entries;     /* 0x18: Entry */
} Manager;

#define MANAGER ((Manager *)(void *)av1_g_00441408)
#define ENTRY_LAST 0x40

/* Moves an entry forward past those with a lower priority. */
static __inline__ void move_up(Entry *entry) {
    for (;;) {
        Entry *previous = (Entry *)PS2_PTR(entry->previous);
        if (previous == 0 || (previous->flags & ENTRY_LAST) || entry->priority >= previous->priority) {
            return;
        }
        av1_fn_00217a18(&MANAGER->entries, previous, entry);
    }
}

/* Sorts the entries by falling priority. Entries marked as last go to the end. */
void func_002B2F60(void) {
    Entry *next = (Entry *)PS2_PTR(MANAGER->entries);
    while (next != 0) {
        Entry *entry = next;
        next = (Entry *)PS2_PTR(entry->next);
        if (entry->flags & ENTRY_LAST) {
            av1_fn_00217798(&MANAGER->entries, entry);
            av1_fn_00217960(&MANAGER->entries, entry);
        } else {
            move_up(entry);
        }
    }
}
