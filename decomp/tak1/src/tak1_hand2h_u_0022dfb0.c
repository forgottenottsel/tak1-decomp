#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u8 av1_g_00428580[];
extern u8 av1_g_0041e8a9[];

static __inline__ s32 lower_22dfb0(s32 c) { return (av1_g_0041e8a9[c] & 1) ? c + 0x20 : c; }

s32 func_0022DFB0(s32 a0, const char *s) {
    if (*(s32 *)PS2_PTR(a0) & 1) return 0;
    if (s == 0 || *s == 0) {
        u8 *q = (u8 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x40));
        *q ^= 1;
    } else {
        s8 c;
        u8 *p;
        u8 r;
        c = (s8)lower_22dfb0(*s);
        p = (u8 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x40));
        r = 0;
        if (c == 't' || c == 'y' || c == '1' || av1_fn_00385298(s, (const char *)av1_g_00428580) == 0) r = 1;
        *p = r;
    }
    return 1;
}
