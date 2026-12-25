#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_00385390(const char *a, const char *b, u32 n);

typedef struct {
    u8 pad00[0xb0];
    char name[16]; /* 0xb0 */
    u8 padc0[9];
    u8 id;         /* 0xc9 */
    u8 padca[0x26];
} Entry;

typedef struct {
    u16 count;
    u16 pad02;
    s32 entries; /* Entry[count] */
} EntryTable;

#define NAME_MAX 16u

/* Finds the entry called name (case-insensitive, first 16 characters); writes its id, or 0xff if there is none. */
s32 func_002C09A8(EntryTable *table, u8 *id, const char *name) {
    Entry *e = (Entry *)PS2_PTR(table->entries);
    s32 i;
    for (i = 0; i < table->count; i++, e++) {
        const char *entry_name = e->name;
        u32 len = (u32)av1_fn_00381438(name);
        u32 n;
        if (len < NAME_MAX) {
            n = len;
        } else {
            n = NAME_MAX;
        }
        if (av1_fn_00385390(name, entry_name, n) == 0) {
            *id = e->id;
            return 1;
        }
    }
    *id = 0xff;
    return 0;
}
