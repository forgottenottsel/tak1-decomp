#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_0041ce20[];
extern u8 av1_g_0041ce50[];
extern void *av1_fn_0021d208(u32 size);
static __inline__ void sub_ctor(u8 *q, s32 k, u8 *a, u8 *b)
{
    *(s32 *)(q + 0) = k;
    *(s32 *)(q + 0x20) = PS2_ADDR(a);
    *(s32 *)(q + 0x24) = PS2_ADDR(b);
}
static __inline__ void ctor(u8 *p)
{
    *(s32 *)(p + 0) = PS2_ADDR(av1_g_0041ce50);
    sub_ctor(p + 4, 2, p + 0x2c, p + 0x50);
}
u8 *func_00364310(u8 *o, s32 a1, u32 n)
{
    u8 *arr;
    u8 *p;
    s32 i;
    *(u32 *)(o + 0x10) = n;
    *(u32 *)(o + 0xc) = n;
    *(u32 *)(o + 0x14) = n;
    *(s32 *)(o + 4) = a1;
    *(s32 *)(o + 0) = PS2_ADDR(av1_g_0041ce20);
    arr = (u8 *)av1_fn_0021d208(n * 0x5c);
    p = arr;
    i = n - 1;
    while (i != -1) {
        ctor(p);
        p += 0x5c;
        i--;
    }
    *(s32 *)(o + 8) = PS2_ADDR(arr);
    return o;
}
