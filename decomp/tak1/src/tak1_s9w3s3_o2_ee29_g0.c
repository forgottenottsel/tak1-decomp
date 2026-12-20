#include "ps2_types.h"

extern f32 av1_s9w3s3_g_0041e358[];

#define GET_FLOAT_WORD(i, d) \
    do { \
        union { \
            f32 value; \
            s32 ival; \
        } gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.ival; \
    } while (0)

#define SET_FLOAT_WORD(d, i) \
    do { \
        union { \
            f32 value; \
            s32 ival; \
        } sf_u; \
        sf_u.ival = (i); \
        (d) = sf_u.value; \
    } while (0)

f32 av1_s9w3s3_0037e6b8(f32 x, f32 y) {
    s32 n, hx, hy, hz, ix, iy, sx, i;

    GET_FLOAT_WORD(hx, x);
    GET_FLOAT_WORD(hy, y);
    sx = hx & (s32)0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    if (hy == 0 || (hx >= 0x7f800000) || (hy > 0x7f800000)) {
        return (x * y) / (x * y);
    }
    if (hx < hy) {
        return x;
    }
    if (hx == hy) {
        return av1_s9w3s3_g_0041e358[(u32)sx >> 31];
    }

    if (hx < 0x00800000) {
        for (ix = -126, i = (hx << 8); i > 0; i <<= 1) {
            ix -= 1;
        }
    } else {
        ix = (hx >> 23) - 127;
    }

    if (hy < 0x00800000) {
        for (iy = -126, i = (hy << 8); i >= 0; i <<= 1) {
            iy -= 1;
        }
    } else {
        iy = (hy >> 23) - 127;
    }

    if (ix >= -126) {
        hx = 0x00800000 | (0x007fffff & hx);
    } else {
        n = -126 - ix;
        hx = hx << n;
    }
    if (iy >= -126) {
        hy = 0x00800000 | (0x007fffff & hy);
    } else {
        n = -126 - iy;
        hy = hy << n;
    }

    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        if (hz < 0) {
            hx = hx + hx;
        } else {
            if (hz == 0) {
                return av1_s9w3s3_g_0041e358[(u32)sx >> 31];
            }
            hx = hz + hz;
        }
    }
    hz = hx - hy;
    if (hz >= 0) {
        hx = hz;
    }

    if (hx == 0) {
        return av1_s9w3s3_g_0041e358[(u32)sx >> 31];
    }
    while (hx < 0x00800000) {
        hx = hx + hx;
        iy -= 1;
    }
    if (iy >= -126) {
        hx = ((hx - 0x00800000) | ((iy + 127) << 23));
        SET_FLOAT_WORD(x, hx | sx);
    } else {
        n = -126 - iy;
        hx >>= n;
        SET_FLOAT_WORD(x, hx | sx);
    }
    return x;
}
