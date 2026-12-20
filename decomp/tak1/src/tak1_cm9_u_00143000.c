#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84[];
extern s32 av1_gp_0042ad84;

typedef struct { u8 v; } B1;

static inline u8 dead(s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(o + 0xad)) r.v = *(s32 *)PS2_PTR(o + 0xb0) < 1;
    return r.v;
}

s32 func_00143000(s32 a0, s32 a1) {
    s32 n;
    s32 o;
    s32 g = av1_g_0042ad84[0];
    *(s32 *)PS2_PTR(a0 + 0x38) = 0;
    n = *(s32 *)PS2_PTR(g + 0x14);
    while (n != 0) {
        o = *(s32 *)PS2_PTR(n);
        *(s32 *)PS2_PTR(a0 + 0x38) = o;
        if (o != 0 && *(s32 *)PS2_PTR(o + 0x160) == a1 && !dead(o)) return 1;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 0x14);
    }
    return 0;
}
