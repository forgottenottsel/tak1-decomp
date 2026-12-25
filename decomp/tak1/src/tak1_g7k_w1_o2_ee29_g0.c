#include "ps2_types.h"

extern s64 *func_00213140(u16 a0, u8 *a1, s32 a2);
extern u8 *func_00215a28(s32 a0, s32 a1);

u8 *func_00213248(s32 a0, u8 *a1, s32 a2) {
    u8 *p = func_00215a28(a0, a2);
    if (p == 0) {
        return 0;
    }
    if (*(s8 *)(a1 + *(u16 *)(p + 0x298) + 0x29c) != 0) {
        s64 v = *func_00213140(*(u16 *)(p + 0x298), a1, 0);
        *(s32 *)p = (s32)v;
    } else {
        *(s32 *)p = *(s32 *)a1;
    }
    *(s32 *)p += *(s32 *)(p + 8);
    return p;
}
