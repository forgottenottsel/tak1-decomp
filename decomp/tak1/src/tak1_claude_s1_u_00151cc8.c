#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Elem_151cc8 {
    u32 key;
};

struct Arr_151cc8 {
    s32 data; /* struct Elem_151cc8 ** */
    s32 count;
};

struct Holder_151cc8 {
    s32 arr; /* struct Arr_151cc8 * */
};

static inline struct Elem_151cc8 **at_151cc8(struct Arr_151cc8 *a, s32 i) {
    s32 j = i;
    if (i < 0) {
        j = a->count - 1;
    } else if (i >= a->count) {
        return 0;
    }
    return &((struct Elem_151cc8 **)PS2_PTR(a->data))[j];
}

struct Elem_151cc8 *func_00151CC8(struct Holder_151cc8 *h, u32 key) {
    s32 lo = 0;
    s32 hi = ((struct Arr_151cc8 *)PS2_PTR(h->arr))->count - 1;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        struct Elem_151cc8 *e = *at_151cc8((struct Arr_151cc8 *)PS2_PTR(h->arr), mid);
        if (key < e->key) {
            hi = mid - 1;
        } else if (key > e->key) {
            lo = mid + 1;
        } else {
            return e;
        }
    }
    return 0;
}
