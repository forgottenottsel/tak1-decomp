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

    Children(s32 room, s32 step, s32 owned_) {
        entries = PS2_ADDR(PS2_NEW Array(room, step));
        owned = owned_;
    }
};

/* Two blocks of data and their addresses. */
struct Pair {
    s32 count;
    u8 pad04[0x1c];
    s32 first;
    s32 second;
    u8 first_data[0x24];
    u8 second_data[12];

    Pair() {
        count = 2;
        first = PS2_ADDR(first_data);
        second = PS2_ADDR(second_data);
    }
};

struct Slot {
    u8 pad00[24];

    Slot() {} /* The loop over the three slots stays in the program. */
};

struct Font {
    Children pages;
    u8 pad08[8];
    Children field_10;
    Pair field_18;
    Pair field_70;
    u8 padc8[0x18];
    Children field_e0;
    f32 field_e8;
    f32 field_ec;
    Slot slots[3];
    f32 field_138;
    f32 field_13c;
    f32 field_140;
    Children field_144;
    u8 pad14c[8];
    f32 field_154;
    u8 pad158[0x154];
    s32 field_2ac;
    u8 pad2b0[0x34];
    s32 field_2e4;

    Font() : pages(8, 8, 1), field_10(10, 1, 1), field_e0(4, 4, 1), field_144(1, 1, 0) {
        field_e8 = 0.0f;
        field_ec = 0.0f;
        field_138 = field_13c = field_140 = field_e8;
        field_154 = field_e8;
        field_2ac = 0;
        field_2e4 = 0;
    }
};

/* Sets up an empty font. */
Font *func_0027BC78(Font *self) {
    return new (self) Font();
}

}
