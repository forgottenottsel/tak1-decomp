#include "ps2_types.h"

extern s32 av1_fn_00385390(const s8 *a0, const s8 *a1, u32 a2);

struct Entry {
    s8 name[0x18];
    s8 type[0x20];
    s32 a;
    s32 b;
};

struct Table {
    s32 pad0;
    s32 pad4;
    s32 count;
    struct Entry entries[1];
};

struct Entry *func_00123990(struct Table *tbl, const s8 *name, const s8 *type,
                            s32 a, s32 b, u32 flags, struct Entry *prev) {
    s32 i;
    s32 start;
    struct Entry *e;

    if (prev == 0) {
        start = 0;
    } else {
        start = (s32)(prev - tbl->entries) + 1;
    }

    for (i = start; i < tbl->count; i++) {
        e = &tbl->entries[i];
        if ((flags & 4) && e->a != a) {
            continue;
        }
        if ((flags & 8) && e->b != b) {
            continue;
        }
        if ((flags & 2) && av1_fn_00385390(e->type, type, 0x20) != 0) {
            continue;
        }
        if ((flags & 1) && av1_fn_00385390(e->name, name, 0x18) != 0) {
            continue;
        }
        return e;
    }
    return 0;
}
