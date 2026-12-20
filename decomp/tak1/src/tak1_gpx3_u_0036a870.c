#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define REG32_36A870(a) (*(volatile s32 *)PS2_PTR(a))

s32 func_0036A870(void) {
    s32 busy;

    do {
        s32 vstat;

        busy = 0;
        if (REG32_36A870(0x10009000) & 0x100) {
            busy = 1;
        }
        if (REG32_36A870(0x1000a000) & 0x100) {
            busy |= 2;
        }
        if (REG32_36A870(0x10003c00) & 3) {
            busy |= 4;
        }
        PS2_VU0_CFC2(vstat, 29);
        if (vstat & 0x100) {
            busy |= 8;
        }
        if (REG32_36A870(0x10003020) & 0xc00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
