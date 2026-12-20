#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00253cd0(s32, s32);
extern void av1_fn_0025cc00(u16, s32);
extern void av1_fn_0025cc40(u16, s32);
extern void av1_fn_00281300(s32);

void func_00281A08(s32 p, s32 *list) {
s32 d;
*(s32 **)PS2_PTR(p + 76) = list;
d = *(s32 *)PS2_PTR(*list + 4); if (d <= 0) d = 0; else d = *(s32 *)PS2_PTR(*list);
*(u16 *)PS2_PTR(p + 68) = av1_fn_00253cd0(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(d) + 368), *(u16 *)PS2_PTR(p + 68));
av1_fn_0025cc00(*(u16 *)PS2_PTR(p + 68), 0);
av1_fn_0025cc40(*(u16 *)PS2_PTR(p + 68), 0);
av1_fn_00281300(p);
}
