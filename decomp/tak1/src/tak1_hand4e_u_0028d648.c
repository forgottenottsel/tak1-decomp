#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028ba78(s32 a0);
extern s32 av1_fn_0028bc20(s32 a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0028baa0(void);

s32 func_0028D648(u16 a0, s32 a1, s32 a2) {
s32 p = av1_fn_0028ba78(12);
while (p != 0) {
s32 r = av1_fn_0028bc20(p, a0, a1, 0, 0, 0, a2, 0);
if (r != 0) return r;
p = av1_fn_0028baa0();
}
return 0;
}
