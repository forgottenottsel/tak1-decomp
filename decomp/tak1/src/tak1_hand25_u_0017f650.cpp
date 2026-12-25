#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

/* A list entry: an address, not necessarily aligned. */
typedef struct {
    s32 address;
} __attribute__((packed)) Entry;

/* What an object points to: only the bits the new object shares with the one that runs the script. */
typedef struct {
    u8 pad000[0x9a];
    u16 bits;           /* 0x09a */
} Shared;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x54];
    s32 shared;         /* 0x0a4 */
    u8 pad0a8[0xc4];
    s32 flags;          /* 0x16c */
    u8 pad170[0x115];
    u8 field_285;       /* 0x285 */
    u8 active;          /* 0x286 */
    u8 pad287[0x211];
    s32 field_498;      /* 0x498 */
} Object;

typedef struct {
    u8 pad000[0xc8];
    s32 self;           /* 0x0c8: the object that runs the script */
} Thread;

/* A growing array of addresses. */
struct Array {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
    u8 field_11;
    Array(s32 room, s32 step) {
        data = PS2_ADDR(PS2_NEW Entry[room]);
        count = 0;
        capacity = room;
        grow = step;
        clear = 0;
        field_11 = 0;
    }
};

extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern s32 av1_fn_002be150(s32 thread, s32 stack, u8 *owned);
extern u8 av1_g_00423308[];
extern u8 av1_g_00444350[];
extern s32 av1_fn_00182390(s32 kind, ps2_u128 position, s32 a2, f32 f12);
extern void av1_fn_0021d348(s32 string);
extern void av1_fn_00288230(s32 sound, ps2_u128 position, s32 a2);
extern void av1_fn_002a2f48(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
extern void av1_fn_002bdf98(s32 thread, s32 stack, s32 value);
extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern s32 av1_fn_002c4f20(u8 *scene, const char *name, s32 a2);
extern void av1_fn_0032ee80(s32 obj);

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void *av1_fn_00380c84(void *dst, const void *src, u32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, u32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);

/* Puts an entry in at a place, growing the array first when it is full. Returns 0 when there is no memory. */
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

static __inline__ u8 array_push(Array *array, const Entry *entry) { return array_insert(array, array->count, entry); }

static __inline__ u8 array_add(Array *array, s32 address) {
    return array_push(array, (const Entry *)&address);
}

static __inline__ void list_destroy(Array *list) {
    if (list != 0) {
        if (list->data != 0) av1_fn_0021d2b8(list->data);
        av1_fn_0021d2b8(PS2_ADDR(list));
    }
}

/* The vector at an address that need not be 16-byte aligned. */
static __inline__ ps2_u128 vec_load(const void *from) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, from);
    return v;
}

/* Frees a popped string when the pop made a copy of it. */
static __inline__ void string_release(s32 string, u8 owned) {
    if (owned) {
        if (string != 0) av1_fn_0021d348(string);
    }
}

static __inline__ void flags_set(Object *obj, s32 bits) { obj->flags |= bits; }
static __inline__ Shared *shared_of(const Object *obj) { return (Shared *)PS2_PTR(obj->shared); }

/* Script op: spawns an object of one kind at every marker called name0..name9, with an effect and a sound each, and
 * pushes the list of new objects (0 when there are none). */
void func_0017F650(s32 thread, s32 stack) {
    u8 owns[3];     /* whether the name, effect and sound strings were copies */
    char name[256];
    const Object *self = (const Object *)PS2_PTR(((const Thread *)PS2_PTR(thread))->self);
    s32 base = av1_fn_002be150(thread, stack, &owns[0]);
    s32 kind = av1_fn_002be098(thread, stack);
    s32 effect = av1_fn_002be150(thread, stack, &owns[1]);
    s32 sound = av1_fn_002be150(thread, stack, &owns[2]);
    Array *made = PS2_NEW Array(8, 8);
    s32 result = PS2_ADDR(made);
    s32 i;

    for (i = 0; i < 10; i++) {
        s32 marker;
        av1_fn_003821d0(name, (const char *)av1_g_00423308, base, i);
        marker = av1_fn_002c4f20(av1_g_00444350, name, 0);
        if (marker != 0) {
            Object *obj = (Object *)PS2_PTR(av1_fn_00182390(kind, vec_load(PS2_PTR(marker)), self->field_498, 0.0f));
            if (obj != 0) {
                shared_of(obj)->bits |= shared_of(self)->bits;
                obj->active = 1;
                obj->field_285 = 1;
                flags_set(obj, 0x20000);
                av1_fn_0032ee80(PS2_ADDR(obj));
                f32 red = kind >= 4 && kind < 8 ? 3.0f : 1.0f;
                av1_fn_002a2f48(effect, PS2_ADDR(&obj->position), 0, 0, 0, 0, 0.0f, red, 1.0f, 1.0f, 0, -1, 0);
                av1_fn_00288230(sound, obj->position, 0);
                array_add(made, PS2_ADDR(obj));
            }
        }
    }
    if (made->count == 0) {
        list_destroy(made);
        result = 0;
    }
    string_release(base, owns[0]);
    string_release(effect, owns[1]);
    string_release(sound, owns[2]);
    av1_fn_002bdf98(thread, stack, result);
}

}
