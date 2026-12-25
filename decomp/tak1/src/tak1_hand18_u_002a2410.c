#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern s32 av1_fn_0028d5c0(s32 id, const void *kind, s32 owner, s32 flags);
extern s32 av1_fn_0028e020(s32 list, s32 index);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(s32 to, s32 value, s32 size);
extern s32 av1_fn_00385298(s32 a, s32 b);
extern u8 av1_g_00429a40[];

typedef struct { u16 count; } __attribute__((packed)) NameList; /* not aligned */

typedef struct {
    s32 name;
    u16 file;
    u16 index;
} Entry;

typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 zero_fill;
} Array;

#define ENTRIES(array) ((Entry *)PS2_PTR((array)->data))

/* Entry at `index` (negative means the last one), or null when out of range. */
static __inline__ Entry *array_at(Array *array, s32 index) {
    if (index >= 0) {
        if (index >= array->count) return 0;
    } else {
        index = array->count - 1;
    }
    return &ENTRIES(array)[index];
}

/* Inserts an entry at `index` (out of range means at the end), growing the array when it is full. */
static __inline__ void array_insert(Array *array, s32 index, const Entry *entry) {
    s32 slot;
    s32 rest;
    if (index < 0 || index > array->count) index = array->count;
    if (array->count == array->capacity) {
        s32 old_size = array->count * (s32)sizeof(Entry);
        s32 new_size = (array->count + array->grow) * (s32)sizeof(Entry);
        s32 data = av1_fn_0021d208(new_size);
        if (data == 0) return;
        if (array->data != 0) {
            av1_fn_00380c84(data, array->data, old_size);
            if (array->data != 0) av1_fn_0021d2b8(array->data);
        }
        array->data = data;
        array->capacity += array->grow;
        if (array->zero_fill) av1_fn_00380e38(data + old_size, 0, new_size - old_size);
    }
    slot = array->data + index * (s32)sizeof(Entry);
    rest = array->count - index;
    if (rest != 0) av1_fn_00380d34(slot + (s32)sizeof(Entry), slot, rest * (s32)sizeof(Entry));
    *(Entry *)PS2_PTR(slot) = *entry;
    array->count++;
}

/* Adds the names of a file to an array that is kept sorted by name. */
void func_002A2410(s32 owner, s32 file, u16 id, Array *array) {
    s32 names = av1_fn_0028d5c0(id, av1_g_00429a40, owner, 0);
    s32 i;
    if (names == 0) return;
    for (i = 0; i < ((NameList *)PS2_PTR(names))->count; i++) {
        Entry entry;
        s32 at;
        entry.name = av1_fn_0028e020(names, i);
        entry.file = (u16)file;
        entry.index = (u16)i;
        for (at = 0; at < array->count; at++) {
            if (av1_fn_00385298(entry.name, array_at(array, at)->name) <= 0) break;
        }
        array_insert(array, at, &entry);
    }
}
