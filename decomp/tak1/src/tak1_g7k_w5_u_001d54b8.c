#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b848;
extern s32 av1_fn_001b94d0(const s32 *const *p);
extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern s32 av1_fn_00122e28(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_003fca78[];
extern u8 av1_g_00426178[];
extern u8 av1_g_004262f0[];
extern u8 av1_g_00426310[];
extern void av1_fn_001b9458(s32 *const *p, void *v);
extern void av1_fn_001be1d8(u8 *a0, void *a1, s32 a2, s32 a3);
extern s32 av1_fn_002a8610(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

typedef struct {
    u8 pad0[0x10];
    s16 adj10;
    s16 pad12;
    s32 fn14;
} Vtab14;

typedef struct {
    u8 pad0[0x8];
    s16 adj8;
    s16 pada;
    s32 fnc;
} VtabC;

void func_001D54B8(void *a0) {
    u8 *s0 = (u8 *)a0;
    u8 *owner;
    u8 *comp;
    f32 vec;
    u8 flag;
    u8 *sub;
    f32 z;
    f32 lim;

    owner = *(u8 **)s0;
    *(s32 *)(s0 + 0xdc) = av1_fn_002a8610(
        av1_g_003fca78,
        owner + 0x40,
        owner + 0x80,
        0, 0, 0, 0, 0, -1);

    av1_fn_001be1d8(*(u8 **)s0, av1_g_004262f0, 0, 0);
    *(s32 *)(s0 + 0xd4) = 0;
    *(s8 *)(s0 + 0xd8) = (s8)av1_fn_00122e28(av1_fn_001b94d0(*(const s32 *const **)s0), 0, 0);

    comp = *(u8 **)(*(u8 **)s0 + 0x424);
    {
        Vtab14 *vtab = *(Vtab14 **)(comp + 4);
        PS2_CALLFN(void, (u8 *, f32 *), vtab->fn14)(comp + vtab->adj10, &vec);
    }

    *(f32 *)(s0 + 0xd0) = vec * (*(f32 *)(s0 + 0xec) - *(f32 *)(s0 + 0xf4)) + *(f32 *)(s0 + 0xf4);
    av1_fn_001b9458(*(s32 *const **)s0, s0 + 8);
    av1_fn_001be1d8(*(u8 **)s0, av1_g_00426310, 1, 0);
    av1_fn_001be1d8(*(u8 **)s0, av1_g_00426178, 0, 0);
    av1_fn_001c19a0(*(u8 **)s0, 0x100, 1, 1, 0, 1);

    flag = 1;
    comp = *(u8 **)(*(u8 **)s0 + 0x414);
    {
        VtabC *vtab = *(VtabC **)(comp + 4);
        PS2_CALLFN(void, (u8 *, u8 *), vtab->fnc)(comp + vtab->adj8, &flag);
    }

    sub = *(u8 **)(s0 + 0x9c);
    z = 0.0f;
    *(u8 *)(sub + 0x2a4) = 1;
    lim = av1_g_0042b848;
    if (z < -lim) {
        *(f32 *)(sub + 0x2a8) = -lim;
    } else if (lim < z) {
        *(f32 *)(sub + 0x2a8) = lim;
    } else {
        *(f32 *)(sub + 0x2a8) = z;
    }
    *(s32 *)(sub + 0x2ac) = 0;
    *(u8 *)(s0 + 0xd9) = 0;
}
