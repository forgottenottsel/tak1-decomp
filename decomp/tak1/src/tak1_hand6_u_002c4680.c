#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00254248(void);
extern s32 av1_fn_0028c110(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0028d5c0(s32 id, void *a1, s32 h, s32 a3);
extern void av1_fn_0028d9e0(s32 h);
extern s32 av1_fn_0028e020(s32 e, s32 a1);
extern void av1_fn_002ac760(s32 h);
extern s32 av1_fn_002c4a70(void *dst, s32 a1, s32 a2, void *a3);
extern void av1_fn_002c5288(void *self);
extern s32 av1_fn_00385460(void *s, s32 c);
extern u8 av1_g_00429f68[];
extern u8 av1_g_00429f70[];

s32 func_002C4680(void *a0, s32 a1, s32 a2) {
    u8 buf[256];
    s32 *hp = (s32 *)PS2_PTR(PS2_ADDR(a0) + 16);
    s32 name = PS2_ADDR(a0) + 20;
    s32 r;
    s32 e;
    av1_fn_002c4a70(PS2_PTR(name), a1, a2, 0);
    r = av1_fn_00385460(PS2_PTR(name), '\\');
    if (r != 0) name = r;
    *(s8 *)PS2_PTR(name + 6) = 0;
    *hp = av1_fn_0028c110(av1_fn_002c4a70(buf, a1, a2, av1_g_00429f68), 0, 0);
    if (*hp == 0) return 0;
    av1_fn_00254248();
    av1_fn_002ac760(*hp);
    av1_fn_0028d9e0(*hp);
    if ((r = av1_fn_0028d5c0(34, av1_g_00429f70, *hp, 0)) != 0 ||
        (r = av1_fn_0028d5c0(35, av1_g_00429f70, *hp, 0)) != 0 ||
        (r = av1_fn_0028d5c0(40, av1_g_00429f70, *hp, 0)) != 0) {
        e = av1_fn_0028e020(r, 0);
    } else {
        e = av1_fn_0028d5c0(32, av1_g_00429f70, *hp, 0);
        if (e == 0) e = av1_fn_0028d5c0(33, av1_g_00429f70, *hp, 0);
    }
    if (*(u8 *)PS2_PTR(e) == 17) return 1;
    if ((*(u16 *)PS2_PTR(e + 2) & 0x20) == 0) return 0;
    av1_fn_002c5288(a0);
    return 1;
}
