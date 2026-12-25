#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004374b0[];
extern u8 *av1_fn_0028e020(u8 *table, u32 idx);

struct S_002541a0 {
    u8 pad[0x38];
    s32 p38; /* u8 * */
    s32 p3c; /* u8 * */
};

struct Hdr_002541a0 {
    u16 count;
} __attribute__((packed));

u8 *func_002541A0(u32 a0, s32 a1) {
    struct S_002541a0 *g = (struct S_002541a0 *)av1_g_004374b0;
    u8 *base = (u8 *)PS2_PTR(g->p38);
    if (base == 0) {
        return 0;
    }
    {
        u8 *tbl = base;
        if ((a0 & 0xFF000000U) != 0) {
            tbl = (u8 *)PS2_PTR(g->p3c);
        }
        a0 &= 0x00FFFFFFU;
        if ((s32)a0 < (s32)((struct Hdr_002541a0 *)tbl)->count) {
            u8 *entry = av1_fn_0028e020(tbl, a0);
            if (a1 < (s32)entry[4]) {
                s32 off = a1 * 0x28 + 6;
                return entry + off;
            }
        }
    }
    return 0;
}
