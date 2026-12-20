/* Derived from zlib (inflate), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00411290[];
extern u8 av1_g_00411228[];
extern u8 av1_g_00411248[];
extern u8 av1_g_00411260[];
extern u8 av1_g_0042a0d8[];
extern s32 av1_fn_002c8f88(u8 *s, u8 *z, s32 r);
extern void av1_fn_002c8df0(void *arg0, u8 *arg1, s32 *arg2);
extern u8 av1_g_00411278[];

/* z_stream fields */
#define NEXT_IN(z) (*(u32 *)((z) + 0x00))
#define AVAIL_IN(z) (*(u32 *)((z) + 0x04))
#define TOTAL_IN(z) (*(u32 *)((z) + 0x08))
#define MSG(z) (*(u32 *)((z) + 0x18))
#define STATE(z) (*(u32 *)((z) + 0x1c))
#define ADLER(z) (*(u32 *)((z) + 0x30))
/* internal_state fields */
#define ST(z) ((u8 *)PS2_PTR(STATE(z)))
#define S_MODE(z) (*(u32 *)(ST(z) + 0x00))
#define S_METHOD(z) (*(u32 *)(ST(z) + 0x04))
#define S_WAS(z) (*(u32 *)(ST(z) + 0x04))
#define S_MARKER(z) (*(u32 *)(ST(z) + 0x04))
#define S_NEED(z) (*(u32 *)(ST(z) + 0x08))
#define S_NOWRAP(z) (*(s32 *)(ST(z) + 0x0c))
#define S_WBITS(z) (*(u32 *)(ST(z) + 0x10))
#define S_BLOCKS(z) (*(u8 **)(ST(z) + 0x14))

#define NEEDBYTE \
    { \
        if (AVAIL_IN(z) == 0) { \
            return r; \
        } \
        r = f; \
    }
#define NEXTBYTE (AVAIL_IN(z)--, TOTAL_IN(z)++, *(u8 *)PS2_PTR(NEXT_IN(z)++))

s32 func_002CAA70(u8 *z, s32 f) {
    s32 r;
    u32 b;

    if (z == 0 || STATE(z) == 0 || NEXT_IN(z) == 0) {
        return -2;
    }
    f = f == 4 ? -5 : 0;
    r = -5;
    for (;;) {
        switch (S_MODE(z)) {
        case 0:
            NEEDBYTE;
            if (((S_METHOD(z) = NEXTBYTE) & 0xf) != 8) {
                S_MODE(z) = 13;
                MSG(z) = PS2_ADDR(av1_g_00411228);
                S_MARKER(z) = 5;
                break;
            }
            if ((S_METHOD(z) >> 4) + 8 > S_WBITS(z)) {
                S_MODE(z) = 13;
                MSG(z) = PS2_ADDR(av1_g_00411248);
                S_MARKER(z) = 5;
                break;
            }
            S_MODE(z) = 1;
            /* fall through */
        case 1:
            NEEDBYTE;
            b = NEXTBYTE;
            if (((S_METHOD(z) << 8) + b) % 31) {
                S_MODE(z) = 13;
                MSG(z) = PS2_ADDR(av1_g_00411260);
                S_MARKER(z) = 5;
                break;
            }
            if (!(b & 0x20)) {
                S_MODE(z) = 7;
                break;
            }
            S_MODE(z) = 2;
            /* fall through */
        case 2:
            NEEDBYTE;
            S_NEED(z) = (u32)NEXTBYTE << 24;
            S_MODE(z) = 3;
            /* fall through */
        case 3:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE << 16;
            S_MODE(z) = 4;
            /* fall through */
        case 4:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE << 8;
            S_MODE(z) = 5;
            /* fall through */
        case 5:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE;
            ADLER(z) = S_NEED(z);
            S_MODE(z) = 6;
            return 2;
        case 6:
            S_MODE(z) = 13;
            MSG(z) = PS2_ADDR(av1_g_0042a0d8);
            S_MARKER(z) = 0;
            return -2;
        case 7:
            r = av1_fn_002c8f88(S_BLOCKS(z), z, r);
            if (r == -3) {
                S_MODE(z) = 13;
                S_MARKER(z) = 0;
                break;
            }
            if (r == 0) {
                r = f;
            }
            if (r != 1) {
                return r;
            }
            r = f;
            av1_fn_002c8df0(S_BLOCKS(z), z, (s32 *)&S_WAS(z));
            if (S_NOWRAP(z)) {
                S_MODE(z) = 12;
                break;
            }
            S_MODE(z) = 8;
            /* fall through */
        case 8:
            NEEDBYTE;
            S_NEED(z) = (u32)NEXTBYTE << 24;
            S_MODE(z) = 9;
            /* fall through */
        case 9:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE << 16;
            S_MODE(z) = 10;
            /* fall through */
        case 10:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE << 8;
            S_MODE(z) = 11;
            /* fall through */
        case 11:
            NEEDBYTE;
            S_NEED(z) += (u32)NEXTBYTE;
            if (S_WAS(z) != S_NEED(z)) {
                S_MODE(z) = 13;
                MSG(z) = PS2_ADDR(av1_g_00411278);
                S_MARKER(z) = 5;
                break;
            }
            S_MODE(z) = 12;
            /* fall through */
        case 12:
            return 1;
        case 13:
            return -3;
        default:
            return -2;
        }
    }
}
