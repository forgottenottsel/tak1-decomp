#include "ps2_types.h"

extern void *av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_002832a8(void *a0, const char *a1, void **a2, s32 *a3);

s32 func_00283390(void *arg, const char *a1, s32 a2) {
    u8 *a0 = (u8 *)arg;
    u16 *buf;
    s32 rows;
    s32 cols;
    s32 y;

    if (a2 != 0) {
        av1_fn_002832a8(a0, a1, (void **)(a0 + 0x10), (s32 *)(a0 + 8));
    } else {
        av1_fn_002832a8(a0, a1, (void **)(a0 + 0x14), (s32 *)(a0 + 0xc));
    }
    buf = (u16 *)av1_fn_0021d208(*(s32 *)(a0 + 8) * *(s32 *)(a0 + 0xc) * 2);
    rows = *(s32 *)(a0 + 8);
    cols = *(s32 *)(a0 + 0xc);
    if (a2 != 0) {
        rows--;
    } else {
        cols--;
    }
    for (y = 0; y < rows; y++) {
        if (cols > 0) {
            u16 *src = (u16 *)((size_t)(y * cols * 2) + (size_t)*(u8 **)(a0 + 4));
            u16 *dst = (u16 *)((size_t)(y * *(s32 *)(a0 + 0xc) * 2) + (size_t)buf);
            s32 x = cols;
            do {
                *dst++ = *src++;
                x--;
            } while (x != 0);
        }
    }
    if (*(void **)(a0 + 4) != 0) {
        av1_fn_0021d348(*(void **)(a0 + 4));
    }
    *(u16 **)(a0 + 4) = buf;
    return 1;
}
