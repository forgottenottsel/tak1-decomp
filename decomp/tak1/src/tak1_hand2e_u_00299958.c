#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_003778b0(s32 p);
extern u8 av1_g_00299ac8[];
extern u32 av1_fn_00253cc0(void);
extern s32 av1_gp_0042cddc;
extern void av1_fn_00377808(s32 arr, u32 count);
extern u32 av1_fn_00377888(s32 pp);
extern s32 av1_fn_00376de8(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_00377800(s32 p0);
extern void av1_fn_0028b628(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2);

void func_00299958(s32 a0) {
    s32 *arr;
    s32 *hdr;
    u32 n;
    u32 i;
    s32 p;
    av1_fn_003778b0(PS2_ADDR(av1_g_00299ac8));
    arr = (s32 *)PS2_PTR(a0 + 0x9c);
    av1_gp_0042cddc = -1;
    *(u32 *)PS2_PTR(a0 + 0x64) = av1_fn_00253cc0();
    n = *(u32 *)PS2_PTR(a0 + 0x98);
    hdr = (s32 *)PS2_PTR(a0 + 0x94);
    p = PS2_ADDR(arr) + n * 4;
    for (i = 0; i < n; i++) {
        s32 len = *(s32 *)PS2_PTR(p);
        s32 old = arr[i];
        len += 4;
        p += len;
        arr[i] = p;
        p += old;
    }
    *hdr = p - PS2_ADDR(hdr);
    av1_fn_00377808(PS2_ADDR(arr), n);
    if (av1_fn_00377888(PS2_ADDR(arr)) >= 2 || (*(u16 *)PS2_PTR(a0 + 2) & 0x40) != 0) {
        *(s32 *)PS2_PTR(a0 + 0x68) = PS2_ADDR(arr);
        *(u16 *)PS2_PTR(a0 + 0x6c) = n;
    } else {
        s32 r = av1_fn_00376de8(PS2_ADDR(arr), n, 0);
        *(u16 *)PS2_PTR(a0 + 0x6c) = 0;
        *(s32 *)PS2_PTR(a0 + 0x68) = r;
        *(s32 *)PS2_PTR(a0 + 0x70) = av1_fn_00377800(r);
    }
    if (av1_gp_0042cddc != -1) av1_fn_0028b628(a0, 9, av1_gp_0042cddc, 1, 0, 0, 0);
}
