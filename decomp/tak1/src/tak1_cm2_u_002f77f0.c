#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_gp_0042ac68;
extern s32 av1_gp_0042ac64;

static __inline__ s32 has_2f77f0(s32 f, s32 m) { return (f & m) != 0; }

s64 func_002F77F0(s32 self, s32 idx) {
    s32 f = *(s32 *)PS2_PTR(idx * 0x90 + *(s32 *)PS2_PTR(self + 0x54) + 4);
    s64 r = 0;
    if (!has_2f77f0(f, av1_gp_0042ac68)) r = has_2f77f0(f, av1_gp_0042ac64);
    return r;
}
