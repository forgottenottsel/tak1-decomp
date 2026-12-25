#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const s8 *s1, const s8 *s2);
extern s32 av1_gp_00421628;
extern u8 av1_g_003fb2f8[8];
extern u8 av1_g_003fb310[8];
extern u8 av1_g_004254f8[];
extern u8 av1_g_004442a8[];
extern void av1_fn_00123920(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00288230(u8 *a0, ps2_u128 a1, u8 *a2);
extern void av1_fn_00288480(u8 *obj);
extern void av1_fn_002c3848(u8 *list, u8 *node);

void func_001A2B38(u8 *self, s32 msg, s32 a2, u8 *sender) {
    (void)a2;
    if (msg == 0x2003a) {
        u8 *p = *(u8 **)(sender + 0xa4);
        u8 *q = *(u8 **)(p + 0x94);
        if (av1_fn_00385298((const s8 *)(q + 0x20), (const s8 *)av1_g_003fb310) == 0) {
            ps2_u128 v = PS2_LQ(self + 0x40);
            av1_fn_00288230(av1_g_004254f8, v, self + 0x78c);
        }
    }
    if (msg == 0xa003b) {
        u8 *p = *(u8 **)(sender + 0xa4);
        u8 *q = *(u8 **)(p + 0x94);
        if (av1_fn_00385298((const s8 *)(q + 0x20), (const s8 *)av1_g_003fb310) == 0) {
            f32 z;
            ps2_u128 qv;
            f32 y;
            *(f32 *)(self + 0x68c) = *(f32 *)(self + 0x608);
            *(f32 *)(self + 0x608) = 0.0f;
            z = *(f32 *)(self + 0x608);
            if (*(f32 *)(self + 0x604) < z) {
                *(f32 *)(self + 0x604) = z;
            }
            qv = PS2_LQ(self + 0x2c0);
            PS2_MMI_W0_F(y, qv);
            if (y < z) {
                *(f32 *)(self + 0x604) = *(f32 *)(self + 0x60c);
            }
            *(f32 *)(self + 0x5fc) = *(f32 *)(self + 0x5f4);
            if (*(s32 *)(self + 0x78c) != 0) {
                av1_fn_00288480(self + 0x78c);
            }
            av1_fn_002c3848(av1_g_004442a8, self + 0x200);
            av1_fn_00123920(av1_gp_00421628 + 0x104, PS2_ADDR(av1_g_003fb2f8), 1);
        }
    }
}
