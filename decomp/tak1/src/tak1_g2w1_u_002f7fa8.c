#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { s32 vtbl; s32 def; s32 f08; s32 cur; s32 hi; s32 lo; u8 flag; s32 arr[64]; } S;
s32 func_002F7FA8(S *a0, s32 a1, s32 a2, s32 a3) {
    (void)a1; (void)a2;
    if (a3 < 0) {
        a3 = a0->cur;
        if (a3 < 0) return a0->def;
    }
    if ((a0->flag && (a3 < a0->lo || a3 > a0->hi)) || (!a0->flag && (a3 < a0->lo && a3 > a0->hi))) {
        return a0->def;
    }
    return a0->arr[a3 & 0x3f];
}
