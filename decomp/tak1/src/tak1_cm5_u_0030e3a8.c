#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
 extern void av1_fn_0032b900(s32 a0);
extern void av1_fn_0032ee80(s32 a0);
typedef struct { u8 v; } B1;
static __inline__ s32 z(u32 v) { return v == 0; }
static __inline__ u8 idle(s32 a0) {
    B1 r;
    s32 vt = *(s32 *)PS2_PTR(a0 + 0x30);
    r.v = 0;
    if (PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x1b4))(a0 + *(s16 *)PS2_PTR(vt + 0x1b0)) == 0) r.v = z(*(u32 *)PS2_PTR(a0 + 0x444));
    return r.v;
}

void func_0030E3A8(s32 a0) {
    if (*(u8 *)PS2_PTR(a0 + 0x568) == 0 && idle(a0) && *(f32 *)PS2_PTR(a0 + 0x588) < 0.0f) {
        if (*(u8 *)PS2_PTR(a0 + 0x285) == 0) {
            *(u8 *)PS2_PTR(a0 + 0x286) = 1;
            av1_fn_0032ee80(a0);
        }
        return;
    }
    av1_fn_0032b900(a0);
}
