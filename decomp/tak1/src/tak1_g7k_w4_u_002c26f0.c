#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c2848(u8 *a0);
extern void av1_fn_002c1858(u8 *a0, f32 f0);
extern void av1_fn_002c1998(u8 *obj_p, u16 val);

typedef struct {
    u32 count;
    u32 unk4;
    u32 unk8;
    s32 items; /* u8 * */
} Pool2C26F0;

s32 func_002C26F0(Pool2C26F0 *a0, s32 a1, s32 a2, s32 a3, s32 t0, u8 *t1, u8 **t2) {
    u32 i;

    if (a0 == 0) {
        return 0;
    }
    for (i = 0; i < a0->count; i++) {
        if (av1_fn_002c2848(((u8 *)PS2_PTR(a0->items)) + i * 0x1c) != 0) {
            *(s32 *)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x00) = a3;
            *(s32 *)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x08) = a1;
            *(s32 *)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x0c) = a2;
            *(s32 *)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x10) = t0;
            *(u8 **)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x14) = t1;
            *(u8 ***)(((u8 *)PS2_PTR(a0->items)) + i * 0x1c + 0x18) = t2;
            *t2 = ((u8 *)PS2_PTR(a0->items)) + i * 0x1c;
            if (t1 != 0) {
                av1_fn_002c1858(t1, 1.0f);
                if ((*(u32 *)(t1 + 8) & 0x20) == 0) {
                    av1_fn_002c1998(t1, 2);
                    *(u32 *)(t1 + 8) |= 8;
                    *(u32 *)(t1 + 0x10) = *(u32 *)(t1 + 0xc);
                }
            }
            return 1;
        }
    }
    return 0;
}
