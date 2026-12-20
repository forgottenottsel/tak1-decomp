#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern void av1_fn_0033f680(s32 self);
extern void av1_fn_0033f578(s32 self);
static __inline__ s32 nz(s32 v) { return v != 0; }

void func_0033F5A8(s32 a0, s32 a1) {
    s32 p;
    s32 h;
    if (a1 == 0) return;
    if (a1 == a0) return;
    av1_fn_0033f680(a1);
    if (*(u8 *)PS2_PTR(a0 + 0x19d) != 0) {
        B1 r;
        r.v = 0;
        if (*(u8 *)PS2_PTR(a1 + 0x19d) != 0) {
            s32 vt = *(s32 *)PS2_PTR(a1 + 0x1a0);
            r.v = nz(PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x31c))(a1 + *(s16 *)PS2_PTR(vt + 0x318)));
        }
        *(u8 *)PS2_PTR(a0 + 0x19d) = r.v;
        if (!r.v) av1_fn_0033f578(a0);
    }
    h = *(s32 *)PS2_PTR(a0 + 4);
    if (h == 0) {
        *(s32 *)PS2_PTR(a0 + 4) = a1;
    } else {
        p = h;
        while (*(s32 *)PS2_PTR(p + 8) != 0) p = *(s32 *)PS2_PTR(p + 8);
        *(s32 *)PS2_PTR(p + 8) = a1;
        *(s32 *)PS2_PTR(a1 + 0xc) = p;
    }
    *(s32 *)PS2_PTR(a1) = a0;
}
