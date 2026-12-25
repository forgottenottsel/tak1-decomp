#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 next;       /* 0x00: Entry * */
    s32 id;         /* 0x04 */
    u16 kind;       /* 0x08 */
    u8 pad0a[2];
    s8 name[0x20];  /* 0x0c */
    s32 owner;      /* 0x2c */
    s32 size;       /* 0x30 */
} Entry;

/* What the current search looks for, and where to put what it finds (each may be 0). */
typedef struct {
    u8 pad00[0x3c];
    s32 current;    /* 0x3c: Entry * */
    u16 kind;       /* 0x40 */
    u8 pad42[2];
    s32 name;       /* 0x44: const s8 * */
    s32 owner;      /* 0x48 */
    s32 out_kind;   /* 0x4c: u16 * */
    s32 out_name;   /* 0x50: s32 * */
    s32 out_size;   /* 0x54: s32 * */
    s32 out_owner;  /* 0x58: s32 * */
} Search;

extern s32 av1_fn_0028be20(const s8 *a, const s8 *b); /* compares paths, ignoring case */
extern u8 av1_g_00441178[];
#define SEARCH ((Search *)av1_g_00441178)
#define ENTRY(p) ((Entry *)PS2_PTR(p))

enum { ANY_KIND = 0xfffe };

/* Finds the next entry that fits the search, starting at `first`; returns its id, or 0. */
s32 func_0028BAC8(s32 first) {
    s32 found = 0;
    Entry *entry;
    s32 id;

    SEARCH->current = first;
    while (SEARCH->current != 0) {
        u16 wanted_kind = SEARCH->kind;
        u16 kind;
        s32 name, owner, wanted_name, wanted_owner;

        /* a value nobody asked for counts as equal */
        kind = ANY_KIND;
        if (wanted_kind != ANY_KIND) kind = ENTRY(SEARCH->current)->kind;
        name = 0;
        wanted_name = SEARCH->name;
        if (wanted_name != 0) name = PS2_ADDR(ENTRY(SEARCH->current)->name);
        owner = 0;
        wanted_owner = SEARCH->owner;
        if (wanted_owner != 0) owner = ENTRY(SEARCH->current)->owner;
        if (kind == wanted_kind && owner == wanted_owner) {
            if (name == 0) {
                if (wanted_name == 0) found = 1;
            } else if (wanted_name != 0) {
                found = av1_fn_0028be20((const s8 *)PS2_PTR(name), (const s8 *)PS2_PTR(wanted_name)) == 0;
            }
        }
        if (found) break;
        SEARCH->current = ENTRY(SEARCH->current)->next;
    }
    if (SEARCH->current == 0) return 0;
    if (SEARCH->out_kind != 0) *(u16 *)PS2_PTR(SEARCH->out_kind) = ENTRY(SEARCH->current)->kind;
    if (SEARCH->out_name != 0) *(s32 *)PS2_PTR(SEARCH->out_name) = PS2_ADDR(ENTRY(SEARCH->current)->name);
    if (SEARCH->out_size != 0) *(s32 *)PS2_PTR(SEARCH->out_size) = ENTRY(SEARCH->current)->size;
    if (SEARCH->out_owner != 0) *(s32 *)PS2_PTR(SEARCH->out_owner) = ENTRY(SEARCH->current)->owner;
    entry = ENTRY(SEARCH->current);
    id = entry->id;
    SEARCH->current = entry->next;
    return id;
}
