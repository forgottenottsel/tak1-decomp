#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_fn_0010f648(void);
extern s32 av1_gp_0042a8fc;

typedef struct { u8 v; } B1;
static __inline__ s32 eq(s32 a, s32 b) { return a == b; }
static __inline__ u8 chk(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 12) == 0) r.v = eq(*(u8 *)PS2_PTR(p + 13), 1);
    return r.v;
}
static __inline__ s32 get(void) {
    s32 o = av1_gp_0042a8fc;
    s32 vt = *(s32 *)PS2_PTR(o);
    return PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28), 0);
}

s32 func_0010F810(void) {
    if (av1_fn_0010f648()) {
        if (chk(get())) goto yes;
    }
    return 0;
yes:
    return 1;
}
