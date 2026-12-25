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

/* A list that may own its entries. */
struct Children {
    s32 entries; /* Array */
    s32 owned;
};

typedef struct {
    Children textures;
    Children animations;
} Library;

static __inline__ void children_init(Children *children, s32 room, s32 step) {
    children->entries = PS2_ADDR(PS2_NEW Array(room, step));
    children->owned = 1;
}

/* Sets up an empty library. */
Library *func_0027A908(Library *self) {
    children_init(&self->textures, 8, 8);
    children_init(&self->animations, 1, 1);
    return self;
}

}
