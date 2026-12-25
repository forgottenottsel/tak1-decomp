#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define U32AT(p, o) (*(u32 *)PS2_PTR((p) + (o)))

/* A growing array of pointers. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the room freed by a removal */
    u8 flag11;      /* 0x11 */
} PtrList;

/* Address of an entry; a negative index means the last one. 0 when out of range. */
static __inline__ s32 list_at(const PtrList *list, s32 index) {
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    return list->items + index * 4;
}

#define VTBL(o) S32AT(o, 0x28)
#define VFN(ret, args, o, n) PS2_CALLFN(ret, args, S32AT(VTBL(o), (n) + 4))
#define VTHIS(o, n) ((o) + *(s16 *)PS2_PTR(VTBL(o) + (n)))

static __inline__ u8 list_remove(PtrList *list, s32 index) {
    s32 slot;
    s32 next;
    s32 after;
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    slot = list->items + index * 4;
    next = index + 1;
    after = list->count - next;
    if (after > 0) av1_fn_00380d34(slot, slot + 4, after * 4);
    list->count--;
    if (list->clear) av1_fn_00380e38(PS2_PTR(list->items + list->count * 4), 0, 4);
    return 1;
}

/* A list that may own the objects in it. */
typedef struct {
    s32 list; /* 0x00: PtrList * */
    s32 owns; /* 0x04 */
} ObjectList;

#define LIST(p) ((PtrList *)PS2_PTR(p))

/* Takes an object out of the list, deleting it when the list owns it. */
static __inline__ u8 objects_remove(ObjectList *objects, s32 index) {
    const PtrList *list = LIST(objects->list);
    if (objects->owns) {
        s32 slot = list_at(list, index);
        if (slot != 0) {
            s32 object = S32AT(slot, 0);
            if (object != 0) VFN(void, (s32, s32), object, 8)(VTHIS(object, 8), 3);
        }
    }
    return list_remove(LIST(objects->list), index);
}

/* Updates every object of the list, last one first, and removes those that have finished. */
void func_0027EA70(s32 self, f32 seconds) {
    f32 a = F32AT(self, 0xe8) * seconds;
    f32 b = F32AT(self, 0xec) * seconds;
    s32 i;
    for (i = LIST(S32AT(self, 0xe0))->count - 1; i >= 0; i--) {
        s32 object = S32AT(list_at(LIST(S32AT(self, 0xe0)), i), 0);
        if (VFN(s32, (s32, f32, f32, f32), object, 0x10)(VTHIS(object, 0x10), seconds, a, b)) {
            objects_remove((ObjectList *)PS2_PTR(self + 0xe0), i);
        }
    }
}
