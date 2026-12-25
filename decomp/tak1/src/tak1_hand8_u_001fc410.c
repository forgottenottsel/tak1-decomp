#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Sine and cosine from the VU0 microprogram at 0xd0 (angle in vf1.x, results in vf2.x and vf3.x). */
#define VU0_SINCOS(s, c, angle) \
    { \
        s32 bits_; \
        PS2_VU0_QMTC2(vf1, angle); \
        PS2_VU0_VCALLMS(0xd0); \
        PS2_VU0_QMFC2_I(bits_, vf2); \
        PS2_FPU_MTC1(s, bits_); \
        PS2_VU0_QMFC2(bits_, vf3); \
        PS2_FPU_MTC1(c, bits_); \
    }

#define F32AT(p, off) (*(f32 *)PS2_PTR((p) + (off)))

/* Turns the object to its heading: rotation matrix about y. */
void func_001FC410(s32 self) {
    s32 obj = *(s32 *)PS2_PTR(self);
    f32 one = 1.0f;
    f32 heading = F32AT(obj, 0x384);
    f32 *m = (f32 *)PS2_PTR(obj + 0x50);
    f32 sincos[2];
    f32 s;
    f32 c;
    VU0_SINCOS(s, c, heading)
    sincos[0] = s;
    sincos[1] = c;
    F32AT(obj, 0x50) = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = one;
    m[5] = 0.0f;
    m[6] = s;
    m[7] = 0.0f;
    m[8] = c;
    (void)sincos;
}
