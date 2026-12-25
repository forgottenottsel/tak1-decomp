/* Kernel support library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define INTERRUPTS_ON 0x10000 /* in the status register */

/* Turns interrupts off, and says whether they were on. An interrupt can come between the two instructions, so it is
 * repeated until the status register shows them off. */
static __inline__ s32 interrupts_off(void) {
    s32 status;
    s32 were_on;

    PS2_EE_MFC0_STATUS(were_on);
    were_on &= INTERRUPTS_ON;
    if (were_on) {
        do {
            PS2_EE_DI();
            PS2_EE_SYNC_P();
            PS2_EE_MFC0_STATUS(status);
            status &= INTERRUPTS_ON;
        } while (status);
    }
    return were_on;
}

#define OUT_OF_MEMORY 12
#define NO_MEMORY 0xffffffffU

extern s32 av1_g_003eacf8; /* where the heap ends now */
extern s32 av1_fn_0038b440(void); /* where the memory for it ends */
extern s32 *av1_fn_00380be0(void); /* errno */

/* sbrk: makes the heap longer. Returns its old end, or -1 if there is no more memory. */
u32 func_0038BB30(s32 bytes) {
    s32 were_on = interrupts_off();
    u32 end = av1_g_003eacf8 + bytes;
    u32 old;

    if ((u32)av1_fn_0038b440() < end) {
        *av1_fn_00380be0() = OUT_OF_MEMORY;
        if (were_on) PS2_EE_EI();
        return NO_MEMORY;
    }
    old = av1_g_003eacf8;
    av1_g_003eacf8 = end;
    if (were_on) PS2_EE_EI();
    return old;
}
