#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
 extern s32 av1_fn_001ded70(s32 a0);
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

s32 func_001DDBD0(s32 a0) {
    s32 p = *(s32 *)PS2_PTR(a0);
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(p + 0x3e48) + 0x320) != 0) return 0;
    if (*(f32 *)PS2_PTR(p + 0x168) != 0.0f) return 0;
    if (dead(p)) return 0;
    switch (*(s16 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(p + 0xa4) + 0xf0) + 0xa)) {
    case 0x901:
        av1_fn_001ded70(a0 + 0x10);
        return 1;
    case 0xa01:
        return 1;
    case 0xb01:
        return 1;
    default:
        return av1_fn_001ded70(a0 + 0x10);
    }
}
