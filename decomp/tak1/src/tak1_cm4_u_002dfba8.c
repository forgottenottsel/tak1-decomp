#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_002dfc00(s32 a0);
extern void av1_fn_002dffe0(s32 a0);
typedef struct { u8 v; } B1;

static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 on(s32 a0) {
    s32 p = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xc));
    B1 r;
    r.v = 0;
    if (p != 0) r.v = nz(*(u8 *)PS2_PTR(p + 0xdc));
    return r.v;
}

void func_002DFBA8(s32 a0) {
    if (on(a0)) {
        av1_fn_002dfc00(a0);
        av1_fn_002dffe0(a0);
    }
}
