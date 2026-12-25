#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32);
extern void av1_fn_0021d348(s32);
extern s32 av1_fn_00380e38(s32, s32, s32);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { s32 items; u32 count; s32 capacity; s32 pad; u8 clear; } Array;
typedef struct { s32 array; s32 owned; } List;
typedef struct { u8 pad00[0x20]; List list; u8 pad28[8]; s32 names; s32 pairs; s32 extra; } Pool;
#define ARRAY(l) ((Array *)PS2_PTR((l)->array))

static __inline__ s32 *array_at(Array *a, s32 i) {
    s32 j = i;
    if (i >= 0) {
        if (i < (s32)a->count) goto found;
        return 0;
    }
    j = a->count - 1;
found:
    return (s32 *)PS2_PTR(a->items) + j;
}

static __inline__ void array_clear(Array *a) {
    if (a->clear && a->items != 0) av1_fn_00380e38(a->items, 0, a->capacity * 4);
    a->count = 0;
}

static __inline__ void array_delete(Array *a) {
    if (a != 0) {
        if (a->items != 0) av1_fn_0021d2b8(a->items);
        av1_fn_0021d2b8(PS2_ADDR(a));
    }
}

static __inline__ void object_delete(s32 obj) {
    if (obj != 0) {
        s32 vt = S32_AT(obj, 4);
        PS2_CALLFN(void, (s32, s32), S32_AT(vt, 0xc))(obj + *(s16 *)PS2_PTR(vt + 8), 3);
    }
}

static __inline__ void list_destroy(List *list) {
    if (list->owned) {
        u32 n = ARRAY(list)->count;
        u32 i;
        for (i = 0; i < n; i++) object_delete(*array_at(ARRAY(list), i));
    }
    array_clear(ARRAY(list));
    array_delete(ARRAY(list));
}

/* Destructor: frees the pool's buffers, deletes the owned objects and their list, and itself if asked. */
void func_003653E0(Pool *self, s32 flags) {
    if (self->extra != 0) av1_fn_0021d348(self->extra);
    if (self->names != 0) av1_fn_0021d348(self->names);
    if (self->pairs != 0) {
        s32 end = self->pairs + S32_AT(self->pairs, -0x10) * 8;
        while (self->pairs != end) end -= 8;
        av1_fn_0021d348(self->pairs - 0x10);
    }
    list_destroy(&self->list);
    if (flags & 1) av1_fn_0021d2b8(PS2_ADDR(self));
}
