#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_001982D8(void *a0, ps2_u128 a1);
extern void func_0032B8E0(u8 *a0, u8 *a1);
extern u32 g_0042C860;
extern u32 g_0042C864;

void func_001987B8(void *a0, u8 *a1) {
    u8 *self = (u8 *)a0;

    func_0032B8E0(self, a1);
    if ((*(u32 *)a1 & g_0042C864) == g_0042C860) {
        s32 i;
        *(u8 **)(self + 0x4a4) = a1;
        *(s32 *)(self + 0x4a8) = 0;
        *(u64 *)(self + 0x830) = (*(u64 *)(self + 0x830) & 0xfffffffeffffffffULL) | 0x100000000ULL;
        func_001982D8(self, PS2_LQ(a1 + 0x40));

        for (i = 0; i < 2; i++) {
            f32 *p = (f32 *)(self + i * 0xa0 + 0x558);
            s32 j;
            for (j = 0; j < 2; j++) {
                if (p[2] > p[-6]) {
                    p[-4] = 0.25f;
                } else {
                    p[-4] = -0.25f;
                }
                if (p[4] > p[-2]) {
                    p[0] = 2.5f;
                } else {
                    p[0] = -2.5f;
                }
                p++;
            }
        }
    }
}
