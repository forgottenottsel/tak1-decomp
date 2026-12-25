#include "ps2_types.h"

extern u8 g_00440D10[];

void func_002A3730(void) {
    struct S {
        u8 pad0[0x20];
        u8 *list[3][4];
        u8 pad1[0x1b8];
        s32 count;
        s32 unk;
    };
    s32 i;
    ((struct S *)g_00440D10)->count = 0;
    ((struct S *)g_00440D10)->unk = 0;
    i = 0;
    do {
        u8 *p = ((struct S *)g_00440D10)->list[i][0];
        while (p != 0) {
            ((struct S *)g_00440D10)->count++;
            *(u32 *)(p + 4) &= 0xfffff7ffU;
            p = *(u8 **)(p + 0xc0);
        }
        i++;
    } while (i < 3);
}
