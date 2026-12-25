#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x14]; s32 stamp; } Owner;
typedef struct Item { u8 pad0[0x40]; s32 owner; s32 next; } Item;
typedef struct { s32 owner; u32 count; } Vote;

#define MAX_VOTES 32

extern s32 av1_g_0043f9a0[];

/* Returns the owner that most list items share, skipping those already stamped this pass, and stamps it. */
s32 func_002E6D00(void *unused, Item **list) {
    Vote votes[MAX_VOTES];
    s32 stamp = av1_g_0043f9a0[0];
    u32 count = 0;
    u32 best;
    u32 i;
    Item *item;

    (void)unused;

    for (item = *list; item != 0; item = (struct Item *)PS2_PTR(item->next)) {
        if (item->owner != 0 && ((Owner *)PS2_PTR(item->owner))->stamp != stamp) {
            u32 slot;
            for (slot = 0; slot < count; slot++) {
                if (votes[slot].owner == item->owner) break;
            }
            if (slot < count) {
                votes[slot].count++;
            } else if (count < MAX_VOTES) {
                votes[count].owner = item->owner;
                votes[count].count = 1;
                count++;
            }
        }
    }
    if (count == 0) return 0;
    best = 0;
    for (i = 1; i < count; i++) {
        if (votes[best].count < votes[i].count) best = i;
    }
    ((Owner *)PS2_PTR(votes[best].owner))->stamp = stamp;
    return PS2_ADDR(votes[best].owner);
}
