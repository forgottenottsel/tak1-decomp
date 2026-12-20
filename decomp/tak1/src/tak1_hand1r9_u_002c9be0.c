/* Derived from zlib (inflate_codes), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00411200[];
extern s32 av1_fn_002ca408(u32, u32, u32, u32, u8 *, u8 *);
extern u8 av1_g_003e6f38[];
extern u8 av1_g_004111c8[];
extern u8 av1_g_004111e8[];
extern s32 av1_fn_002cb8a8(u8 *, u8 *, s32);

/* inflate_blocks_state fields */
#define CODES(s) (*(u8 **)((s) + 0x04))
#define BITK(s) (*(u32 *)((s) + 0x1c))
#define BITB(s) (*(u32 *)((s) + 0x20))
#define WINDOW(s) (*(u32 *)((s) + 0x28))
#define END(s) (*(u32 *)((s) + 0x2c))
#define READ(s) (*(u32 *)((s) + 0x30))
#define WRITE(s) (*(u32 *)((s) + 0x34))
/* z_stream fields */
#define NEXT_IN(z) (*(u32 *)((z) + 0x00))
#define AVAIL_IN(z) (*(u32 *)((z) + 0x04))
#define TOTAL_IN(z) (*(u32 *)((z) + 0x08))
#define MSG(z) (*(u32 *)((z) + 0x18))
/* inflate_codes_state fields */
#define C_MODE(c) (*(u32 *)((c) + 0x00))
#define C_LEN(c) (*(u32 *)((c) + 0x04))
#define C_TREE(c) (*(u32 *)((c) + 0x08))
#define C_LIT(c) (*(u32 *)((c) + 0x08))
#define C_GET(c) (*(u32 *)((c) + 0x08))
#define C_NEED(c) (*(u32 *)((c) + 0x0c))
#define C_DIST(c) (*(u32 *)((c) + 0x0c))
#define C_LBITS(c) (*(u8 *)((c) + 0x10))
#define C_DBITS(c) (*(u8 *)((c) + 0x11))
#define C_LTREE(c) (*(u32 *)((c) + 0x14))
#define C_DTREE(c) (*(u32 *)((c) + 0x18))

#define MASK(i) (((u32 *)av1_g_003e6f38)[i])

#define SAVE_STATE() \
    { \
        BITB(s) = b; \
        BITK(s) = k; \
        AVAIL_IN(z) = n; \
        TOTAL_IN(z) += p - NEXT_IN(z); \
        NEXT_IN(z) = p; \
        WRITE(s) = q; \
    }
#define RESTORE_STATE() \
    { \
        p = NEXT_IN(z); \
        n = AVAIL_IN(z); \
        b = BITB(s); \
        k = BITK(s); \
        q = WRITE(s); \
        m = WAVAIL(); \
    }
#define OUT_ERR() \
    { \
        SAVE_STATE(); \
        return av1_fn_002cb8a8(s, z, r); \
    }
#define WAVAIL() (q < READ(s) ? READ(s) - q - 1 : END(s) - q)
#define PULL_BYTE() \
    { \
        if (n != 0) { \
            r = 0; \
        } else { \
            OUT_ERR(); \
        } \
        n--; \
        b |= (u32) * (u8 *)PS2_PTR(p++) << k; \
        k += 8; \
    }
#define FILL(j) \
    { \
        while (k < (j)) { \
            PULL_BYTE(); \
        } \
    }
#define DROP(j) \
    { \
        b >>= (j); \
        k -= (j); \
    }
#define WRAP_WINDOW() \
    { \
        if (q == END(s) && READ(s) != WINDOW(s)) { \
            q = WINDOW(s); \
            m = WAVAIL(); \
        } \
    }
#define FLUSH_OUT() \
    { \
        WRITE(s) = q; \
        r = av1_fn_002cb8a8(s, z, r); \
        q = WRITE(s); \
        m = WAVAIL(); \
    }
#define ROOM() \
    { \
        if (m == 0) { \
            WRAP_WINDOW(); \
            if (m == 0) { \
                FLUSH_OUT(); \
                WRAP_WINDOW(); \
                if (m == 0) { \
                    OUT_ERR(); \
                } \
            } \
        } \
        r = 0; \
    }
