#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0041e8a9[]; /* character classes; bit 0 = upper case */

/* Lower-case form of a character. */
static __inline__ s32 to_lower_28be20(s32 c) { return (av1_g_0041e8a9[c] & 1) ? c + 0x20 : c; }

/* Compares two paths, ignoring case and the kind of slash; returns -1, 0 or 1. */
s32 func_0028BE20(const s8 *a, const s8 *b) {
    while (*a && *b) {
        s8 ca = to_lower_28be20(*a);
        s8 cb = to_lower_28be20(*b);
        if (ca == '/') ca = '\\';
        if (cb == '/') cb = '\\';
        if (ca < cb) return -1;
        if (ca > cb) return 1;
        a++;
        b++;
    }
    if (*a < *b) return -1;
    return *a > *b;
}
