#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00203a00(s32 a0, s32 a1);
extern void av1_fn_001b9458(s32 a0, s32 a1);
extern void av1_fn_001b9498(s32 a0, f32 *a1, f32 *a2);
extern void av1_fn_001ff4a8(s32 a0, f32 f12, f32 f13);
extern s32 av1_fn_001c19a0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_fn_001fff30(s32 a0);

static __inline__ ps2_u128 mul_1ff270(s32 a0, ps2_u128 v) {
    f32 *m = (f32 *)PS2_PTR(a0 + 0x50);
    f32 x;
    f32 y;
    f32 z;
    f32 r0;
    f32 r1;
    f32 r2;
    ps2_u128 q;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    r0 = x * m[0] + y * m[1] + z * m[2];
    r1 = x * m[3] + y * m[4] + z * m[5];
    r2 = x * m[6] + y * m[7] + z * m[8];
    PS2_MMI_PEXTLW_NV(q, r2, r0);
    PS2_MMI_PEXTLW_NV(q, r1, q);
    return q;
}

void func_001FF270(s32 a0) {
    f32 buf[2];
    s32 p = *(s32 *)PS2_PTR(a0 + 0x9c);
    av1_fn_00203a00(p + 8, p + 0x34);
    {
        s32 e = *(s32 *)PS2_PTR(a0 + 0x9c);
        s32 vt = *(s32 *)PS2_PTR(e + 4) + 0x10;
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 4))(e + *(s16 *)PS2_PTR(vt));
    }
    av1_fn_001b9458(*(s32 *)PS2_PTR(a0), a0 + 8);
    *(u8 *)PS2_PTR(a0 + 0xa0) = 0;
    *(s32 *)PS2_PTR(a0 + 0x170) = 0;
    *(s32 *)PS2_PTR(a0 + 0x17c) = 0;
    {
        s32 o = *(s32 *)PS2_PTR(a0);
        ps2_u128 q = mul_1ff270(o, PS2_LQ(PS2_PTR(o + 0x80)));
        PS2_MMI_PEXTUW_Z_W2_NV(*(f32 *)PS2_PTR(a0 + 0x178), q);
        av1_fn_001b9498(o, &buf[0], &buf[1]);
    }
    av1_fn_001ff4a8(a0, buf[0], buf[1]);
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x9c) + 0x51c) = 0;
    av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 0x600, 1, 1, 0, 1);
    av1_fn_001fff30(a0);
}
