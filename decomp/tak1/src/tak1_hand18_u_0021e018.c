#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Region {
    s32 next;      /* 0x0 */
    u32 size;      /* 0x4 */
    s32 pad8;
    u32 start;     /* 0xc */
} Region;

typedef struct {
    s32 region;
    u32 size;
} Best;

/* The largest region that starts at or after the given address. */
s32 func_0021E018(const Region *region, u32 address) {
    Best best = {0, 0};
    for (; region != 0; region = (const Region *)PS2_PTR(region->next)) {
        if (region->start >= address && region->size > best.size) {
            best.region = PS2_ADDR(region);
            best.size = region->size;
        }
    }
    return best.region;
}
