#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(void *block);

typedef struct {
    s32 text;
    s32 is_optional;
    u8 is_active;
    u8 is_fixed;
    u8 unka[2];
} Name;

typedef struct {
    s32 count;
    s32 unk4;
    s32 active_count;
    s32 names;
} NameTable;

typedef struct {
    s32 pair_count;
    u8 unk4[0x10];
    s32 table;
    s32 active_count;
    s32 name_count;
    s32 slot_of_name;
    s32 name_of_slot;
} PairTable;

#define NAMES(table) ((Name *)PS2_PTR((table)->names))
#define S32S(p) ((s32 *)PS2_PTR(p))

/* Frees both number lists. */
static __inline__ void free_numbers(PairTable *self) {
    if (self->slot_of_name) av1_fn_0021d348(PS2_PTR(self->slot_of_name));
    if (self->name_of_slot) av1_fn_0021d348(PS2_PTR(self->name_of_slot));
    self->slot_of_name = 0;
    self->name_of_slot = 0;
}

/* Attaches a name table: numbers its names and counts the pairs that contain an active name. */
s32 func_002F4558(PairTable *self, NameTable *table) {
    s32 active;
    s32 inactive;
    s32 i;

    if (self->table || !table) return 0;
    self->slot_of_name = av1_fn_0021d208(table->count * 4);
    if (!self->slot_of_name) return 0;
    self->name_of_slot = av1_fn_0021d208(table->count * 4);
    if (!self->name_of_slot) {
        if (self->slot_of_name) av1_fn_0021d348(PS2_PTR(self->slot_of_name));
        return 0;
    }
    active = 0;
    inactive = table->active_count;
    for (i = 0; i < table->count; i++) {
        if (NAMES(table)[i].is_active) {
            if (active >= table->active_count) goto failed;
            S32S(self->slot_of_name)[i] = active;
            S32S(self->name_of_slot)[active] = i;
            active++;
        } else {
            if (inactive >= table->count) goto failed;
            S32S(self->slot_of_name)[i] = inactive;
            S32S(self->name_of_slot)[inactive] = i;
            inactive++;
        }
    }
    if (active != table->active_count) {
        free_numbers(self);
        return 0;
    }
    if (inactive != table->count) {
    failed:
        free_numbers(self);
        return 0;
    }
    self->table = PS2_ADDR(table);
    self->active_count = table->active_count;
    self->name_count = table->count;
    self->pair_count = ((self->name_count * 2 - self->active_count) * self->active_count + self->active_count) >> 1;
    return 1;
}
