/* Derived from zlib (inflate_blocks), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004111a0[];
extern s32 av1_fn_002cb878(void *, void *, void *, void *, u8 *);
extern u32 av1_fn_002c9b68(u32, u32, u32, u32, u8 *);
extern u8 av1_g_00411120[];
extern u8 av1_g_00411138[];
extern s32 av1_fn_002cb8a8(u8 *, u8 *, s32);
extern void av1_fn_00380c84(u32, u32, u32);
extern u8 av1_g_00411158[];
extern u8 av1_g_00411cd8[];
extern s32 av1_fn_002cb588(u32, void *, void *, u32, u8 *);
extern u8 av1_g_003e6f38[];
extern u8 av1_g_00411180[];
extern u32 av1_fn_002cb688(u32, u32, u32, void *, void *, void *, void *, u32, u8 *);
extern s32 av1_fn_002c9be0(u8 *, u8 *, s32);
extern void av1_fn_002ca3e0(u32, u8 *);

/* inflate_blocks_state fields */
#define MODE(s) (*(u32 *)((s) + 0x00))
#define LEFT(s) (*(u32 *)((s) + 0x04))
#define TABLE(s) (*(u32 *)((s) + 0x04))
#define CODES(s) (*(u32 *)((s) + 0x04))
#define INDEX(s) (*(u32 *)((s) + 0x08))
#define BLENS(s) (*(u32 *)((s) + 0x0c))
#define BB(s) (*(u32 *)((s) + 0x10))
#define TB(s) (*(u32 *)((s) + 0x14))
#define LAST(s) (*(u32 *)((s) + 0x18))
#define BITK(s) (*(u32 *)((s) + 0x1c))
#define BITB(s) (*(u32 *)((s) + 0x20))
#define HUFTS(s) (*(u32 *)((s) + 0x24))
#define WINDOW(s) (*(u32 *)((s) + 0x28))
#define END(s) (*(u32 *)((s) + 0x2c))
#define READ(s) (*(u32 *)((s) + 0x30))
#define WRITE(s) (*(u32 *)((s) + 0x34))
/* z_stream fields */
#define NEXT_IN(z) (*(u32 *)((z) + 0x00))
#define AVAIL_IN(z) (*(u32 *)((z) + 0x04))
#define TOTAL_IN(z) (*(u32 *)((z) + 0x08))
#define MSG(z) (*(u32 *)((z) + 0x18))
#define ZALLOC(z, n, sz) \
    PS2_CALLFN(u32, (u32, u32, u32), *(u32 *)((z) + 0x20))(*(u32 *)((z) + 0x28), (n), (sz))
#define ZFREE(z, a) PS2_CALLFN(void, (u32, u32), *(u32 *)((z) + 0x24))(*(u32 *)((z) + 0x28), (a))

#define MASK(i) (((u32 *)av1_g_003e6f38)[i])
#define ORDER(i) (((u32 *)av1_g_00411cd8)[i])

