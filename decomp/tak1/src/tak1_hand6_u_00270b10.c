#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0026f8d0(s32 e);
extern void av1_fn_0026f990(s32 e, void *desc, f32 scale);
extern void av1_fn_00270d70(s32 self, s32 a1);
extern s32 av1_fn_002b2448(s32 owner);
extern f32 av1_g_0042d2ac;

/* Source descriptor (40 bytes): +0xc RGBA colour, +0x11 "full brightness" flag. */
typedef struct {
    f32 pos[3];
    u8 rgba[4];
    u8 b10;
    u8 bright;
    u8 b12[2];
    s32 rest[5];
} Desc_270b10;

#define ELEM_SIZE_270b10 0xb0

/* Builds n elements (176 bytes each) from descriptors; colours are halved unless flagged bright. */
s32 func_00270B10(s32 self, Desc_270b10 *src, s32 n) {
    s32 i;
    s32 *block;
    s32 arr;
    s32 e;
    u32 k;

    if (n == 0 || src == 0 || *(s32 *)PS2_PTR(self + 12) == 0) {
        return 0;
    }
    *(s32 *)PS2_PTR(self + 60) = n;
    block = (s32 *)PS2_PTR(av1_fn_0021d208(n * ELEM_SIZE_270b10 + 16));
    arr = PS2_ADDR(block) + 16;
    block[0] = n;
    e = arr;
    for (i = n - 1; i != -1; i--) {
        av1_fn_0026f8d0(e);
        e += ELEM_SIZE_270b10;
    }
    *(s32 *)PS2_PTR(self + 56) = arr;
    av1_fn_002b2448(*(s32 *)PS2_PTR(self + 12));
    for (k = 0; k < (u32)*(s32 *)PS2_PTR(self + 60); k++) {
        Desc_270b10 d = src[k];
        if (!d.bright) {
            d.rgba[0] >>= 1;
            d.rgba[1] >>= 1;
            d.rgba[2] >>= 1;
            d.rgba[3] >>= 1;
        }
        av1_fn_0026f990(*(s32 *)PS2_PTR(self + 56) + k * ELEM_SIZE_270b10, &d, av1_g_0042d2ac);
    }
    av1_fn_00270d70(self, 0);
    return 1;
}
