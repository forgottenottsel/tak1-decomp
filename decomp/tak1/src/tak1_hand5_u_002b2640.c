#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380bf0(s32 s1, s32 s2, u32 n);
extern s32 av1_g_00441430[];
extern s32 av1_gp_00429d48;
extern u16 av1_fn_00253cd0(s32 a0, s32 a1);
extern u16 av1_fn_00254670(void);
extern u8 av1_g_00440fd0[];
extern u8 av1_g_00441420[];
extern void av1_fn_00217960(s32 a0, s32 a1);
extern s32 av1_fn_002b2ed0(void);

typedef struct {
    u8 b[32];
} H2B32;
typedef struct {
    u8 b[16];
} H2B16;
typedef struct {
    ps2_u128 q[4];
} H2M64;

s32 func_002B2640(u32 id, u16 b, u16 c, u32 fl, s32 mat, s32 d32, s32 d16, s32 user) {
    u32 magic = 0x12345678;
    s32 o = av1_fn_002b2ed0();
    if (o == 0) return 0;
    av1_fn_00217960(PS2_ADDR(av1_g_00441420), o);
    if (id != magic) id &= 0xffffff;
    if ((fl & 0x10) || id == magic) {
        fl &= 0xfffffffdU;
        d32 = PS2_ADDR(av1_g_00440fd0);
    }
    if (fl & 8) {
        d16 = PS2_ADDR(&av1_gp_00429d48);
        fl &= 0xfffffffbU;
        fl |= 0x20;
    }
    *(s32 *)PS2_PTR(o + 0x20) = user;
    if (id == 0x12345678) *(u16 *)PS2_PTR(o + 0x10) = 0;
    else if (fl & 0x200) *(u16 *)PS2_PTR(o + 0x10) = id;
    else *(u16 *)PS2_PTR(o + 0x10) = av1_fn_00253cd0(av1_g_00441430[0], id);
    *(u16 *)PS2_PTR(o + 0x12) = b;
    *(u16 *)PS2_PTR(o + 0x14) = c;
    if (fl & 1) *(s32 *)PS2_PTR(o + 0x70) = mat;
    else *(H2M64 *)PS2_PTR(o + 0x30) = *(H2M64 *)PS2_PTR(mat);
    if (*(u16 *)PS2_PTR(o + 0x10) == 0) *(u16 *)PS2_PTR(o + 0x10) = av1_fn_00254670();
    if (fl & 2) *(s32 *)PS2_PTR(o + 0x94) = d32;
    else *(H2B32 *)PS2_PTR(o + 0x74) = *(H2B32 *)PS2_PTR(d32);
    if (fl & 4) {
        *(s32 *)PS2_PTR(o + 0x98) = d16;
    } else {
        *(H2B16 *)PS2_PTR(o + 0x98) = *(H2B16 *)PS2_PTR(d16);
        if (!(fl & 0x20) && av1_fn_00380bf0(d16, d16 + 4, 4) == 0 && av1_fn_00380bf0(d16, d16 + 8, 4) == 0 &&
            av1_fn_00380bf0(d16, d16 + 0xc, 4) == 0)
            fl |= 0x20;
    }
    *(u32 *)PS2_PTR(o + 8) = fl;
    *(u8 *)PS2_PTR(o + 0x1c) = 0x80;
    return *(s32 *)PS2_PTR(o + 0x18);
}
