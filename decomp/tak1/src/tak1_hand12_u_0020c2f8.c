#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 minX, minZ, maxX, maxZ; } Rect_20c2f8;

/* Handles are kept without alignment. */
typedef struct { u8 bytes[4]; } Handle_20c2f8;

/* Growing list of handles. */
typedef struct {
    s32 data;     /* 0x00 */
    s32 count;    /* 0x04 */
    s32 capacity; /* 0x08 */
    s32 step;     /* 0x0c: how much to grow by */
    u8 clear;     /* 0x10: new room is filled with zeros */
} List_20c2f8;

typedef struct {
    u8 pad00[0x14];
    Handle_20c2f8 object; /* 0x14 */
    u8 pad18[4];
    s32 next;             /* 0x1c */
} Entry_20c2f8;

/* A square of the ground with the objects that lie on it and its four quarters. */
typedef struct {
    Rect_20c2f8 area; /* 0x00 */
    s32 entries;      /* 0x10 */
    u8 pad14[0xc];
    s32 quarters[4];  /* 0x20 */
} Square_20c2f8;

extern void av1_fn_0020c2f8(s32 square, void *found, const void *area);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_00380c84(void *to, const void *from, u32 size);
extern void av1_fn_00380d34(void *to, const void *from, u32 size);
extern void av1_fn_00380e38(void *to, s32 value, u32 size);

static __inline__ s32 rects_touch_20c2f8(const Rect_20c2f8 *a, const Rect_20c2f8 *b) {
    return a->maxX >= b->minX && a->minX <= b->maxX && a->minZ <= b->maxZ && a->maxZ >= b->minZ;
}

/* Puts an object into the list before entry `at`; does nothing when there is no memory for it. */
static __inline__ void list_insert_20c2f8(List_20c2f8 *list, s32 at, const Handle_20c2f8 *object) {
    Handle_20c2f8 *slot;
    s32 after;
    if (at == list->capacity) {
        s32 used = at * 4;
        s32 size = (at + list->step) * 4;
        s32 data = av1_fn_0021d208(size);
        if (data == 0) return;
        if (list->data != 0) {
            av1_fn_00380c84(PS2_PTR(data), PS2_PTR(list->data), used);
            if (list->data != 0) av1_fn_0021d2b8(PS2_PTR(list->data));
        }
        list->data = data;
        list->capacity += list->step;
        if (list->clear) av1_fn_00380e38(PS2_PTR(data + used), 0, size - used);
    }
    slot = (Handle_20c2f8 *)PS2_PTR(list->data) + at;
    after = list->count - at;
    if (after != 0) av1_fn_00380d34(slot + 1, slot, after * 4);
    *slot = *object;
    list->count++;
}

/* Adds every object on the squares that touch an area to a list. */
void func_0020C2F8(s32 handle, List_20c2f8 *found, const Rect_20c2f8 *area) {
    const Square_20c2f8 *square = (const Square_20c2f8 *)PS2_PTR(handle);
    s32 i;
    u8 touch = rects_touch_20c2f8(&square->area, area);
    if (touch) {
        for (i = square->entries; i != 0; i = ((const Entry_20c2f8 *)PS2_PTR(i))->next)
            list_insert_20c2f8(found, found->count, &((const Entry_20c2f8 *)PS2_PTR(i))->object);
        if (square->quarters[0] != 0) av1_fn_0020c2f8(square->quarters[0], found, area);
        if (square->quarters[1] != 0) av1_fn_0020c2f8(square->quarters[1], found, area);
        if (square->quarters[2] != 0) av1_fn_0020c2f8(square->quarters[2], found, area);
        if (square->quarters[3] != 0) av1_fn_0020c2f8(square->quarters[3], found, area);
    }
}
