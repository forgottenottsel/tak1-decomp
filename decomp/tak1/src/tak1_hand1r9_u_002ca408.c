/* Derived from zlib (inflate_fast), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003e6f38[];
extern u8 av1_g_004111c8[];
extern u8 av1_g_004111e8[];

/* inflate_blocks_state fields */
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
/* inflate_huft: u8 exop, u8 bits, u32 base at +4 */
#define H_EXOP(h) (*(u8 *)PS2_PTR(h))
#define H_BITS(h) (*(u8 *)PS2_PTR((h) + 1))
#define H_BASE(h) (*(u32 *)PS2_PTR((h) + 4))

#define MASK(i) (((u32 *)av1_g_003e6f38)[i])

#define PEEK(j) \
    { \
        while (k < (j)) { \
            n--; \
            b |= (u32) * (u8 *)PS2_PTR(p++) << k; \
            k += 8; \
        } \
    }
#define DROP(j) \
    { \
        b >>= (j); \
        k -= (j); \
    }
#define GIVE_BACK() \
    { \
        c = AVAIL_IN(z) - n; \
        c = (k >> 3) < c ? k >> 3 : c; \
        n += c; \
        p -= c; \
        k -= c << 3; \
    }
#define SAVE_STATE() \
    { \
        BITB(s) = b; \
        BITK(s) = k; \
        AVAIL_IN(z) = n; \
        TOTAL_IN(z) += p - NEXT_IN(z); \
        NEXT_IN(z) = p; \
        WRITE(s) = q; \
    }
#define COPY_BYTE() \
    { \
        *(u8 *)PS2_PTR(q++) = *(u8 *)PS2_PTR(r++); \
    }

s32 func_002CA408(u32 bl, u32 bd, u32 tl, u32 td, u8 *s, u8 *z) {
    u32 t;
    u32 e;
    u32 b;
    u32 k;
    u32 p;
    u32 n;
    u32 q;
    u32 m;
    u32 ml;
    u32 md;
    u32 c;
    u32 d;
    u32 r;

    p = NEXT_IN(z);
    n = AVAIL_IN(z);
    b = BITB(s);
    k = BITK(s);
    q = WRITE(s);
    m = q < READ(s) ? READ(s) - q - 1 : END(s) - q;

    ml = MASK(bl);
    md = MASK(bd);

    do {
        PEEK(20);
        if ((e = H_EXOP(t = tl + (b & ml) * 8)) == 0) {
            DROP(H_BITS(t));
            *(u8 *)PS2_PTR(q++) = (u8)H_BASE(t);
            m--;
            continue;
        }
        do {
            DROP(H_BITS(t));
            if (e & 16) {
                e &= 15;
                c = H_BASE(t) + (b & MASK(e));
                DROP(e);
                PEEK(15);
                e = H_EXOP(t = td + (b & md) * 8);
                do {
                    DROP(H_BITS(t));
                    if (e & 16) {
                        e &= 15;
                        PEEK(e);
                        d = H_BASE(t) + (b & MASK(e));
                        DROP(e);
                        m -= c;
                        r = q - d;
                        if (r < WINDOW(s)) {
                            do {
                                r += END(s) - WINDOW(s);
                            } while (r < WINDOW(s));
                            e = END(s) - r;
                            if (c > e) {
                                c -= e;
                                do {
                                    COPY_BYTE();
                                } while (--e);
                                r = WINDOW(s);
                                do {
                                    COPY_BYTE();
                                } while (--c);
                            } else {
                                COPY_BYTE();
                                c--;
                                COPY_BYTE();
                                c--;
                                do {
                                    COPY_BYTE();
                                } while (--c);
                            }
                        } else {
                            COPY_BYTE();
                            c--;
                            COPY_BYTE();
                            c--;
                            do {
                                COPY_BYTE();
                            } while (--c);
                        }
                        break;
                    } else if ((e & 64) == 0) {
                        t += H_BASE(t) * 8;
                        e = H_EXOP(t += (b & MASK(e)) * 8);
                    } else {
                        MSG(z) = PS2_ADDR(av1_g_004111e8);
                        GIVE_BACK();
                        SAVE_STATE();
                        return -3;
                    }
                } while (1);
                break;
            }
            if ((e & 64) == 0) {
                t += H_BASE(t) * 8;
                if ((e = H_EXOP(t += (b & MASK(e)) * 8)) == 0) {
                    DROP(H_BITS(t));
                    *(u8 *)PS2_PTR(q++) = (u8)H_BASE(t);
                    m--;
                    break;
                }
            } else if (e & 32) {
                GIVE_BACK();
                SAVE_STATE();
                return 1;
            } else {
                MSG(z) = PS2_ADDR(av1_g_004111c8);
                GIVE_BACK();
                SAVE_STATE();
                return -3;
            }
        } while (1);
    } while (m >= 258 && n >= 10);

    GIVE_BACK();
    SAVE_STATE();
    return 0;
}
