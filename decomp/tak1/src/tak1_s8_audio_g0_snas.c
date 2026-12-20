#include "ps2_types.h"

#if !defined(__mips__)
#include <string.h>
static inline s32 av1_s8as_rd_s32_ag0_tmp(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
#endif

/* 0x00343b08 (56 B): check +0x114 != 0 && +0x50 != 0.0f */
s32 av1_s8as_00343b08(const u8 *self)
{
#if defined(__mips__)
    if (self[0x114] == 0) {
        return 0;
    }
    if (*(const f32 *)(self + 0x50) == 0.0f) {
        return 0;
    }
    return 1;
#else
    return self != NULL && self[0x114] != 0 && av1_s8as_rd_s32_ag0_tmp(self, 0x50) != 0;
#endif
}
