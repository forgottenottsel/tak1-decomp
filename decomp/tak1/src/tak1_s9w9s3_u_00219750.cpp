#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 av1_s9w9s3_fn_003811d0(const char *s1, const char *s2);

struct av1_s9w9s3_219750_entry {
    const char *name;
    s32 f4;
    s32 f8;
};

struct av1_s9w9s3_219750_tbl {
    u8 pad0[0x10];
    s32 count;
    u8 pad14[4];
    struct av1_s9w9s3_219750_entry *entries;
};

u8 * av1_s9w9s3_00219750(u8 *arg0, const char *arg1) {
    s32 low;
    s32 high;
    s32 mid;
    s32 cmp;

    low = 0;
    high = ((struct av1_s9w9s3_219750_tbl *)arg0)->count - 1;
    while (low <= high) {
        mid = (low + high) >> 1;
        cmp = av1_s9w9s3_fn_003811d0(arg1, ((struct av1_s9w9s3_219750_tbl *)arg0)->entries[mid].name);
        if (cmp == 0) {
            return (u8 *)&((struct av1_s9w9s3_219750_tbl *)arg0)->entries[mid];
        } else if (cmp < 0) {
            high = mid - 1;
        } else if (cmp > 0) {
            low = mid + 1;
        }
    }
    return (u8 *)0;
}
#ifdef __cplusplus
}
#endif
