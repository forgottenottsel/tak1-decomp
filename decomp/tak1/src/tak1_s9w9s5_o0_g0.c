#include "ps2_types.h"

extern s32 av1_s9w9s5_fn_0021aee0(void *);
extern s32 av1_s9w9s5_fn_0021b000(void *, s32, s32, s32);
extern s32 av1_s9w9s5_fn_0021b238(void *, s32);
extern s32 av1_s9w9s5_fn_0021ca78(s32, s32, s32);
extern void *av1_s9w9s5_fn_0021aa70(s32, s32, s32);
extern void av1_s9w9s5_fn_0021ca38(s32);

void *av1_s9w9s5_0021ab18(s32 a0, s32 *a1, s32 *a2) {
    void *res;

    res = av1_s9w9s5_fn_0021aa70(a0, 0, 2);
    if (res == NULL) {
        return NULL;
    }
    *a2 = av1_s9w9s5_fn_0021aee0(res);
    av1_s9w9s5_fn_0021ca38(1);
    *a1 = av1_s9w9s5_fn_0021ca78(*a2, 0x40, 0);
    av1_s9w9s5_fn_0021ca38(0);
    if (*a1 == 0) {
        av1_s9w9s5_fn_0021b238(res, 0);
        return NULL;
    }
    av1_s9w9s5_fn_0021b000(res, *a1, *a2, 0);
    return res;
}
s32 av1_s9w9s5_0021bd18(s32 a0, s32 a1) {
    s32 res;

    res = a1;
    switch (a0) {
    case 0:
    case 19:
        res = 0;
        break;
    case -1:
    case 1:
    case 50:
        break;
    case 49:
        res = 13;
        break;
    case 48:
    case 253:
        res = 3;
        break;
    case 20:
        res = 15;
        break;
    }
    return res;
}
