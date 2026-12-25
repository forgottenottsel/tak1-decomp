#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u8 av1_g_0045ed90[];

#define WORDS ((const u32 *)av1_g_0045ed90)

static __inline__ s64 is_set(s64 word, s32 bit) { return (word >> bit) & 1; }

/* The highest bit that is set in a map of 512 words, or -1 for none. */
u32 func_00255310(void) {
    s32 i, bit;
    for (i = 511; i >= 0; i--) {
        if (WORDS[i]) {
            for (bit = 31; bit >= 0; bit--) {
                if (is_set(WORDS[i], bit)) return i * 32 + bit;
            }
        }
    }
    return 0xffffffffU;
}
