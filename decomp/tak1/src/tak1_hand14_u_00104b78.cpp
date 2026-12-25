#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* These are inline C++ methods that retail emitted out of line, unoptimised: parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

/* Absolute value of an integer. */
extern "C" s32 func_00104B78(IN_REG s32 value) {
    s32 result;
    PS2_MMI_PABSW_S32(result, value);
    return result;
}
