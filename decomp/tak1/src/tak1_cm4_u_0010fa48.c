#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_fn_0010f648(void);
extern s32 av1_gp_0042a8fc;
extern s32 av1_gp_00421f38;

typedef struct { u8 v; } B1;
static __inline__ s32 eq(s32 a, s32 b) { return a == b; }
static __inline__ u8 chk(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0x1c) == 0) r.v = eq(*(u8 *)PS2_PTR(p + 0x1d), 1);
    return r.v;
}

s32 func_0010FA48(void) {
    if (av1_fn_0010f648()) {
        s32 o = av1_gp_0042a8fc;
        s32 vt = *(s32 *)PS2_PTR(o);
        s32 p = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28), 0);
        if (chk(p)) {
            s32 q = *(s32 *)PS2_PTR(av1_gp_00421f38 + 0x38d8) + 0x70000;
            if (*(u8 *)PS2_PTR(q + 0x7ade) == 0) return 1;
            *(u8 *)PS2_PTR(q + 0x7ade) = 0;
        }
    }
    return 0;
}
