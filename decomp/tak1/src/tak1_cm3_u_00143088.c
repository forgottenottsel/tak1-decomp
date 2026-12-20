#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00141ec8(s32 a0, s32 a1);
extern s32 av1_g_0042c980[];
extern s32 av1_g_0042c984[];
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

s32 func_00143088(s32 a0, s32 a1) {
    if ((*(s32 *)PS2_PTR(a1) & av1_g_0042c984[0]) == av1_g_0042c980[0]) {
        if (dead(a1)) return 0;
        if (av1_fn_00141ec8(a0, a1)) return 1;
    }
    return 0;
}
