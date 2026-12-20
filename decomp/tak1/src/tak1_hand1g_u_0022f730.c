#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_004285bc;
extern void av1_fn_0022f5d0(void);
extern s32 av1_gp_004285c0;
extern s32 av1_fn_0022f510(s32, s32);
extern void av1_fn_0038131c(s32, s32);
extern s32 av1_fn_00381438(s32);
extern s32 av1_fn_00380c84(s32, s32, s32);

#define W(p) (*(s32 *)PS2_PTR(p))

s32 func_0022F730(void) {
    u32 w;
    u32 type;
    s32 dst;
    s32 v;
    if (av1_gp_004285bc == 0) {
        return 0;
    }
    av1_fn_0022f5d0();
    if (av1_gp_004285c0 == 0) {
        return 0;
    }
    w = W(av1_gp_004285bc);
    if (w == 0) {
        return 1;
    }
    av1_gp_004285bc += 4;
    type = w >> 16;
    dst = av1_fn_0022f510(av1_gp_004285c0, w & 0xffff);
    if (dst == 0) {
        return 0;
    }
    switch (type) {
    case 2:
        *(f32 *)PS2_PTR(dst) = *(f32 *)PS2_PTR(av1_gp_004285bc);
        goto inc4;
    case 3:
    case 4:
        W(dst) = W(av1_gp_004285bc);
    inc4:
        av1_gp_004285bc += 4;
        break;
    case 5:
        v = W(av1_gp_004285bc);
        av1_gp_004285bc += 4;
        *(s16 *)PS2_PTR(dst) = v;
        break;
    case 6:
        v = W(av1_gp_004285bc);
        av1_gp_004285bc += 4;
        *(u8 *)PS2_PTR(dst) = v;
        break;
    case 7:
        v = W(av1_gp_004285bc);
        av1_gp_004285bc += 4;
        *(u8 *)PS2_PTR(dst) = v != 0;
        break;
    case 8:
        av1_fn_0038131c(dst, av1_gp_004285bc);
        av1_gp_004285bc += (av1_fn_00381438(av1_gp_004285bc) + 4) & 0xfffffffcU;
        break;
    case 9:
        av1_fn_00380c84(dst, av1_gp_004285bc, 0xc);
        av1_gp_004285bc += 0xc;
        break;
    case 10:
        av1_fn_00380c84(dst, av1_gp_004285bc, 0x40);
        av1_gp_004285bc += 0x40;
        break;
    case 11:
        av1_fn_00380c84(dst, av1_gp_004285bc, 0x24);
        av1_gp_004285bc += 0x24;
        break;
    }
    return 1;
}
