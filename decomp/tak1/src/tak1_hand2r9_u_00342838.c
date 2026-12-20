#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 a0);
extern s32 av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002b2da0(s32 a0);
extern void av1_fn_0021d348(s32 a0);
extern void av1_fn_0033f578(s32 self);

#define ARR_342838 (*(s32 *)PS2_PTR(a0 + 0x174))
#define CNT_342838 (*(s32 *)PS2_PTR(a0 + 0x178))

s32 func_00342838(s32 a0, s32 n) {
    s32 buf;
    s32 i;
    if (CNT_342838 == n) return 1;
    buf = av1_fn_0021d208(n * 4);
    if (buf == 0) return 0;
    if (CNT_342838 < n) {
        s32 j;
        if (ARR_342838 != 0) av1_fn_00380c84(buf, ARR_342838, CNT_342838 * 4);
        for (j = CNT_342838; j < n; j++) {
            *(s32 *)PS2_PTR(buf + j * 4) = 0;
        }
    } else {
        if (ARR_342838 != 0) av1_fn_00380c84(buf, ARR_342838, n * 4);
        for (i = n; i < CNT_342838; i++) {
            s32 e = *(s32 *)PS2_PTR(ARR_342838 + i * 4);
            if (e != 0) av1_fn_002b2da0(e);
        }
    }
    if (ARR_342838 != 0) av1_fn_0021d348(ARR_342838);
    ARR_342838 = buf;
    CNT_342838 = n;
    av1_fn_0033f578(a0);
    return 1;
}
