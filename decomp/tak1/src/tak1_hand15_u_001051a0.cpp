#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* These are inline C++ methods that retail emitted out of line, unoptimised: parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

/* Cosine of an angle in radians, computed by a VU0 program. */
extern "C" f32 func_001051A0(IN_REG f32 angle) {
    f32 result;
    IN_REG s32 bits;
    PS2_FPU_MFC1(bits, angle);
    PS2_VU0_QMTC2(vf1, bits);
    PS2_VU0_VCALLMS(0xb0);
    PS2_VU0_QMFC2_I(bits, vf2);
    PS2_FPU_MTC1(result, bits);
    return result;
}
