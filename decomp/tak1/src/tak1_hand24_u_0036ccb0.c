/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The interface of the first vector unit. */
#define VIF_RESET (*(volatile u32 *)PS2_PTR(0x10003c10))
#define VIF_ERRORS (*(volatile u32 *)PS2_PTR(0x10003c20))

/* Resets it and tells it to ignore errors in its commands. */
void func_0036CCB0(void) {
    VIF_RESET = 1;
    VIF_ERRORS = 6;
}
