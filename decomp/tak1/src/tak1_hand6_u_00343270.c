#include "ps2_types.h"

extern const u8 av1_g_0041e8a9[];

/* ctype-table tolower: bit 0 of the entry marks an upper-case letter. */
static __inline__ s32 to_lower(s32 c) {
    return (av1_g_0041e8a9[c] & 1) ? c + 0x20 : c;
}

/* Case-insensitive string compare that accepts null strings. Returns b - a at the first difference. */
s32 func_00343270(const char *a, const char *b) {
    s32 i;
    s32 ca;
    s32 cb;

    if (a == b) {
        return 0;
    }
    if (a != 0 && b == 0) {
        return *(const s8 *)a;
    }
    if (b != 0 && a == 0) {
        return -*(const s8 *)b;
    }
    i = 0;
    while (ca = ((const s8 *)a)[i], cb = ((const s8 *)b)[i], to_lower(ca) == to_lower(cb)) {
        if (ca == 0) {
            return 0;
        }
        i++;
    }
    return cb - ca;
}
