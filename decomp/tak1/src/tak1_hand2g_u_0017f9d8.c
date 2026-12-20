#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(void);
extern s32 av1_gp_0042a028;
extern u8 av1_g_00424258[];
extern u8 av1_g_00422e20[];
extern s32 av1_fn_002c59d0(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_002c5a90(s32 a0);
extern u8 av1_g_003fe028[];
extern void av1_fn_002c5b28(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002c5a80(s32 a0, s32 a1);
extern void av1_fn_002be3e0(s32 a0, s32 a1, s32 a2, f32 f12);
extern void av1_fn_002be390(s32 a0, s32 a1, s32 a2, s32 a3);
extern u8 av1_g_004241a8[];
extern u8 av1_g_004241b8[];
extern u8 av1_g_003f9700[];
extern u8 av1_g_004241c8[];
extern u8 av1_g_004241d8[];
extern u8 av1_g_004241e8[];
extern u8 av1_g_004241f8[];
extern u8 av1_g_00424208[];
extern u8 av1_g_00424218[];
extern u8 av1_g_00424228[];
extern u8 av1_g_00424238[];
extern u8 av1_g_00424248[];

#define F_17f9d8(o) (*(f32 *)PS2_PTR(v + (o)))

void func_0017F9D8(s32 a0, s32 a1) {
    s32 g;
    s32 name;
    s32 var;
    s32 c;
    s32 v;
    if (av1_fn_002be098() == 0) return;
    g = av1_gp_0042a028;
    name = PS2_ADDR(av1_g_00424258);
    var = PS2_ADDR(av1_g_00422e20);
    c = av1_fn_002c59d0(g, name, 0x30);
    if (c == 0) {
        s32 n = av1_fn_0021d158(0x54);
        av1_fn_002c5a90(n);
        *(s32 *)PS2_PTR(n + 0x18) = PS2_ADDR(av1_g_003fe028);
        c = n;
        av1_fn_002c5b28(c, name, var);
        av1_fn_002c5a80(g, c);
    }
    v = c + 0x24;
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_004241a8), *(f32 *)PS2_PTR(c + 0x24));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_004241b8), F_17f9d8(4));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_003f9700), F_17f9d8(8));
    av1_fn_002be390(a0, a1, PS2_ADDR(av1_g_004241c8), *(s32 *)PS2_PTR(v + 0xc));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_004241d8), F_17f9d8(0x10));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_004241e8), F_17f9d8(0x14));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_004241f8), F_17f9d8(0x18));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_00424208), F_17f9d8(0x1c));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_00424218), F_17f9d8(0x20));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_00424228), F_17f9d8(0x24));
    av1_fn_002be3e0(a0, a1, PS2_ADDR(av1_g_00424238), F_17f9d8(0x28));
    av1_fn_002be390(a0, a1, PS2_ADDR(av1_g_00424248), *(s32 *)PS2_PTR(v + 0x2c));
}
