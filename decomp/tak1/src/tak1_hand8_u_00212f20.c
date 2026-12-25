#include "ps2_types.h"

#define RANGE_END 0xffffffffU

typedef struct {
    u32 start; /* RANGE_END closes the table */
    u32 end;
    s32 value;
} Range;

/* Value of the innermost range of `table` (sorted by start) that holds `key`, or 0. */
s32 func_00212F20(u32 key, const Range *table) {
    s32 best = -1;
    s32 i;

    if (table != 0) {
        for (i = 0; table[i].start != RANGE_END; i++) {
            if (key >= table[i].start && key < table[i].end) {
                if (best == -1 || (table[best].end >= table[i].end && table[best].start <= table[i].start)) best = i;
            } else if (best >= 0 && key < table[i].start) {
                break;
            }
        }
        if (best != -1) return table[best].value;
    }
    return 0;
}
