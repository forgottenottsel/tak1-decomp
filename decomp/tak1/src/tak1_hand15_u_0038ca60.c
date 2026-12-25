#include "ps2_vu0_mmi.h"

/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"

#define EXPONENT_BIAS 0x433 /* so that the fraction counts as a whole number */
#define FRACTION_BITS 52
#define TOO_LARGE 9999

/* Rounds a double, given as its bits, to a whole number; the sign is not looked at. */
s32 func_0038CA60(u64 bits) {
    s64 exponent = (bits << 1) >> 53;

    exponent -= EXPONENT_BIAS;
    if (exponent < -(FRACTION_BITS + 1)) return 0;
    if (exponent >= 13) return TOO_LARGE;
    bits = (bits << 12) >> 12;
    bits |= (u64)1 << FRACTION_BITS;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (s32)(exponent - 2); /* two bits more, for the rounding */
        if ((bits & 3) == 3) {
            bits = (bits >> 2) + 1;
        } else {
            bits >>= 2;
        }
    } else {
        bits <<= (s32)exponent;
    }
    return (s32)bits;
}
