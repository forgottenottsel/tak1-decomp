#include "ps2_types.h"

/* Bob Jenkins' lookup2 hash (public domain, 1996); see THIRD_PARTY_NOTICES.md. */

/* Mixes three 32-bit values reversibly. */
#define MIX(a, b, c) { \
    a -= b; a -= c; a ^= (c >> 13); \
    b -= c; b -= a; b ^= (a << 8); \
    c -= a; c -= b; c ^= (b >> 13); \
    a -= b; a -= c; a ^= (c >> 12); \
    b -= c; b -= a; b ^= (a << 16); \
    c -= a; c -= b; c ^= (b >> 5); \
    a -= b; a -= c; a ^= (c >> 3); \
    b -= c; b -= a; b ^= (a << 10); \
    c -= a; c -= b; c ^= (b >> 15); \
}

/* Hash of `length` bytes at `k`; `initval` is the previous hash or any number. */
u32 func_002878B0(const u8 *k, u32 length, u32 initval) {
    u32 a, b, c, len;

    len = length;
    a = b = 0x9e3779b9U; /* the golden ratio */
    c = initval;

    while (len >= 12) {
        a += (k[0] + ((u32)k[1] << 8) + ((u32)k[2] << 16) + ((u32)k[3] << 24));
        b += (k[4] + ((u32)k[5] << 8) + ((u32)k[6] << 16) + ((u32)k[7] << 24));
        c += (k[8] + ((u32)k[9] << 8) + ((u32)k[10] << 16) + ((u32)k[11] << 24));
        MIX(a, b, c);
        k += 12;
        len -= 12;
    }

    c += length;
    switch (len) { /* the last 11 bytes; the low byte of c holds the length */
        case 11: c += ((u32)k[10] << 24); /* fall through */
        case 10: c += ((u32)k[9] << 16); /* fall through */
        case 9: c += ((u32)k[8] << 8); /* fall through */
        case 8: b += ((u32)k[7] << 24); /* fall through */
        case 7: b += ((u32)k[6] << 16); /* fall through */
        case 6: b += ((u32)k[5] << 8); /* fall through */
        case 5: b += k[4]; /* fall through */
        case 4: a += ((u32)k[3] << 24); /* fall through */
        case 3: a += ((u32)k[2] << 16); /* fall through */
        case 2: a += ((u32)k[1] << 8); /* fall through */
        case 1: a += k[0];
    }
    MIX(a, b, c);
    return c;
}
