#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_002dcdb8(void *a0, s32 a1);

static __inline__ s32 on(u8 *p)
{
    s32 r = 0;
    if (p != 0) {
        r = p[0xdc] != 0;
    }
    return r;
}

struct Tab1BE638 {
    u8 pad[0xf0];
    s32 slot[16];
};

#define SLOT(s, i) ((u8 *)PS2_PTR(((struct Tab1BE638 *)PS2_PTR(*(s32 *)((s) + 0xa4)))->slot[i]))

void func_001BE638(u8 *self, s32 i)
{
    u8 *a = av1_fn_002dcdb8(self, self[0x42b4]);
    u8 *b = av1_fn_002dcdb8(self, self[0x42b5]);

    if (on(a) == 1 || on(b) == 1) {
        *(s32 *)(SLOT(self, i) + 0x14) = 1;
    } else {
        *(s32 *)(SLOT(self, i) + 0x14) = 0;
    }
}
