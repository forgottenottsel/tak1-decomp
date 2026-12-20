#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);


static __inline__ void va_302e98(s32 o, s32 vt) {
PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 172))(o + *(s16 *)PS2_PTR(vt + 168));
}
static __inline__ void vb_302e98(s32 o, s32 vt) {
PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 148))(o + *(s16 *)PS2_PTR(vt + 144));
}

void func_00302E98(s32 a0, s32 a1) {
s32 k = av1_fn_002be098(a0, a1);
f32 x = av1_fn_002be0f8(a0, a1);
f32 y = av1_fn_002be0f8(a0, a1);
f32 z = av1_fn_002be0f8(a0, a1);
ps2_u128 q;
PS2_MMI_PEXTLW_NV(q, z, x);
PS2_MMI_PEXTLW_NV(q, y, q);
*(ps2_u128 *)PS2_PTR(k + 64) = q;
va_302e98(k, *(s32 *)PS2_PTR(k + 48));
vb_302e98(k, *(s32 *)PS2_PTR(k + 48));
}
