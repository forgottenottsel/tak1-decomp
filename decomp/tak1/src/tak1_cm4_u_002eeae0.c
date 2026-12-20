#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;

static __inline__ s32 z(s32 v) { return v == 0; }
static __inline__ u8 idle(s32 q) {
    B1 r;
    r.v = 0;
    if (*(s32 *)PS2_PTR(q + 0x1c) == 0) r.v = z(*(s32 *)PS2_PTR(q + 0x28));
    return r.v;
}

s64 func_002EEAE0(s32 a0) {
    s32 q = *(s32 *)PS2_PTR(a0 + 0x1dc);
    s64 res = 0;
    if (q == 0 || idle(q)) res = 1;
    return res;
}
