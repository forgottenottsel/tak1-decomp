#include "ps2_types.h"

extern s32 av1_fn_0036e400(s32 arg0, s32 *arg1, s32 *arg2);
extern s32 av1_fn_0036e538(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, s32 *arg4);

s32 func_002D8DC8(u8 *p, s32 idx) {
    s32 x;
    s32 y;
    s32 buf;
    s32 status;
    s32 r;

    if (*p == 0) {
        return 0xc;
    }
    status = av1_fn_0036e538(idx, 0, &x, 0, &y);
    if (status != 0) {
        *(s32 *)(p + (idx << 2) + 0x1c) = 0xb;
        return 0xb;
    }
    do {
        r = av1_fn_0036e400(1, &buf, &status);
    } while (r == 0);
    {
        s32 *q = (s32 *)(p + 0x1c);
        if (status < -9) {
            *(s32 *)((u8 *)q + (idx << 2)) = 1;
            return 1;
        }
        if (status == -5 || x != 2) {
            *(s32 *)((u8 *)q + (idx << 2)) = 8;
            return 8;
        }
        if (status == -2 || y == 0) {
            *(s32 *)((u8 *)q + (idx << 2)) = 3;
            return 3;
        }
        *(s32 *)((u8 *)q + (idx << 2)) = 0;
        return 0;
    }
}
