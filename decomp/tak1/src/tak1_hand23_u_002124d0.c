#include "ps2_types.h"
#include "ps2_vu0_mmi.h" /* PS2_EE_BREAK1 */

/* Stops the program with breakpoint code 1. */
void func_002124D0(void) { PS2_EE_BREAK1(); }