#define SAVE_STATE() \
    { \
        BITB(s) = b; \
        BITK(s) = k; \
        AVAIL_IN(z) = n; \
        TOTAL_IN(z) += p - NEXT_IN(z); \
        NEXT_IN(z) = p; \
        WRITE(s) = q; \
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

s32 func_002C8F88(u8 *s, u8 *z, s32 r) {
    u32 t;
    u32 b;
    u32 k;
    u32 p;
    u32 n;
    u32 q;
    u32 m;

    p = NEXT_IN(z);
    n = AVAIL_IN(z);
    b = BITB(s);
    k = BITK(s);
    q = WRITE(s);
    m = WAVAIL();

    for (;;) {
        switch (MODE(s)) {
        case 0:
            FILL(3);
            t = b & 7;
            LAST(s) = t & 1;
            switch (t >> 1) {
            case 0:
                DROP(3);
                t = k & 7;
                DROP(t);
                MODE(s) = 1;
                break;
            case 1: {
                u32 bl;
                u32 bd;
                u32 tl;
                u32 td;
                av1_fn_002cb878(&bl, &bd, &tl, &td, z);
                CODES(s) = av1_fn_002c9b68(bl, bd, tl, td, z);
                if (CODES(s) == 0) {
                    r = -4;
                    OUT_ERR();
                }
            }
                DROP(3);
                MODE(s) = 6;
                break;
            case 2:
                DROP(3);
                MODE(s) = 3;
                break;
            case 3:
                DROP(3);
                MODE(s) = 9;
                MSG(z) = PS2_ADDR(av1_g_00411120);
                r = -3;
                OUT_ERR();
            }
            break;
        case 1:
            FILL(32);
            if (((~b) >> 16 & 0xffff) != (b & 0xffff)) {
                MODE(s) = 9;
                MSG(z) = PS2_ADDR(av1_g_00411138);
                r = -3;
                OUT_ERR();
            }
            LEFT(s) = b & 0xffff;
            b = k = 0;
            MODE(s) = LEFT(s) ? 2 : (LAST(s) ? 7 : 0);
            break;
        case 2:
            if (n == 0) {
                OUT_ERR();
            }
            if (m == 0) {
                if (q == END(s) && READ(s) != WINDOW(s)) {
                    q = WINDOW(s);
                    m = WAVAIL();
                }
                if (m == 0) {
                    WRITE(s) = q;
                    r = av1_fn_002cb8a8(s, z, r);
                    q = WRITE(s);
                    m = WAVAIL();
                    if (q == END(s) && READ(s) != WINDOW(s)) {
                        q = WINDOW(s);
                        m = WAVAIL();
                    }
                    if (m == 0) {
                        OUT_ERR();
                    }
                }
            }
            r = 0;
            t = LEFT(s);
            if (t > n) {
                t = n;
            }
            if (t > m) {
                t = m;
            }
            av1_fn_00380c84(q, p, t);
            p += t;
            n -= t;
            q += t;
            m -= t;
            if ((LEFT(s) -= t) != 0) {
                break;
            }
            MODE(s) = LAST(s) ? 7 : 0;
            break;
        case 3:
            FILL(14);
            TABLE(s) = t = b & 0x3fff;
            if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29) {
                MODE(s) = 9;
                MSG(z) = PS2_ADDR(av1_g_00411158);
                r = -3;
                OUT_ERR();
            }
            t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
            if ((BLENS(s) = ZALLOC(z, t, 4)) == 0) {
                r = -4;
                OUT_ERR();
            }
            DROP(14);
            INDEX(s) = 0;
            MODE(s) = 4;
            /* fall through */
        case 4:
            while (INDEX(s) < 4 + (TABLE(s) >> 10)) {
                FILL(3);
                *(u32 *)PS2_PTR(BLENS(s) + ORDER(INDEX(s)++) * 4) = b & 7;
                DROP(3);
            }
            while (INDEX(s) < 19) {
                *(u32 *)PS2_PTR(BLENS(s) + ORDER(INDEX(s)++) * 4) = 0;
            }
            BB(s) = 7;
            t = av1_fn_002cb588(BLENS(s), &BB(s), &TB(s), HUFTS(s), z);
            if (t != 0) {
                r = t;
                if (r == -3) {
                    ZFREE(z, BLENS(s));
                    MODE(s) = 9;
                }
                OUT_ERR();
            }
            INDEX(s) = 0;
            MODE(s) = 5;
            /* fall through */
        case 5:
            while (t = TABLE(s), INDEX(s) < 258 + (t & 0x1f) + ((t >> 5) & 0x1f)) {
                u32 h;
                u32 i;
                u32 j;
                u32 c;
                t = BB(s);
                FILL(t);
                h = TB(s) + (b & MASK(t)) * 8;
                t = *(u8 *)PS2_PTR(h + 1);
                c = *(u32 *)PS2_PTR(h + 4);
                if (c < 16) {
                    DROP(t);
                    *(u32 *)PS2_PTR(BLENS(s) + INDEX(s)++ * 4) = c;
                } else {
                    i = c == 18 ? 7 : c - 14;
                    j = c == 18 ? 11 : 3;
                    FILL(t + i);
                    DROP(t);
                    j += b & MASK(i);
                    DROP(i);
                    i = INDEX(s);
                    t = TABLE(s);
                    if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) || (c == 16 && i < 1)) {
                        ZFREE(z, BLENS(s));
                        MODE(s) = 9;
                        MSG(z) = PS2_ADDR(av1_g_00411180);
                        r = -3;
                        OUT_ERR();
                    }
                    c = c == 16 ? *(u32 *)PS2_PTR(BLENS(s) + (i - 1) * 4) : 0;
                    do {
                        *(u32 *)PS2_PTR(BLENS(s) + i++ * 4) = c;
                    } while (--j);
                    INDEX(s) = i;
                }
            }
            TB(s) = 0;
            {
                u32 bl;
                u32 bd;
                u32 tl;
                u32 td;
                u32 c;
                t = TABLE(s);
                bl = 9;
                bd = 6;
                t = av1_fn_002cb688(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f), BLENS(s), &bl, &bd, &tl, &td, HUFTS(s), z);
                if (t != 0) {
                    if (t == 0xfffffffdU) {
                        ZFREE(z, BLENS(s));
                        MODE(s) = 9;
                    }
                    r = t;
                    OUT_ERR();
                }
                if ((c = av1_fn_002c9b68(bl, bd, tl, td, z)) == 0) {
                    r = -4;
                    OUT_ERR();
                }
                CODES(s) = c;
                ZFREE(z, BLENS(s));
            }
            MODE(s) = 6;
            /* fall through */
        case 6:
            SAVE_STATE();
            if ((r = av1_fn_002c9be0(s, z, r)) != 1) {
                return av1_fn_002cb8a8(s, z, r);
            }
            r = 0;
            av1_fn_002ca3e0(CODES(s), z);
            p = NEXT_IN(z);
            n = AVAIL_IN(z);
            b = BITB(s);
            k = BITK(s);
            q = WRITE(s);
            m = WAVAIL();
            if (!LAST(s)) {
                MODE(s) = 0;
                break;
            }
            MODE(s) = 7;
            /* fall through */
        case 7:
            WRITE(s) = q;
            r = av1_fn_002cb8a8(s, z, r);
            q = WRITE(s);
            m = WAVAIL();
            if (READ(s) != WRITE(s)) {
                OUT_ERR();
            }
            MODE(s) = 8;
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
