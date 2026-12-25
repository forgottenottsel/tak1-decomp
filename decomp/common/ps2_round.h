#ifndef OPENTAK_PS2_ROUND_H
#define OPENTAK_PS2_ROUND_H
/* Rounding of f32 values, as the game's hand-written inline assembly does it (0x18f888, 0x2845a0, 0x276138, 0x126d68).
 *
 * The five macros below exist only for the helpers in this file. Do not use them anywhere else: compare, subtract,
 * convert and mask in plain C. Each has a C version for the PC with the same result. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#if defined(__mips__)
/* sub.s: a - b. */
#define PS2_FPU_SUB_S(out, a, b) __asm__("sub.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
/* add.s: a + b. gcc never puts inline assembly in a delay slot, and retail leaves a nop there after this one. */
#define PS2_FPU_ADD_S(out, a, b) __asm__("add.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
/* cvt.s.w: the f32 value of the whole number whose bits an FPU register holds. */
#define PS2_FPU_CVT_S_W(out, a) __asm__("cvt.s.w %0, %1" : "=f"(out) : "f"(a))
/* slt: 1 when a < b as signed 32-bit numbers, otherwise 0. */
#define PS2_EE_SLT(out, a, b) __asm__("slt %0, %z1, %z2" : "=r"(out) : "Jr"(a), "Jr"(b))
/* and of two general registers. */
#define PS2_EE_AND(out, a, b) __asm__("and %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#else
#include <math.h>
#include <string.h>
static __inline__ f32 ps2_cvt_s_w_host(f32 a) {
    s32 bits;
    memcpy(&bits, &a, sizeof bits);
    return (f32)bits;
}
#define PS2_FPU_SUB_S(out, a, b) ((out) = (a) - (b))
#define PS2_FPU_ADD_S(out, a, b) ((out) = (a) + (b))
#define PS2_FPU_CVT_S_W(out, a) ((out) = ps2_cvt_s_w_host(a))
#define PS2_EE_SLT(out, a, b) ((out) = (s32)(a) < (s32)(b))
#define PS2_EE_AND(out, a, b) ((out) = (a) & (b))
#endif

/* The largest whole number that is not above x, for numbers below 2^22. 1.5 * 2^23 leaves no room for a fraction, and
 * the EE's FPU always rounds towards zero, so the sum drops it. A PC rounds to the nearest, where the same sum would
 * give 2 for 1.7: there floorf gives the EE's result. */
#if defined(__mips__)
static __inline__ f32 ps2_drop_fraction(f32 x) { return x + 12582912.0f - 12582912.0f; }
#else
static __inline__ f32 ps2_drop_fraction(f32 x) { return floorf(x) + 0.0f; } /* + 0.0f: the EE's sum never gives -0.0f */
#endif

/* The largest whole number that is not above x. Takes one off if the sum above ended above x.
 * It looks only at the sign bit, so -0.0f gives -1, as on the EE. */
static __inline__ f32 ps2_floor(f32 x) {
    f32 whole = ps2_drop_fraction(x), part;
    s32 bits;
    PS2_FPU_SUB_S(part, x, whole);
    PS2_FPU_MFC1(bits, part);
    PS2_EE_SLT(bits, bits, 0);
    PS2_FPU_MTC1(part, bits);
    PS2_FPU_CVT_S_W(part, part);
    PS2_FPU_SUB_S(whole, whole, part);
    return whole;
}

/* The smallest whole number that is not below x. Adds one if x has a fraction above the sum. */
static __inline__ f32 ps2_ceil(f32 x) {
    f32 whole = ps2_drop_fraction(x), part;
    s32 bits;
    PS2_FPU_SUB_S(part, x, whole);
    PS2_FPU_MFC1(bits, part);
    PS2_EE_SLT(bits, 0, bits);
    PS2_FPU_MTC1(part, bits);
    PS2_FPU_CVT_S_W(part, part);
    PS2_FPU_ADD_S(whole, whole, part);
    return whole;
}

/* x without its fraction: rounded towards zero. Adds one to the floor of a negative number that is not whole. */
static __inline__ f32 ps2_truncate(f32 x) {
    f32 whole = ps2_drop_fraction(x), part;
    s32 bits, negative;
    PS2_FPU_MFC1(bits, x);
    PS2_EE_SLT(negative, bits, 0);
    PS2_FPU_SUB_S(part, x, whole);
    PS2_FPU_MFC1(bits, part);
    PS2_EE_SLT(bits, 0, bits);
    PS2_EE_AND(bits, negative, bits);
    PS2_FPU_MTC1(part, bits);
    PS2_FPU_CVT_S_W(part, part);
    return whole + part;
}

#endif
