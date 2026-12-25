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
};

/* A wave moving over the water. */
struct Ripple {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0c[8];
    s32 field_14;
    f32 field_18;
    f32 size;
    f32 height;
    f32 per_length;
    u8 field_28;
    u8 pad29[3];
    s32 wave;
    u8 kind;
    u8 everywhere; /* No position is set. */

    Ripple(f32 size_, f32 height_, u8 field_28_, u8 field_30_, s32 wave_, f32 length, f32 x_, f32 y_, f32 z_) {
        size = size_;
        height = height_;
        field_28 = field_28_;
        wave = wave_;
        kind = field_30_;
        x = x_;
        y = y_;
        z = z_;
        per_length = 1.0f / length;
        if (x == 0.0f && y == 0.0f && z == 0.0f) everywhere = 1;
        else everywhere = 0;
        field_14 = 0;
        field_18 = 1.0f;
    }
};

extern void av1_fn_00253a88(s32 a0, f32 a1);
/* A list that may own its entries. */
struct Children {
    s32 entries; /* Array */
    s32 owned;
};

extern s32 av1_g_0043f8b0[]; /* Children, by group and kind */

/* The fades of one group. */
typedef struct {
    Children kinds[2];
} Group;
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void *av1_fn_00380c84(void *dst, const void *src, u32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, u32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);

static __inline__ u8 array_insert(Array *array, s32 at, const Entry *entry) {
    Entry *place;
    s32 after;
    if (array->count == array->capacity) {
        s32 old_size = at * sizeof(Entry);
        s32 new_size = (at + array->grow) * sizeof(Entry);
        s32 data = av1_fn_0021d208(new_size);
        if (data == 0) return 0;
        if (array->data) {
            av1_fn_00380c84(PS2_PTR(data), PS2_PTR(array->data), old_size);
            if (array->data) av1_fn_0021d2b8(array->data);
        }
        array->data = data;
        array->capacity += array->grow;
        if (array->clear) av1_fn_00380e38(PS2_PTR(data + old_size), 0, new_size - old_size);
    }
    place = (Entry *)PS2_PTR(array->data) + at;
    after = array->count - at;
    if (after) av1_fn_00380d34(place + 1, place, after * sizeof(Entry));
    *place = *entry;
    array->count++;
    return 1;
}

static __inline__ u8 array_add(Array *array, const Entry *entry) {
    return array_insert(array, array->count, entry);
}

static __inline__ u8 children_add(Children *children, s32 address) {
    return array_add((Array *)PS2_PTR(children->entries), (const Entry *)&address);
}

/* Creates a ripple for a wave and lists it with its group and kind. */
s32 func_00275D00(s32 kind, f32 size, f32 height, f32 length, s32 field_28, f32 x, f32 y, f32 z, s32 field_30, s32 group, s32 wave) {
    s32 ripple = PS2_ADDR(PS2_NEW Ripple(size, height, field_28, field_30, wave, length, x, y, z));
    children_add(&((Group *)av1_g_0043f8b0)[group].kinds[kind], ripple);
    if (group == 0) av1_fn_00253a88(1, 1.0f);
    return ripple;
}

}
