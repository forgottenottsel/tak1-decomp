#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 a0);
extern s32 av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002b2da0(s32 a0);
extern void av1_fn_0021d348(s32 a0);
extern void av1_fn_0033f578(s32 self);

#define ARR_345238 (*(s32 *)PS2_PTR(a0 + 0x1e8))
#define CNT_345238 (*(s32 *)PS2_PTR(a0 + 0x1ec))

void av1_th1_00345238(s32 a0, s32 n) {
    s32 buf;
    s32 i;
    if (n == 0) return;
    if (ARR_345238 != 0 && CNT_345238 >= n && CNT_345238 < n + 8) return;
    buf = av1_fn_0021d208(n * 0x9c);
    if (buf == 0) return;
    if (n >= CNT_345238) {
        s32 j;
        if (ARR_345238 != 0) av1_fn_00380c84(buf, ARR_345238, CNT_345238 * 0x9c);
        for (j = CNT_345238; j < n; j++) {
            *(s32 *)PS2_PTR(buf + j * 0x9c) = 0;
        }
    } else {
        av1_fn_00380c84(buf, ARR_345238, n * 0x9c);
        for (i = n; i < CNT_345238; i++) {
            s32 e = *(s32 *)PS2_PTR(ARR_345238 + i * 0x9c);
            if (e != 0) av1_fn_002b2da0(e);
        }
    }
    if (ARR_345238 != 0) av1_fn_0021d348(ARR_345238);
    ARR_345238 = buf;
    CNT_345238 = n;
    av1_fn_0033f578(a0);
}
