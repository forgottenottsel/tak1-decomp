#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002dc8b8(s32 self, f32 dt);
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

void func_00301988(s32 a0, s32 a1) {
    f32 v = av1_fn_002be0f8(a0, a1);
    s32 p = av1_fn_002be098(a0, a1);
    if (p == 0) return;
    if (!dead(p)) {
        av1_fn_002dc8b8(p, v);
    } else if (v < *(f32 *)PS2_PTR(p + 0x168)) {
        *(f32 *)PS2_PTR(p + 0x168) = v;
    }
}
