/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0038d220(const char *fmt, ...); /* printf */
extern s32 av1_fn_0038ca60(u64 value);             /* the integer nearest to the double with these bits */
extern u64 av1_fn_00391448(f64 value);             /* a double to an integer */
extern void (*av1_g_003eb4b0[])(s32 c);            /* writes a character */
extern const char av1_g_0041f6e0[]; /* "0.%d" */
extern const char av1_g_0041f6e8[]; /* "e+%d" */
extern const char av1_g_0041f6f0[]; /* "e%d" */

/* Prints a double as 0.dddddd and a power of ten. Retail converts the digits to an integer and then hands that to a
 * function that wants the bits of a double, so what it prints for them is wrong; kept as it is. */
void func_0038CAF0(f64 value) {
    s32 exponent = 0;
    s32 digits;

    if (value < 0.0) {
        value = 0.0 - value;
        av1_g_003eb4b0[0]('-');
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = av1_fn_0038ca60(av1_fn_00391448(value * 1000000.0));
    av1_fn_0038d220(av1_g_0041f6e0, digits);
    if (exponent >= 0) av1_fn_0038d220(av1_g_0041f6e8, exponent);
    else av1_fn_0038d220(av1_g_0041f6f0, exponent);
}
