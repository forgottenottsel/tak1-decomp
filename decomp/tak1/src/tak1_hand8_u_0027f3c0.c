#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern void *av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *p);
extern void av1_fn_002812d0(s32 obj, s32 flags);
extern void av1_fn_00281a08(s32 obj, s32 owner);
extern void av1_fn_00380c84(void *dst, void *src, s32 len);
extern void av1_fn_00380d34(void *dst, void *src, s32 len);
extern void av1_fn_00380e38(void *dst, s32 val, s32 len);

typedef struct { s32 v; } __attribute__((packed)) Item;

typedef struct {
    s32 data;
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_fill;
} Vec;

typedef struct {
    s32 vec;
    s32 owns_items;
} List;

typedef struct {
    u8 pad00[16];
    List list; /* 0x10 */
} Owner;

enum { MAX_ITEMS = 10 };

#define VEC(p) ((Vec *)PS2_PTR(p))
#define PRIORITY(obj) (*(f32 *)PS2_PTR((obj) + 0x48))

/* Item at idx (negative means the last one), or null when out of range. */
static __inline__ s32 *vec_at(Vec *v, s32 idx) {
    if (idx >= 0) {
        if (idx >= v->count) return 0;
    } else {
        idx = v->count - 1;
    }
    return (s32 *)PS2_PTR(v->data + idx * 4);
}

/* Removes the item at idx (negative means the last one) and closes the gap. */
static __inline__ void vec_remove(Vec *v, s32 idx) {
    s32 slot;
    s32 next;
    s32 rest;
    if (idx >= 0) {
        if (idx < v->count) goto found;
        return;
    }
    idx = v->count - 1;
found:
    slot = v->data + idx * 4;
    next = idx + 1;
    rest = v->count - next;
    if (rest > 0) av1_fn_00380d34(PS2_PTR(slot), PS2_PTR(slot + 4), rest * 4);
    v->count--;
    if (v->zero_fill) av1_fn_00380e38(PS2_PTR(v->data + v->count * 4), 0, 4);
}

/* Inserts an item at idx, growing the array when it is full. */
static __inline__ s32 vec_insert(Vec *v, s32 idx, const Item *item) {
    s32 slot;
    s32 rest;
    if (idx == v->cap) {
        s32 old_size = idx * 4;
        s32 new_size = (idx + v->grow) * 4;
        s32 data = PS2_ADDR(av1_fn_0021d208(new_size));
        if (data == 0) return 0;
        if (v->data != 0) {
            av1_fn_00380c84(PS2_PTR(data), PS2_PTR(v->data), old_size);
            if (v->data != 0) av1_fn_0021d2b8(PS2_PTR(v->data));
        }
        v->data = data;
        v->cap += v->grow;
        if (v->zero_fill) av1_fn_00380e38(PS2_PTR(data + old_size), 0, new_size - old_size);
    }
    slot = v->data + idx * 4;
    rest = v->count - idx;
    if (rest != 0) av1_fn_00380d34(PS2_PTR(slot + 4), PS2_PTR(slot), rest * 4);
    *(Item *)PS2_PTR(slot) = *item;
    v->count++;
    return 1;
}

static __inline__ s32 list_push(List *list, s32 value) {
    return vec_insert(VEC(list->vec), VEC(list->vec)->count, (const Item *)&value);
}

/* Deletes the item if the list owns it, then drops it from the array. */
static __inline__ void list_remove(List *list, s32 idx) {
    if (list->owns_items) {
        s32 *item = vec_at(VEC(list->vec), idx);
        if (item != 0 && *item != 0) av1_fn_002812d0(*item, 3);
    }
    vec_remove(VEC(list->vec), idx);
}

/* Adds an object to the list; when it is full, the one with the lowest priority is deleted first. */
void func_0027F3C0(Owner *self, s32 obj) {
    s32 count = VEC(self->list.vec)->count;

    if (count == MAX_ITEMS) {
        f32 lowest = PRIORITY(obj);
        s32 victim = obj;
        s32 victim_idx;
        s32 i;
#if !defined(__mips__)
        /* Retail leaves this unset; it is only used once a victim has been found. */
        victim_idx = 0;
#endif
        for (i = 0; i < count; i++) {
            s32 other = *vec_at(VEC(self->list.vec), i);
            if (PRIORITY(other) < lowest) {
                lowest = PRIORITY(other);
                victim = other;
                victim_idx = i;
            }
        }
        if (victim != obj) {
            list_remove(&self->list, victim_idx);
        } else {
            if (obj != 0) av1_fn_002812d0(obj, 3);
            return;
        }
    }
    list_push(&self->list, obj);
    av1_fn_00281a08(obj, PS2_ADDR(self));
}
