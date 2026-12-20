#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001b9458(s32 p, s32 v);
extern s32 av1_fn_001b9470(s32 self, s32 a1);
extern s32 av1_fn_001c19a0(s32 self, s32 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern void av1_fn_001f4060(s32 self, s32 a1);
extern void av1_fn_001f40b0(s32 self, s32 a1);
extern s32 av1_gp_0042c8d0;

void func_002068D0(s32 a0) {
    s32 p;
    av1_fn_001b9458(*(s32 *)PS2_PTR(a0), a0 + 8);
    if (av1_fn_001b9470(*(s32 *)PS2_PTR(a0), 2) != 0) *(s32 *)PS2_PTR(a0 + 0xdc) |= 1;
    else *(s32 *)PS2_PTR(a0 + 0xdc) &= ~1;
    av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 0x100, 1, 1, 0, 1);
    av1_fn_001f4060(*(s32 *)PS2_PTR(a0 + 0x9c) + 0xe8, *(s32 *)PS2_PTR(a0 + 0x9c) + 0xf0);
    av1_fn_001f40b0(*(s32 *)PS2_PTR(a0 + 0x9c) + 0xe8, *(s32 *)PS2_PTR(a0 + 0x9c) + 0x2a0);
    p = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x9c) + 0xff0);
    if (p != 0) {
        s32 val = av1_gp_0042c8d0;
        if ((*(s32 *)PS2_PTR(p) & *(s32 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c8d0) + 4)) == val) {
            *(s32 *)PS2_PTR(a0 + 0xd8) = p;
            return;
        }
    }
    *(s32 *)PS2_PTR(a0 + 0xd8) = 0;
}
