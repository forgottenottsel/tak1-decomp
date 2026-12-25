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
    /* Nothing is allocated before the first entry. */
    Array(s32 step) {
        data = 0;
        count = 0;
        capacity = 0;
        grow = step;
        clear = 0;
        unique = 0;
    }
};

/* A list that may own its entries. */
struct Children {
    s32 entries; /* Array */
    s32 owned;
};

extern char *av1_fn_00381908(char *dst, const char *src, u32 size);

struct Group {
    char name[32];
    u8 unique;
    s32 field_24;
    Children children;
    s32 members; /* Array */
};

static __inline__ void children_init(Children *children, s32 room, s32 step) {
    children->entries = PS2_ADDR(PS2_NEW Array(room, step));
    children->owned = 1;
}

/* Sets up a named, empty group. A unique one keeps each member once. */
Group *func_0022EC28(Group *self, const char *name, s32 unique) {
    children_init(&self->children, 8, 8);
    av1_fn_00381908(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = 0;
    self->unique = unique;
    self->field_24 = 0;
    if (unique) {
        Array *members = PS2_NEW Array(8, 128);
        self->members = PS2_ADDR(members);
        members->unique = 1;
    } else {
        self->members = PS2_ADDR(PS2_NEW Array(128));
    }
    return self;
}

}
