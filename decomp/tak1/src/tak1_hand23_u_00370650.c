/* Movie library: where the three parts of a picture go. */
#include "ps2_types.h"

#define BLOCK_PIXELS 512
#define BLOCK_BYTES 0x180
#define PICTURE_BYTES(width, height) ((width) * (height) / BLOCK_PIXELS * BLOCK_BYTES)

/* The address that reads and writes the same memory without the cache. */
static __inline__ s32 uncached(s32 address) { return (address & 0x0fffffff) | 0x20000000; }

/* Gives the uncached addresses of the brightness and the two colour planes: of the picture, again for its first
   field, and for the second field, which starts one picture further on. */
void func_00370650(s32 *luma, s32 *blue, s32 *red, s32 *luma_first, s32 *blue_first, s32 *red_first, s32 *luma_second,
                   s32 *blue_second, s32 *red_second, s32 luma_base, s32 blue_base, s32 red_base, s32 width, s32 height) {
    *luma = uncached(luma_base);
    *blue = uncached(blue_base);
    *red = uncached(red_base);
    *luma_first = uncached(luma_base);
    *blue_first = uncached(blue_base);
    *red_first = uncached(red_base);
    *luma_second = uncached(luma_base + PICTURE_BYTES(width, height));
    *blue_second = uncached(blue_base + PICTURE_BYTES(width, height));
    *red_second = uncached(red_base + PICTURE_BYTES(width, height));
}
