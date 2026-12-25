/* Derived from newlib stdlib strtol.c (_strtol_r), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const s8 av1_g_0041e8a8[]; /* kinds of character, from -1 up */
extern u64 av1_fn_00217278(u64 a, u64 b); /* a * b */

#define is_upper(c) ((av1_g_0041e8a8 + 1)[c] & 1)
#define is_letter(c) ((av1_g_0041e8a8 + 1)[c] & 3)
#define is_digit(c) ((av1_g_0041e8a8 + 1)[c] & 4)
#define is_space(c) ((av1_g_0041e8a8 + 1)[c] & 8)

#define LOWEST ((u64)-1 << 63)
#define HIGHEST ((u64)-1 >> 1)
#define ERANGE 34

/* Text to 64-bit integer. *end gets the address after the number, or the start when there is none. */
s64 func_00386570(void *reent, const char *text, s32 *end, s32 base) {
    register const char *s = text;
    register u64 value;
    register s32 c;
    register u64 limit;
    register s32 negative = 0, any, last_digit;

    do {
        c = *s++;
    } while (is_space(c));
    if (c == '-') {
        negative = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) base = c == '0' ? 8 : 10;

    /* The largest value that can take one more digit, and the largest digit it can take. */
    limit = negative ? LOWEST : HIGHEST;
    last_digit = (s32)(limit % (u64)base);
    limit = limit / (u64)base;
    for (value = 0, any = 0;; c = *s++) {
        if (is_digit(c)) c -= '0';
        else if (is_letter(c)) c -= is_upper(c) ? 'A' - 10 : 'a' - 10;
        else break;
        if (c >= base) break;
        if (any < 0 || value > limit || (value == limit && c > last_digit)) {
            any = -1;
        } else {
            any = 1;
            value = av1_fn_00217278(value, (u64)base);
            value += (u64)c;
        }
    }
    if (any < 0) {
        value = negative ? LOWEST : HIGHEST;
        *(s32 *)reent = ERANGE;
    } else if (negative) {
        value = -value;
    }
    if (end != 0) *end = PS2_ADDR(any ? s - 1 : text);
    return (s64)value;
}
