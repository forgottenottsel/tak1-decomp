/* Derived from zlib (pqdownheap), reconstructed from the retail binary.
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
} DS_002CBB28;

/* ct_data: Freq/Code at +0, Dad/Len at +2 */
typedef struct {
    u16 fc;
    u16 dl;
} CT_002CBB28;
#define FREQ(t, n) ((t)[n].fc)
#define LEN(t, n) ((t)[n].dl)
#define DAD(t, n) ((t)[n].dl)

#define smaller(tree, n, m, depth) \
    (FREQ(tree, n) < FREQ(tree, m) || (FREQ(tree, n) == FREQ(tree, m) && depth[n] <= depth[m]))

void func_002CBB28(DS_002CBB28 *s, CT_002CBB28 *tree, s32 k) {
    s32 v = s->heap[k];
    s32 j = k << 1;

    while (j <= s->heap_len) {
        if (j < s->heap_len && smaller(tree, s->heap[j + 1], s->heap[j], s->depth)) {
            j++;
        }
        if (smaller(tree, v, s->heap[j], s->depth)) {
            break;
        }
        s->heap[k] = s->heap[j];
        k = j;
        j <<= 1;
    }
    s->heap[k] = v;
}
