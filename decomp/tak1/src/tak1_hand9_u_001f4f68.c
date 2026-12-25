#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001eb498(s32 owner);
extern void av1_fn_0030bee0(s32 object, ps2_u128 position);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

/* Calls a virtual function: each table entry holds a this-adjustment and an address. */
#define VCALL0(obj, slot) \
    PS2_CALLFN(void, (s32), S32_AT(S32_AT(obj, 0x30), (slot) + 4))((obj) + *(s16 *)PS2_PTR(S32_AT(obj, 0x30) + (slot)))

#define HELD(self) S32_AT(S32_AT(self, 0), 0x4328)

/* Raises a vector's y. */
static __inline__ ps2_u128 add_y(ps2_u128 v, f32 f) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, f);
    PS2_VU0J_VBCK(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}

/* Puts the held object just above its holder, and starts it again. */
void func_001F4F68(s32 self) {
    av1_fn_001eb498(S32_AT(self, 0x9c));
    if (*(u8 *)PS2_PTR(S32_AT(self, 0x9c) + 0xfec) == 0) {
        s32 flags = S32_AT(self, 0xdc);
        if (flags & 4) {
            if (flags & 1) {
                av1_fn_0030bee0(HELD(self), add_y(VEC_AT(S32_AT(self, 0), 0x40), 0.2f));
                VCALL0(HELD(self), 0xa8);
                VCALL0(HELD(self), 0x90);
            }
        }
    }
}
