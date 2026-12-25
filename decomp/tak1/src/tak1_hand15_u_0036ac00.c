#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_003e7ba4;
extern s32 av1_g_00456884;
extern s32 av1_g_00456888;

/* Calls the function that wants to know when the drive is done, unless that is switched off. */
void func_0036AC00(void) {
    if (av1_g_00456884 && !av1_g_003e7ba4) PS2_CALLFN(void, (s32), av1_g_00456884)(av1_g_00456888);
}
