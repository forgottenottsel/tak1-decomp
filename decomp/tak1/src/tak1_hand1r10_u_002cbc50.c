/* Derived from zlib (gen_bitlen), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* deflate_state, only the fields used here */
typedef struct {
    u8 pad0[0xb34];
    u16 bl_count[16];
    s32 heap[573];
    s32 heap_len;
    s32 heap_max;
    u8 depth[573];
    u8 pad1[0x13];
    u32 opt_len;
    u32 static_len;
} DS_002CBC50;
#define BL_COUNT(s) ((s)->bl_count)
#define HEAP(s) ((s)->heap)
#define HEAP_MAX(s) ((s)->heap_max)
#define OPT_LEN(s) ((s)->opt_len)
#define STATIC_LEN(s) ((s)->static_len)
/* ct_data: Freq/Code at +0, Dad/Len at +2 */
#define FREQ(t, n) ((t)[(n) * 2])
#define LEN(t, n) ((t)[(n) * 2 + 1])

void func_002CBC50(DS_002CBC50 *s, u8 *desc) {
    u16 *tree = (u16 *)PS2_PTR(*(u32 *)(desc + 0x0));
    s32 max_code = *(s32 *)(desc + 0x4);
    u8 *sd = (u8 *)PS2_PTR(*(u32 *)(desc + 0x8));
    u16 *stree = (u16 *)PS2_PTR(*(u32 *)(sd + 0x0));
    s32 *extra = (s32 *)PS2_PTR(*(u32 *)(sd + 0x4));
    s32 base = *(s32 *)(sd + 0x8);
    s32 max_length = *(s32 *)(sd + 0x10);
    s32 h;
    s32 n;
    s32 m;
    s32 bits;
    s32 xbits;
    u16 f;
    s32 overflow = 0;

    for (bits = 0; bits <= 15; bits++) {
        BL_COUNT(s)[bits] = 0;
    }
    LEN(tree, HEAP(s)[HEAP_MAX(s)]) = 0;

    for (h = HEAP_MAX(s) + 1; h < 573; h++) {
        n = HEAP(s)[h];
        bits = LEN(tree, LEN(tree, n)) + 1;
        if (bits > max_length) {
            bits = max_length, overflow++;
        }
        LEN(tree, n) = (u16)bits;
        if (n > max_code) {
            continue;
        }
        BL_COUNT(s)[bits]++;
        xbits = 0;
        if (n >= base) {
            xbits = extra[n - base];
        }
        f = FREQ(tree, n);
        OPT_LEN(s) += (u32)f * (bits + xbits);
        if (stree) {
            STATIC_LEN(s) += (u32)f * (LEN(stree, n) + xbits);
        }
    }
    if (overflow == 0) {
        return;
    }
    do {
        bits = max_length - 1;
        while (BL_COUNT(s)[bits] == 0) {
            bits--;
        }
        BL_COUNT(s)[bits]--;
        BL_COUNT(s)[bits + 1] += 2;
        BL_COUNT(s)[max_length]--;
        overflow -= 2;
    } while (overflow > 0);

    for (bits = max_length; bits != 0; bits--) {
        n = BL_COUNT(s)[bits];
        while (n != 0) {
            m = HEAP(s)[--h];
            if (m > max_code) {
                continue;
            }
            if (LEN(tree, m) != (u32)bits) {
                OPT_LEN(s) += ((s32)bits - (s32)LEN(tree, m)) * (s32)FREQ(tree, m);
                LEN(tree, m) = (u16)bits;
            }
            n--;
        }
    }
}
