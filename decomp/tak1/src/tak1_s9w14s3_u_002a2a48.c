#include "ps2_types.h"

extern u8 av1_s9w14s3_g_00440d20[];
extern u8 *av1_s9w14s3_fn_002178f0(u8 *a0);
extern void av1_s9w14s3_fn_00217960(u8 *a0, u8 *a1);

struct Av1S196 {
    u8 data[196];
};

u8 *av1_s9w14s3_002a2a48(s32 a0) {
    u8 *p;
    u8 *hdr;
    u16 idx;

    p = av1_s9w14s3_fn_002178f0(av1_s9w14s3_g_00440d20);
    if (p == NULL) {
        return NULL;
    }
    av1_s9w14s3_fn_00217960(av1_s9w14s3_g_00440d20 + 0x40 + a0 * 0x10, p);
    hdr = (u8 *)((size_t)av1_s9w14s3_g_00440d20 - 0x10);
    *(s16 *)(p + 0) = (s16)((struct Av1S196 *)p - *(struct Av1S196 **)(hdr + 0xc));
    idx = *(u16 *)(hdr + 0xfc);
    *(u16 *)(hdr + 0xfc) = (u16)(idx + 1);
    *(u16 *)(p + 2) = idx;
    if (*(s32 *)(p + 0) == 0) {
        idx = *(u16 *)(hdr + 0xfc);
        *(u16 *)(hdr + 0xfc) = (u16)(idx + 1);
        *(u16 *)(p + 2) = idx;
    }
    *(s32 *)(p + 0xc) = 0;
    *(s32 *)(p + 4) = 0;
    return p;
}
