#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0032BA48(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    if (a1 != 0) *(s32 *)PS2_PTR(a1) = *(s32 *)PS2_PTR(a0 + 0);
    if (a2 != 0) *(s32 *)PS2_PTR(a2) = *(s32 *)PS2_PTR(a0 + 4);
    if (a3 != 0) *(s32 *)PS2_PTR(a3) = *(s32 *)PS2_PTR(a0 + 8);
    if (t3 != 0) *(s32 *)PS2_PTR(t3) = *(s32 *)PS2_PTR(a0 + 20);
    if (t0 != 0) *(ps2_u128 *)PS2_PTR(t0) = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 12));
    if (t2 != 0) *(ps2_u128 *)PS2_PTR(t2) = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 16));
    if (t1 != 0) *(ps2_u128 *)PS2_PTR(t1) = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 24));
}
