#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c1690(s32);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define F32AT(o, n) (*(f32 *)PS2_PTR((o) + (n)))
#define VEC(o, n) ((ps2_u128 *)PS2_PTR((o) + (n)))

/* v += dir * s */
static __inline__ void vec_add_scaled(ps2_u128 *v, const ps2_u128 *dir, f32 s) {
    ps2_u128 q;
    ps2_u128 d;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, d, *dir, q);
    PS2_VU0J_V3(add, xyzw, *v, *v, d);
}

/* Timed slide: advance the clock (at most to +0x124), then move and turn the object by the time step. */
void func_001FA5B0(s32 self) {
    f32 now = (f32)av1_fn_002c1690(S32AT(S32AT(self, 0), 0xa4) + 0x108) * 0.00333333341f;
    f32 step;
    s32 obj;
    s32 vt;
    if (F32AT(self, 0x124) < now) now = F32AT(self, 0x124);
    step = now - F32AT(self, 0x128);
    F32AT(self, 0x128) = now;
    vec_add_scaled(VEC(S32AT(self, 0), 0x40), VEC(self, 0x110), step);
    F32AT(S32AT(self, 0), 0x384) += F32AT(self, 0x120) * step;
    obj = S32AT(self, 0);
    vt = S32AT(obj, 0x30);
    PS2_CALLFN(void, (s32), S32AT(vt, 0xac))(obj + *(s16 *)PS2_PTR(vt + 0xa8));
}
