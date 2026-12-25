#include "ps2_types.h"

extern s32 av1_fn_0036de30(s32 arg0, s32 arg1, const char *arg2, s32 arg3);
extern s32 av1_fn_0036e400(s32 arg0, s32 *arg1, s32 *arg2);

typedef struct Pad_002D9CC8 {
    u8 pad[0x1c];
    s32 state[8];
} Pad_002D9CC8;

s32 func_002D9CC8(void *a0, s32 a1, const char *a2, s32 *a3) {
    Pad_002D9CC8 *p = (Pad_002D9CC8 *)a0;
    s32 dummy;
    s32 res;

    res = av1_fn_0036de30(a1, 0, a2, 0x203);
    if (res != 0) {
        p->state[a1] = 11;
        return 11;
    }
    *a3 = 0;
    while (av1_fn_0036e400(1, &dummy, &res) == 0) {
    }
    if (res < -9) {
        p->state[a1] = 1;
        return 1;
    }
    if (res < -3) {
        p->state[a1] = 11;
        return 11;
    }
    if (res == -2) {
        p->state[a1] = 3;
        return 3;
    }
    if (res == -3) {
        p->state[a1] = 4;
        return 4;
    }
    return 0;
}
