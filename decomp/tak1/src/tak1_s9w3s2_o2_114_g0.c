#include "ps2_types.h"

extern u64 av1_s9w3s2_fn_00217278(u64 a0, u64 a1);
extern u64 av1_s9w3s2_fn_00391d30(u64 a0, u64 a1);
extern u64 av1_s9w3s2_fn_00392300(u64 a0, u64 a1);
extern u8 av1_s9w3s2_g_0041e8a9[];

u64 av1_s9w3s2_00385030(s32 *rptr, const char *nptr, char **endptr, s32 base) {
    const char *s;
    u64 acc;
    s32 c;
    u64 cutoff;
    s32 neg;
    s32 any;
    s32 cutlim;

    s = nptr;
    neg = 0;
    do {
        c = *s++;
    } while (av1_s9w3s2_g_0041e8a9[c] & 8);
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) {
        base = (c == '0') ? 8 : 10;
    }
    cutoff = av1_s9w3s2_fn_00391d30((u64)-1, (u64)base);
    cutlim = (s32)av1_s9w3s2_fn_00392300((u64)-1, (u64)base);
    for (acc = 0, any = 0;; c = *s++) {
        if (av1_s9w3s2_g_0041e8a9[c] & 4) {
            c -= '0';
        } else if (av1_s9w3s2_g_0041e8a9[c] & 3) {
            c -= (av1_s9w3s2_g_0041e8a9[c] & 1) ? ('A' - 10) : ('a' - 10);
        } else {
            break;
        }
        if (c >= base) {
            break;
        }
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc = av1_s9w3s2_fn_00217278(acc, (u64)base) + (u64)c;
        }
    }
    if (any < 0) {
        acc = (u64)-1;
        *rptr = 34;
    } else if (neg) {
        acc = (u64)(-(s64)acc);
    }
    if (endptr != 0) {
        *endptr = (char *)(any ? s - 1 : nptr);
    }
    return acc;
}
