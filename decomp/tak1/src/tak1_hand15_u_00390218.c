/* Kernel support library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define INTERRUPTS_ON 0x10000 /* in the status register */

/* Turns interrupts off, and says whether they were on. An interrupt can come between the two instructions, so it is
 * repeated until the status register shows them off. */
s32 func_00390218(void) {
    u32 before;
    u32 status;

    PS2_EE_MFC0_STATUS(before);
    before &= INTERRUPTS_ON;
    if (before) {
        do {
            PS2_EE_DI();
            PS2_EE_SYNC_P();
            PS2_EE_MFC0_STATUS(status);
            status &= INTERRUPTS_ON;
        } while (status);
    }

    return before != 0;
}