#define PUT_BYTE(a) \
    { \
        *(u8 *)PS2_PTR(q++) = (u8)(a); \
        m--; \
    }

s32 func_002C9BE0(u8 *s, u8 *z, s32 r) {
    u32 j;
    u32 t;
    u32 e;
    u32 b;
    u32 k;
    u32 p;
    u32 n;
    u32 q;
    u32 m;
    u32 f;
    u8 *c = CODES(s);

    RESTORE_STATE();

    for (;;) {
        switch (C_MODE(c)) {
        case 0:
            if (m >= 258 && n >= 10) {
                SAVE_STATE();
                r = av1_fn_002ca408(C_LBITS(c), C_DBITS(c), C_LTREE(c), C_DTREE(c), s, z);
                RESTORE_STATE();
                if (r != 0) {
                    C_MODE(c) = r == 1 ? 7 : 9;
                    break;
                }
            }
            C_NEED(c) = C_LBITS(c);
            C_TREE(c) = C_LTREE(c);
            C_MODE(c) = 1;
            /* fall through */
        case 1:
            j = C_NEED(c);
            FILL(j);
            t = C_TREE(c) + (b & MASK(j)) * 8;
            DROP(*(u8 *)PS2_PTR(t + 1));
            e = *(u8 *)PS2_PTR(t);
            if (e == 0) {
                C_LIT(c) = *(u32 *)PS2_PTR(t + 4);
                C_MODE(c) = 6;
                break;
            }
            if (e & 16) {
                C_GET(c) = e & 15;
                C_LEN(c) = *(u32 *)PS2_PTR(t + 4);
                C_MODE(c) = 2;
                break;
            }
            if ((e & 64) == 0) {
                C_NEED(c) = e;
                C_TREE(c) = t + *(u32 *)PS2_PTR(t + 4) * 8;
                break;
            }
            if (e & 32) {
                C_MODE(c) = 7;
                break;
            }
            C_MODE(c) = 9;
            MSG(z) = PS2_ADDR(av1_g_004111c8);
            r = -3;
            OUT_ERR();
        case 2:
            j = C_GET(c);
            FILL(j);
            C_LEN(c) += b & MASK(j);
            DROP(j);
            C_NEED(c) = C_DBITS(c);
            C_TREE(c) = C_DTREE(c);
            C_MODE(c) = 3;
            /* fall through */
        case 3:
            j = C_NEED(c);
            FILL(j);
            t = C_TREE(c) + (b & MASK(j)) * 8;
            DROP(*(u8 *)PS2_PTR(t + 1));
            e = *(u8 *)PS2_PTR(t);
            if (e & 16) {
                C_GET(c) = e & 15;
                C_DIST(c) = *(u32 *)PS2_PTR(t + 4);
                C_MODE(c) = 4;
                break;
            }
            if ((e & 64) == 0) {
                C_NEED(c) = e;
                C_TREE(c) = t + *(u32 *)PS2_PTR(t + 4) * 8;
                break;
            }
            C_MODE(c) = 9;
            MSG(z) = PS2_ADDR(av1_g_004111e8);
            r = -3;
            OUT_ERR();
        case 4:
            j = C_GET(c);
            FILL(j);
            C_DIST(c) += b & MASK(j);
            DROP(j);
            C_MODE(c) = 5;
            /* fall through */
        case 5:
            f = q - C_DIST(c);
            while (f < WINDOW(s)) {
                f += END(s) - WINDOW(s);
            }
            while (C_LEN(c)) {
                ROOM();
                PUT_BYTE(*(u8 *)PS2_PTR(f++));
                if (f == END(s)) {
                    f = WINDOW(s);
                }
                C_LEN(c)--;
            }
            C_MODE(c) = 0;
            break;
        case 6:
            ROOM();
            PUT_BYTE(C_LIT(c));
            C_MODE(c) = 0;
            break;
        case 7:
            if (k > 7) {
                k -= 8;
                n++;
                p--;
            }
            FLUSH_OUT();
            if (READ(s) != WRITE(s)) {
                OUT_ERR();
            }
            C_MODE(c) = 8;
            /* fall through */
        case 8:
            r = 1;
            OUT_ERR();
        case 9:
            r = -3;
            OUT_ERR();
        default:
            r = -2;
            OUT_ERR();
        }
    }
}
