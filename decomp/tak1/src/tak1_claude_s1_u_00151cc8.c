#include "ps2_types.h"

struct Elem_151cc8 {
    u32 key;
};

struct Arr_151cc8 {
    struct Elem_151cc8 **data;
    s32 count;
};

struct Holder_151cc8 {
    struct Arr_151cc8 *arr;
};

static inline struct Elem_151cc8 **at_151cc8(struct Arr_151cc8 *a, s32 i) {
    s32 j = i;
    if (i < 0) {
        j = a->count - 1;
    } else if (i >= a->count) {
        return 0;
    }
    return &a->data[j];
}

struct Elem_151cc8 *func_00151CC8(struct Holder_151cc8 *h, u32 key) {
    s32 lo = 0;
    s32 hi = h->arr->count - 1;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        struct Elem_151cc8 *e = *at_151cc8(h->arr, mid);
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
