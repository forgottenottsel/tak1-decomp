#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct S2B8A20 {
    u8 pad[0xf0];
    s32 items[1]; /* u8 * */
};

void func_002B8A20(struct S2B8A20 *a0, s32 a1, struct S2B8A20 *a2, s32 a3) {
    u8 *p1 = (u8 *)PS2_PTR(a0->items[a1]);
    u8 *p2 = (u8 *)PS2_PTR(a2->items[a3]);
    u32 i;
    for (i = 0; i < *(u32 *)(*(u8 **)(p1 + 0x1c) + 0x14); i++) {
        u32 j;
        for (j = 0; j < *(u32 *)(*(u8 **)(p2 + 0x1c) + 0x14); j++) {
            if (*(s32 *)(*(u8 **)(*(u8 **)(p2 + 0x1c) + 0x28) + j * 0x14) ==
                *(s32 *)(*(u8 **)(*(u8 **)(p1 + 0x1c) + 0x28) + i * 0x14)) {
                *(f32 *)(*(u8 **)(p1 + 0x28) + i * 4) =
                    *(f32 *)(*(u8 **)(p2 + 0x28) + j * 4);
                break;
            }
        }
    }
}
