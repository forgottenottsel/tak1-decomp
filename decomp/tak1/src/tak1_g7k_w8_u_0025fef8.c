#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_0025F990(void *a0, const char *s);
extern s32 func_0025FA60(void *a0, const char *s);
extern s32 func_0025FAF8(void *a0, const char *s);

s32 func_0025FEF8(void *a0, u8 *a1, u8 *a2) {
    s32 r;
    s32 *out = (s32 *)a2;

    out[1] = func_0025F990(a0, (const char *)(a1 + 0x04));
    if (out[1] < 0) {
        return 0;
    }

    out[0] = *(s32 *)(a1 + 0x00);
    out[2] = func_0025FA60(a0, (const char *)(a1 + 0x24));
    if (*(u8 *)(a1 + 0x44) != 0) {
        out[3] = 0;
    } else {
        out[3] = 1;
    }
    if (*(u8 *)(a1 + 0x45) != 0) {
        out[4] = 1;
    } else {
        out[4] = 0;
    }
    ((f32 *)out)[5] = *(f32 *)(a1 + 0x48);
    ((f32 *)out)[6] = *(f32 *)(a1 + 0x4c);

    r = func_0025FAF8(a0, (const char *)(a1 + 0x50));
    out[7] = r;
    switch (r) {
    case 1:
        PS2_SQ(a2 + 0x20, PS2_LQ(a1 + 0x70));
        return 1;
    case 3:
    case 4:
    case 5:
        ((f32 *)out)[12] = *(f32 *)(a1 + 0x80);
        ((f32 *)out)[13] = *(f32 *)(a1 + 0x84);
        break;
    case 6:
        ((f32 *)out)[12] = *(f32 *)(a1 + 0x88);
        ((f32 *)out)[13] = *(f32 *)(a1 + 0x8c);
        break;
    default:
        return 1;
    }
    return 1;
}
