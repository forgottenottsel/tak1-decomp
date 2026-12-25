#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))
#define MAT33_AT(p, o) ((const f32 *)PS2_PTR((p) + (o)))

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Sine and cosine through the VU0 micro programs. */
static __inline__ f32 vu0_sin(f32 angle) {
    f32 f;
    PS2_VU0J_MICRO1(f, 0x88, angle);
    return f;
}

static __inline__ f32 vu0_cos(f32 angle) {
    f32 f;
    PS2_VU0J_MICRO1(f, 0xb0, angle);
    return f;
}

/* Works out the sizes of the shadow from its owner's scale, and its direction from its heading. */
void func_001DBC58(s32 self) {
    s32 owner = S32_AT(self, 0x9c);
    f32 heading;

    F32_AT(self, 0x174) = F32_AT(owner, 0x58) * F32_AT(self, 0x160);
    F32_AT(self, 0x178) = F32_AT(owner, 0x58) * F32_AT(self, 0x164);
    F32_AT(self, 0x190) = F32_AT(owner, 0x58) * F32_AT(self, 0x16c);
    heading = F32_AT(self, 0x170);
    VEC_AT(self, 0x180) = vec_make(0.0f, -vu0_sin(heading), vu0_cos(heading));
}
