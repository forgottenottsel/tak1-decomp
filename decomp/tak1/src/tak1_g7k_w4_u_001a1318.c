#include "ps2_types.h"

extern u8 av1_g_003fe088[];
extern u8 av1_g_003fe150[];
extern u8 av1_g_003fe170[];
extern u8 av1_g_003fe218[];
extern u8 av1_g_0042c960[8];
extern void av1_fn_00199330(u8 *a0, u8 *a1);

struct A2 {
    s32 f0;
    u8 pad[0x20];
};

struct B2 {
    s32 f0;
    u8 pad[0x1c];
};

u8 *func_001A1318(u8 *self) {
    s32 i;
    struct A2 *a;
    struct B2 *b;

    av1_fn_00199330(self, av1_g_0042c960);
    *(u8 **)(self + 0x1f0) = av1_g_003fe170;
    *(u8 **)(self + 0x218) = av1_g_003fe150;
    *(u8 **)(self + 0x51c) = av1_g_003fe088;
    *(u8 **)(self + 0x30) = av1_g_003fe218;

    i = 2;
    do {
        i--;
    } while (i != -1);

    i = 2;
    do {
        i--;
    } while (i != -1);

    a = (struct A2 *)(self + 0x5f0);
    for (i = 1; i >= 0; i--) {
        a[i].f0 = 0;
    }

    b = (struct B2 *)(self + 0x638);
    for (i = 1; i >= 0; i--) {
        b[i].f0 = 0;
    }

    b = (struct B2 *)(self + 0x678);
    for (i = 1; i >= 0; i--) {
        b[i].f0 = 0;
    }

    *(s32 *)(self + 0x6b8) = 0;
    *(s32 *)(self + 0x6bc) = 0;
    *(s32 *)(self + 0x6c0) = 0;
    *(s32 *)(self + 0x6dc) = 0;
    *(s32 *)(self + 0x6e0) = 0;
    *(s32 *)(self + 0x78c) = 0;
    return self;
}
