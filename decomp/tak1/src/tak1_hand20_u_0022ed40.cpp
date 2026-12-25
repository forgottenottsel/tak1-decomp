#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern void *av1_fn_00380e38(void *dst, s32 value, u32 size); /* memset */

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
    Array(s32 room, s32 step, u8 clear_new = 0) {
        if (room) data = PS2_ADDR(PS2_NEW Entry[room]);
        else data = 0;
        count = 0;
        capacity = room;
        grow = step;
        clear = clear_new;
        unique = 0;
        if (clear) av1_fn_00380e38(PS2_PTR(data), 0, (u32)room * 4);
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

#define NAME_LAST 31

typedef struct {
    char name[NAME_LAST + 1];
    u8 listed;
    u8 pad21[3];
    s32 field_24;
    Children members;
    s32 listing; /* Array */
} Group;

extern void av1_fn_00381908(char *dst, const char *src, s32 size); /* strncpy */

static __inline__ void children_init(Children *children, s32 room, s32 step) {
    children->entries = PS2_ADDR(PS2_NEW Array(room, step));
    children->owned = 1;
}

/* Sets up a named group; its listing gets room only when it is listed. */
Group *func_0022ED40(Group *self, const char *name, s32 listed, s32 room) {
    children_init(&self->members, room, 8);
    av1_fn_00381908(self->name, name, NAME_LAST);
    self->name[NAME_LAST] = 0;
    self->listed = listed;
    self->field_24 = 0;
    if (listed) {
        self->listing = PS2_ADDR(PS2_NEW Array(room, 128));
        ((Array *)PS2_PTR(self->listing))->unique = 1;
    } else {
        self->listing = PS2_ADDR(PS2_NEW Array(128));
    }
    return self;
}

}
