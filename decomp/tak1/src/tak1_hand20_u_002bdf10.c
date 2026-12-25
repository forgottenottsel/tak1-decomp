#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 hash; u8 pad04[0x10]; } Entry;
typedef struct { u8 pad00[0x14]; u32 count; u8 pad18[0x10]; s32 entries; } Table;
typedef struct { u8 pad00[0x1c]; s32 table; } Program;

#define ENTRIES(table) ((const Entry *)PS2_PTR((table)->entries))

extern s32 av1_fn_00381438(const char *text);
extern s32 av1_fn_002878b0(const char *text, s32 length, s32 seed);

/* The number of the script function with this name, or -1. */
s32 func_002BDF10(const Program *self, const char *name) {
    s32 hash = av1_fn_002878b0(name, av1_fn_00381438(name), 0);
    const Table *table = (const Table *)PS2_PTR(self->table);
    u32 i;

    for (i = 0; i < table->count; i++) {
        if (hash == ENTRIES(table)[i].hash) return i;
    }
    return -1;
}
