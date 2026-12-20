#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
 extern s32 av1_gp_0042c670;
extern void av1_fn_002dc8b8(s32 self, f32 dt);
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

void func_0014B388(s32 a0) {
    s32 p, vt;
    if (*(u8 *)PS2_PTR(a0 + 0x564) != 0) return;
    *(u8 *)PS2_PTR(a0 + 0x564) = 1;
    vt = *(s32 *)PS2_PTR(a0 + 0x30);
    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x64))(a0 + *(s16 *)PS2_PTR(vt + 0x60), 1);
    av1_fn_002dc8b8(a0, 0.0f);
    p = *(s32 *)PS2_PTR(a0 + 0x4c0);
    if (p != 0) {
        if (!dead(p) && *(f32 *)PS2_PTR(p + 0x168) == 0.0f) av1_fn_002dc8b8(p, 0.0f);
        *(s32 *)PS2_PTR(a0 + 0x4c0) = 0;
    }
    *(s32 *)PS2_PTR(a0 + 0x14) = av1_gp_0042c670;
}
