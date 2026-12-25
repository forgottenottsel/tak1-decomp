#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const s8 *s1, const s8 *s2);

typedef struct {
    s32 data; /* const s8 ** */
    s32 count;
} StrArr;

typedef struct {
    u8 pad[8];
    s32 arr; /* StrArr * */
} Obj;

static inline const s8 **arr_at(StrArr *arr, s32 idx) {
    if (idx < 0) {
        idx = arr->count - 1;
    } else if (idx >= arr->count) {
        return 0;
    }
    return &((const s8 **)PS2_PTR(arr->data))[idx];
}

s32 func_0022C040(Obj *self, const s8 *name) {
    s32 i = 0;
    if (((StrArr *)PS2_PTR(self->arr))->count > 0) {
        do {
            const s8 **p = arr_at((StrArr *)PS2_PTR(self->arr), i);
            if (av1_fn_00385298(name, *p) == 0) {
                return i;
            }
            i++;
        } while (i < ((StrArr *)PS2_PTR(self->arr))->count);
    }
    return -1;
}
