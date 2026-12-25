/* Movie library: the list of data streams found so far. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u64 key;    /* 0x00 */
    u64 kind;   /* 0x08 */
    s32 data;   /* 0x10: address */
    s32 size;   /* 0x14 */
} Entry;

typedef struct {
    u8 pad00[0x44];
    s32 entries; /* 0x44: address */
    s32 count;   /* 0x48 */
} Table;

typedef struct {
    u8 pad00[0x40];
    s32 table; /* 0x40: address */
} Owner;

#define TABLE_SIZE 64
#define KIND 1 /* column of the type table */

extern u64 av1_fn_0036ea20(s32 type, s32 id); /* the key of an entry */
extern u64 av1_g_003e9730[][2]; /* two values for each type, the second is its kind */

/* Finds the data of an entry, or adds the entry when it is new; returns the data it had before. */
void *func_0036EDC8(Owner *owner, s32 type, s32 id, void *data, s32 size) {
    Table *table = (Table *)PS2_PTR(owner->table);
    Entry *entries = (Entry *)PS2_PTR(table->entries);
    void *found = 0;
    u64 key = av1_fn_0036ea20(type, id);
    s32 i;

    for (i = 0; i < table->count; i++) {
        if (key == entries[i].key) {
            found = PS2_PTR(entries[i].data);
            break;
        }
    }
    if (i < TABLE_SIZE) {
        Entry *entry = &entries[i];

        table->count++;
        entry->key = key;
        entry->kind = av1_g_003e9730[type][KIND];
        entry->data = PS2_ADDR(data);
        entry->size = size;
    }
    return found;
}
