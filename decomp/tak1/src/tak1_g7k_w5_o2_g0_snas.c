#include "ps2_types.h"

extern s32 av1_fn_0036e210(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0036e400(s32 arg0, s32 *arg1, s32 *arg2);
extern s32 av1_fn_0036e968(s32 a0);

s32 func_002D9DC8(u8 *arr, s32 idx, s32 a2, s32 a3, s32 a4) {
    s32 buf;
    s32 res;

    res = av1_fn_0036e210(a2, a3, a4);
    if (res != 0) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 11;
        return 11;
    }
    while (av1_fn_0036e400(1, &buf, &res) == 0) {
    }
    if (res < -9) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 1;
        return 1;
    }
    if (res < -3) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 11;
        return 11;
    }
    if (res < -2) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 4;
        return 4;
    }
    if (res == -2) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 3;
        return 3;
    }
    if (res != a4) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 7;
        return 7;
    }

    res = av1_fn_0036e968(a2);
    if (res != 0) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 11;
        return 11;
    }
    while (av1_fn_0036e400(1, &buf, &res) == 0) {
    }
    if (res < -9) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 1;
        return 1;
    }
    if (res == -4) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 11;
        return 11;
    }
    if (res == -2) {
        *(s32 *)((size_t)arr + (idx << 2) + 0x1c) = 3;
        return 3;
    }
    return 0;
}
