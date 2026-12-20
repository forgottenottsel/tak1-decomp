#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042ad84;

typedef struct { u8 v; } B1;

static inline u8 dead(s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(o + 0xad)) r.v = *(s32 *)PS2_PTR(o + 0xb0) < 1;
    return r.v;
}

s32 func_0014A190(s32 a0) {
    s32 n;
    s32 o;
    if (*(s32 *)PS2_PTR(a0 + 0x4e8) == 0) return 0;
    n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 0x2c);
    for (; n != 0;) {
        s32 g = av1_gp_0042ad84;
        o = *(s32 *)PS2_PTR(n);
        if (o == *(s32 *)PS2_PTR(a0 + 0x4e8) && !dead(o)) return 1;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x2c);
    }
    return 0;
}
