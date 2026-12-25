#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

/* First occurrence of s2 in s1, or null. */
const char *func_003854B0(const char *s1, const char *s2) {
    if (*s1 == 0) {
        if (*s2) return 0;
        return s1;
    }
    while (*s1) {
        s32 i = 0;
        for (;;) {
            if (s2[i] == 0) return s1;
            if (s2[i] != s1[i]) break;
            i++;
        }
        s1++;
    }
    return 0;
}
