#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
static __inline__ s32 is1(u8 v) { return v == 1; }
static __inline__ u8 chk(s32 p, s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + o) == 0) r.v = is1(*(u8 *)PS2_PTR(p + o + 1));
    return r.v;
}

s32 func_002D6618(s32 a0) {
    s32 r = 0;
    if (chk(a0, 0xc) ||
        chk(a0, 0xa) ||
        chk(a0, 0xc) ||
        chk(a0, 0xe) ||
        chk(a0, 0x10) ||
        chk(a0, 0x1a) ||
        chk(a0, 0x1c) ||
        chk(a0, 0x14) ||
        chk(a0, 0x18) ||
        chk(a0, 0x12) ||
        chk(a0, 0x16) ||
        chk(a0, 0x2) ||
        chk(a0, 0x4) ||
        chk(a0, 0x6) ||
        chk(a0, 0x8) ||
        chk(a0, 0x1e) ||
        chk(a0, 0x20)) {
        r = 1;
    }
    return r;
}
