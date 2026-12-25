#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

/* A list entry: an address, not necessarily aligned. */
typedef struct {
    s32 address;
} __attribute__((packed)) Entry;

struct Array {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
    u8 unique;
    Array(s32 room, s32 step) {
        data = PS2_ADDR(PS2_NEW Entry[room]);
        count = 0;
        capacity = room;
        grow = step;
        clear = 0;
        unique = 0;
    }
};

typedef struct {
    s32 entries; /* Array */
    s32 field_04;
    s32 owned;
    s32 field_0c;
    s32 slots[4];
    s32 methods;
} Table;

extern u8 av1_g_0041a250[]; /* method table */

/* Sets up an empty table. */
Table *func_0034CBD8(Table *self) {
    s32 i;
    self->methods = PS2_ADDR(av1_g_0041a250);
    self->entries = PS2_ADDR(PS2_NEW Array(8, 8));
    ((Array *)PS2_PTR(self->entries))->unique = 1;
    self->owned = 1;
    self->field_04 = 0;
    self->field_0c = 0;
    for (i = 0; i < 4; i++) self->slots[i] = 0;
    return self;
}

}
