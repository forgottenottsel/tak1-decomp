#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 data;
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_fill;
} Vec_27ec38;

typedef struct {
    s32 vec;
    s32 owns_items;
} List_27ec38;

typedef struct {
    u8 pad00[0x10];
    List_27ec38 list; /* 0x10 */
} Owner_27ec38;

extern void av1_fn_002812d0(s32 obj, s32 flags);
extern void av1_fn_00281a78(s32 obj, f32 seconds);
extern void av1_fn_00380d34(void *dst, void *src, s32 len);
extern void av1_fn_00380e38(void *dst, s32 val, s32 len);

#define VEC_27ec38(p) ((Vec_27ec38 *)PS2_PTR(p))
#define TIME_LEFT_27ec38(obj) (*(f32 *)PS2_PTR((obj) + 0x48))

/* Item at idx (negative means the last one), or null when out of range. */
static __inline__ s32 *vec_at_27ec38(Vec_27ec38 *v, s32 idx) {
    if (idx >= 0) {
        if (idx >= v->count) return 0;
    } else {
        idx = v->count - 1;
    }
    return (s32 *)PS2_PTR(v->data + idx * 4);
}

static __inline__ s32 vec_remove_27ec38(Vec_27ec38 *v, s32 idx) {
    s32 slot;
    s32 next;
    s32 rest;
    if (idx >= 0) {
        if (idx >= v->count) return 0;
    } else {
        idx = v->count - 1;
    }
    slot = v->data + idx * 4;
    next = idx + 1;
    rest = v->count - next;
    if (rest > 0) av1_fn_00380d34(PS2_PTR(slot), PS2_PTR(slot + 4), rest * 4);
    v->count--;
    if (v->zero_fill) av1_fn_00380e38(PS2_PTR(v->data + v->count * 4), 0, 4);
    return 1;
}

/* Deletes the item if the list owns it, then drops it from the array; returns 0 when out of range. */
static __inline__ s32 list_remove_27ec38(List_27ec38 *list, s32 idx) {
    if (list->owns_items) {
        s32 *item = vec_at_27ec38(VEC_27ec38(list->vec), idx);
        if (item != 0 && *item != 0) av1_fn_002812d0(*item, 3);
    }
    return vec_remove_27ec38(VEC_27ec38(list->vec), idx);
}

/* Updates every object of the list, newest first, and removes the ones whose time runs out. */
void func_0027EC38(Owner_27ec38 *self, f32 seconds) {
    s32 i;
    for (i = VEC_27ec38(self->list.vec)->count - 1; i >= 0; i--) {
        s32 obj = *vec_at_27ec38(VEC_27ec38(self->list.vec), i);
        av1_fn_00281a78(obj, seconds);
        if (TIME_LEFT_27ec38(obj) > 0.0f) {
            TIME_LEFT_27ec38(obj) -= seconds;
            if (TIME_LEFT_27ec38(obj) <= 0.0f) list_remove_27ec38(&self->list, i);
        }
    }
}
