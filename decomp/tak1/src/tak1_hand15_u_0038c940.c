/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define SERIAL_STATUS (*(volatile u32 *)PS2_PTR(0x1000f130))
#define SERIAL_OUT (*(volatile u8 *)PS2_PTR(0x1000f180))
#define SERIAL_FULL 0x8000

/* Writes a byte to the serial port. */
s32 func_0038C940(s32 c) {
    while (SERIAL_STATUS & SERIAL_FULL) {
    }
    SERIAL_OUT = (u8)c;
    return c;
}
