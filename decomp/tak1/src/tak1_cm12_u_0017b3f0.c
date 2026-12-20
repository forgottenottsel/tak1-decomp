#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern u8 av1_g_004240d8[];
extern u8 av1_arr_0042c820[8];
extern u32 av1_g_0042c820;
extern void av1_fn_00288230(s32 a0, ps2_u128 a1, s32 a2);
extern void av1_fn_002a2f48(s32, s32, f32, s32, s32, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 av1_fn_002be098(void);
extern void av1_fn_002dc8b8(s32 self, f32 dt);

void func_0017B3F0(void) {
    s32 xf = av1_fn_002be098() != 0;
    s32 n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x14);
    s32 o;
    u32 *tbl;
    for (; n != 0;) {
        tbl = (u32 *)av1_arr_0042c820;
        o = *(s32 *)PS2_PTR(n);
        if (o != 0 && (*(u32 *)PS2_PTR(o) & tbl[1]) == av1_g_0042c820) {
            switch (*(s32 *)PS2_PTR(o + 0x268)) {
            case 0xe:
            case 0x10:
            case 0x6a:
                av1_fn_002dc8b8(o, 0.0f);
                break;
            case 6:
                if (xf) {
                    av1_fn_002a2f48(PS2_ADDR(av1_g_004240d8), o + 0x40, 0.0f, 0, 0, 0, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
                    av1_fn_00288230(PS2_ADDR(av1_g_004240d8), PS2_LQ(PS2_PTR(o + 0x40)), 0);
                }
                av1_fn_002dc8b8(o, 0.0f);
                break;
            }
        }
        {
            s32 g = av1_g_0042ad84;
            if (n) n = *(s32 *)PS2_PTR(n + 0x14);
            else n = *(s32 *)PS2_PTR(g + 0x14);
        }
    }
}
