#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
/* Constructor, start-up and destructor of a track. */
extern void *av1_fn_0027bc78(void *track);
extern s32 av1_fn_0027c680(void *track, s32 a1, s32 a2);
extern void av1_fn_0027be48(void *track, s32 mode);
extern void *av1_fn_00380c84(void *to, const void *from, s32 size);
extern void *av1_fn_00380d34(void *to, const void *from, s32 size);
extern void *av1_fn_00380e38(void *to, s32 value, s32 size);

typedef struct { u8 bytes[4]; } Item;

/* A growing array of pointers. */
typedef struct {
    s32 items;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;       /* zero the new room when growing */
} PtrList;

typedef struct { u8 bytes[0x2f0]; } Track;
typedef struct { s32 tracks; } Tracks;

enum { DESTROY_AND_FREE = 3 };

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = index * 4;
        s32 new_size = (index + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return 0;
        if (list->items != 0) {
            av1_fn_00380c84(PS2_PTR(items), PS2_PTR(list->items), old_size);
            if (list->items != 0) av1_fn_0021d2b8(list->items);
        }
        list->items = items;
        list->capacity += list->grow;
        if (list->clear) av1_fn_00380e38(PS2_PTR(items + old_size), 0, new_size - old_size);
    }
    slot = list->items + index * 4;
    after = list->count - index;
    if (after != 0) av1_fn_00380d34(PS2_PTR(slot + 4), PS2_PTR(slot), after * 4);
    *(Item *)PS2_PTR(slot) = *item;
    list->count++;
    return 1;
}

static __inline__ u8 list_push(PtrList *list, s32 pointer) {
    return list_insert(list, list->count, (const Item *)(const void *)&pointer);
}

static __inline__ void track_delete(void *track) {
    if (track != 0) av1_fn_0027be48(track, DESTROY_AND_FREE);
}

/* Makes a track and adds it to the list. Returns 0 when that fails. */
void *func_0027AA00(Tracks *self, s32 a1, s32 a2) {
    void *track = av1_fn_0027bc78(PS2_PTR(av1_fn_0021d158(sizeof(Track))));
    if (!av1_fn_0027c680(track, a1, a2)) {
        track_delete(track);
        return 0;
    }
    if (!list_push((PtrList *)PS2_PTR(self->tracks), PS2_ADDR(track))) {
        track_delete(track);
        return 0;
    }
    return track;
}
