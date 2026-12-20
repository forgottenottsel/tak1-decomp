#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040d0b8[];
extern void av1_fn_001c39d0(void *a0, s32 a1);

struct Sub_001C3970 {
    u32 flags;
    s32 f04;
    s32 f08;
};

struct Obj_001C3970 {
    u8 pad000[0x264];
    struct Sub_001C3970 arr[14];
    u8 pad30c[0x24];
    s32 f330;
    s32 cur;
    u8 pad338[0x10];
    u8 f348;
};

void func_001C3970(struct Obj_001C3970 *a0, s32 a1) {
    if ((((const struct Sub_001C3970 *)av1_g_0040d0b8)[a1].flags & 0x2000) && a0->arr[a1].flags != 0) {
        a0->cur = a1;
        a0->f330 = 0;
        a0->f348 = 0;
        av1_fn_001c39d0(a0, a1);
    }
}
