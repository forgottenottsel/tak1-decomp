#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6370(void *a0, char *a1, s32 a2);
extern char *av1_fn_00381908(char *dst, const char *src, s32 len);

struct Obj2C6488 {
    s32 count;
    s32 vt; /* u8 * */
};

s32 func_002C6488(struct Obj2C6488 *a0, char *a1, s32 a2, s32 a3) {
    s32 ret;
    const char *s;
    ret = av1_fn_002c6370(a0, a1, a3 - 1);
    if (ret >= 0) {
        return ret;
    }
    if (a2 >= 0 && a2 < a0->count) {
        u8 *vt = (u8 *)PS2_PTR(a0->vt);
        const char *(*fn)(void *, s32) = *(const char *(**)(void *, s32))(vt + 0xC);
        s = fn((u8 *)a0 + *(s16 *)(vt + 8), a2);
        if (s == 0) {
            a2 = -1;
        }
    }
    if (a2 < 0 || a2 >= a0->count) {
        u8 *vt = (u8 *)PS2_PTR(a0->vt);
        const char *(*fn)(void *, s32) = *(const char *(**)(void *, s32))(vt + 0xC);
        a2 = 0;
        s = fn((u8 *)a0 + *(s16 *)(vt + 8), 0);
    }
    if (s == 0) {
        *a1 = 0;
    } else {
        av1_fn_00381908(a1, s, a3 - 1);
        a1[a3 - 1] = 0;
    }
    return a2;
}
