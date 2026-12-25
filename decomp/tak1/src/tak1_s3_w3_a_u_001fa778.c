#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001be198(void *a0);
extern s32 av1_fn_001c4338(void *o, s32 i, s32 mask);
extern u8 av1_g_004442a8[];
extern void av1_fn_001521e8(void *a0, void *a1);
extern void av1_fn_001c48a8(void *a0, s32 a1);
extern void av1_fn_002c3920(void *d, u32 a1, void *a2, void *a3, void *t0);

void func_001FA778(void **a0) {
    u8 *base;
    if (av1_fn_001be198(*a0) != 0) {
        u8 *sub;
        u8 *obj;
        s32 mask = 0;
        base = (u8 *)*a0;
        sub = *(u8 **)(base + 0x4498);
        if (sub != 0) {
            mask = *(s32 *)(sub + 0x564);
        }
        obj = *(u8 **)(base + 0x3e48);
        av1_fn_001c4338(obj, *(s32 *)(obj + 0x328), mask);
    } else {
        u8 *arg;
        base = (u8 *)*a0;
        av1_fn_001c48a8(*(void **)(base + 0x3e48), 0);
        av1_fn_001521e8(*(void **)((u8 *)*a0 + 0x4498), *a0);
        arg = *(u8 **)((u8 *)*a0 + 0x4498);
        av1_fn_002c3920(av1_g_004442a8, 0x20007, &arg, *a0, arg != 0 ? arg + 0x200 : 0);
    }
}
