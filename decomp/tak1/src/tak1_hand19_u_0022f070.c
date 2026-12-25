#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x10];
    s16 adjust;
    s16 index;
    s32 call;
} Methods;

typedef struct {
    s32 field_00;
    s32 methods;
} Object;

/* A list entry: the address of an object, not necessarily aligned. */
typedef struct {
    s32 object;
} __attribute__((packed)) Entry;

typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
} Array;

typedef struct {
    u8 pad00[0x28];
    s32 objects; /* Array of Entry */
} Registry;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern s32 av1_fn_0022f1f0(void *self, s32 id);
extern void av1_fn_0022f378(void *self);
extern void *av1_fn_00380c84(void *dst, const void *src, u32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, u32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);

static __inline__ s32 object_id(Object *object) {
    const Methods *m = (const Methods *)PS2_PTR(object->methods);
    return PS2_CALLFN(s32, (s32), m->call)(PS2_ADDR(object) + m->adjust);
}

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

static __inline__ u8 array_add(Array *array, s32 object) {
    return array_insert(array, array->count, (const Entry *)&object);
}

/* Adds an object to the registry, unless one with its id is there already. */
s32 func_0022F070(Registry *self, Object *object) {
    u8 added;
    if (av1_fn_0022f1f0(self, object_id(object))) return 0;
    added = array_add((Array *)PS2_PTR(self->objects), PS2_ADDR(object));
    av1_fn_0022f378(self);
    return added;
}
