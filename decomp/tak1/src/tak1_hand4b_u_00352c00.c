#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_003538f0(s32);
extern s32 av1_fn_003534d0(s32);
extern s32 av1_fn_00350020(s32);
extern u32 av1_fn_00384098(void);

s32 func_00352C00(s32 a0) {
s32 r;
u32 n;
r = av1_fn_003538f0(a0);
if (r != 0) {
if ((*(u32 *)PS2_PTR(av1_fn_00350020(av1_fn_003534d0(a0)) + 28) >> 1) < 2) {
n = 1;
} else {
n = *(u32 *)PS2_PTR(av1_fn_00350020(av1_fn_003534d0(a0)) + 28) >> 1;
}
*(u32 *)PS2_PTR(a0 + 32) = n + av1_fn_00384098() % n;
}
return r;
}
