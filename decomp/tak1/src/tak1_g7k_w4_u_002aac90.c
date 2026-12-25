#include "ps2_types.h"

extern u8 av1_g_00440d10[];
extern s32 *av1_fn_0028e020(s32 a0, s32 a1);
extern void av1_fn_002a4560(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1,
                            f32 f12, f32 f13, f32 f14, f32 f15, f32 f16,
                            s32 t2, s32 t3, s32 s0, s32 s1, s32 s2, s32 s3);

struct Table {
    u8 pad[0x80];
    s32 entries[16];
};

struct Item {
    s32 id;
    f32 start;
    f32 dur;
    u8 count;
    u8 flags;
    u8 pad[2];
};

s32 func_002AAC90(u8 *a0) {
    struct Table *tbl = (struct Table *)av1_g_00440d10;
    s32 *hdr = av1_fn_0028e020(tbl->entries[*(s32 *)(a0 + 4)], *(s32 *)(a0 + 8));
    s32 i = 0;
    struct Item *p = (struct Item *)(hdr + 1);
    for (i = 0; i < *hdr; i++) {
        f32 step = p->dur / (f32)p->count;
        f32 t = p->start;
        if (p->count != 0) {
            u32 j = p->count;
            do {
                if ((p->flags & 2) == 0) {
                    av1_fn_002a4560(
                        *(s32 *)(a0 + 0x04), *(s32 *)(a0 + 0x20),
                        *(s32 *)(a0 + 0x40), *(s32 *)(a0 + 0x48),
                        *(s32 *)(a0 + 0x60), *(s32 *)(a0 + 0x78),
                        *(f32 *)(a0 + 0x64), *(f32 *)(a0 + 0x68),
                        *(f32 *)(a0 + 0x70), *(f32 *)(a0 + 0x74), t,
                        p->id, *(s32 *)(a0 + 0x6c),
                        *(s32 *)(a0 + 0x7c), *(s32 *)(a0 + 0x80),
                        *(s32 *)(a0 + 0x84), *(s32 *)(a0 + 0x88));
                    t += step;
                }
                j--;
            } while (j != 0);
        }
        p++;
    }
    return 1;
}
