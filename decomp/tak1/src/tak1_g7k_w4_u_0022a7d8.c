#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u8 av1_g_004283b0[];
extern void *av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(void *a0);
extern s32 av1_fn_0022aa80(void *a0, const char *s);
extern void av1_fn_0022c0f0(void *a0);
extern void av1_fn_00380c84(void *dst, void *src, s32 len);
extern void av1_fn_00380d34(void *dst, void *src, s32 len);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

struct Wrap4 {
    u8 b[4];
};

struct DynArr {
    s32 data; /* struct Wrap4 * */
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_init;
    u8 pad[3];
};

static __inline__ u8 insert_at(struct DynArr *arr, s32 idx, const struct Wrap4 *src) {
    struct Wrap4 *slot;
    if (idx == arr->cap) {
        s32 old_bytes = idx * 4;
        s32 new_bytes = (idx + arr->grow) * 4;
        struct Wrap4 *nd = (struct Wrap4 *)av1_fn_0021d208(new_bytes);
        if (nd == 0) {
            return 0;
        }
        if (arr->data != 0) {
            av1_fn_00380c84(nd, (struct Wrap4 *)PS2_PTR(arr->data), old_bytes);
            if (arr->data != 0) {
                av1_fn_0021d2b8((struct Wrap4 *)PS2_PTR(arr->data));
            }
        }
        arr->data = PS2_ADDR(nd);
        arr->cap += arr->grow;
        if (arr->zero_init != 0) {
            av1_fn_00380e38((u8 *)nd + old_bytes, 0, (u32)(new_bytes - old_bytes));
        }
    }
    slot = &((struct Wrap4 *)PS2_PTR(arr->data))[idx];
    {
        s32 shift = arr->count - idx;
        if (shift != 0) {
            av1_fn_00380d34(slot + 1, slot, shift * 4);
        }
    }
    *slot = *src;
    arr->count += 1;
    return 1;
}

s32 func_0022A7D8(u8 *a0, const char *str) {
    struct DynArr *arr;
    const char *copy;
    u8 res;

    if (av1_fn_0022aa80(a0, str) != 0) {
        return 1;
    }
    if ((*((struct DynArr **)(a0 + 8)))->count > 0 &&
        av1_fn_00385298(str, (const char *)av1_g_004283b0) == 0) {
        return 0;
    }
    arr = *((struct DynArr **)(a0 + 8));
    copy = str;
    res = insert_at(arr, arr->count, (const struct Wrap4 *)&copy);
    av1_fn_0022c0f0(a0);
    return res;
}
