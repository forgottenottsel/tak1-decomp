#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 a0);
extern s32 av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002b2da0(s32 a0);
extern void av1_fn_0021d348(s32 a0);
extern void av1_fn_0033f578(s32 self);

#define ARR_345448 (*(s32 *)PS2_PTR(a0 + 0x1f0))
#define CNT_345448 (*(s32 *)PS2_PTR(a0 + 0x1f4))

void func_00345448(s32 a0, s32 n) {
    s32 buf;
    s32 i;
    if (n == 0) return;
    if (CNT_345448 == n && ARR_345448 != 0) return;
    buf = av1_fn_0021d208(n * 4);
    if (buf == 0) return;
    if (n >= CNT_345448) {
        s32 j;
        if (ARR_345448 != 0) av1_fn_00380c84(buf, ARR_345448, CNT_345448 * 4);
        for (j = CNT_345448; j < n; j++) {
            *(s32 *)PS2_PTR(buf + j * 4) = 0;
        }
    } else {
        av1_fn_00380c84(buf, ARR_345448, n * 4);
        for (i = n; i < CNT_345448; i++) {
            s32 e = *(s32 *)PS2_PTR(ARR_345448 + i * 4);
            if (e != 0) av1_fn_002b2da0(e);
        }
    }
    if (ARR_345448 != 0) av1_fn_0021d348(ARR_345448);
    ARR_345448 = buf;
    CNT_345448 = n;
    av1_fn_0033f578(a0);
}
