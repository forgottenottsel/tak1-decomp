#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern void func_001982D8(u8 *a0, ps2_u128 a1);
extern void func_001981B8(u8 *a0, ps2_u128 a1);

void func_00198A60(u8 *a0) {
    u64 f = (u64)(*(u32 *)(a0 + 0x834));
    if (((u8)f) & 1) {
        s32 i;
        u8 *p;
        for (i = 0; i < 2; i++) {
            s32 j;
            f32 *fp = (f32 *)(a0 + i * 0xa0 + 0x588);
            for (j = 1; j >= 0; j--) {
                fp[-6] = fp[-18];
                fp[-4] = fp[-16];
                fp[-2] = fp[-14];
                fp[0] = fp[-12];
                fp++;
            }
        }
        *(f32 *)(a0 + 0x638) = *(f32 *)(a0 + 0x630);
        *(f32 *)(a0 + 0x63c) = *(f32 *)(a0 + 0x634);
        p = *(u8 **)(a0 + 0x4a4);
        if (p != 0) {
            func_001982D8(a0, *(ps2_u128 *)(p + 0x40));
        } else {
            p = *(u8 **)(a0 + 0x4a8);
            if (p != 0) {
                func_001981B8(a0, *(ps2_u128 *)(p + 0x40));
            }
        }
    }
}
