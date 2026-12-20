#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cbc8(s32 a0);
extern s32 av1_fn_0010c350(s32 a0);
extern s32 av1_fn_0010c550(s32 a0);
extern s32 av1_fn_0010c618(s32 a0);
extern void av1_fn_0010c830(s32 a0, s32 a1);
extern void av1_fn_0010b388(s32 a0);
extern s32 av1_fn_0010b550(s32 a0);
extern void av1_fn_0010bbd0(s32 a0, f32 f12);
extern void av1_fn_0010bd88(s32 a0);

s32 func_0010B270(s32 a0, f32 t) {
    while (*(f32 *)PS2_PTR(a0 + 0xe0) <= t) {
        s32 r;
        if (av1_fn_0010cbc8(a0) == 0) {
            return 0;
        }
        switch (*(s32 *)PS2_PTR(a0 + 0x1c0)) {
        case 5:
            r = av1_fn_0010c350(a0);
            goto chk;
        case 6:
            r = av1_fn_0010c550(a0);
            goto chk;
        case 8:
            r = av1_fn_0010c618(a0);
        chk:
            if (r == 0) {
                return 0;
            }
            break;
        case 10:
            av1_fn_0010c830(a0, 0);
            break;
        case 11:
            av1_fn_0010c830(a0, 1);
            break;
        default:
            av1_fn_0010b388(a0);
            return 0;
        }
        if (av1_fn_0010b550(a0) == 0) {
            return 0;
        }
    }
    av1_fn_0010bbd0(a0, t);
    av1_fn_0010bd88(a0);
    return 1;
}
