#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00220980(s32 a0);
extern s32 av1_gp_00429d7c;
extern void av1_fn_002c1318(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern s32 av1_fn_002c2638(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002c1110(s32 a0);
extern s32 av1_fn_002c1070(s32 a0);
extern void av1_fn_002c10e0(s32 a0);
extern void av1_fn_002c1700(s32 a0, s32 a1);
extern s32 av1_fn_002c18e8(s32 a0);
extern u32 av1_fn_002c1580(s32 a0);
extern void av1_fn_002c2860(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00220ae0(s32 a0);

s32 func_002C2410(s32 o, s16 k, s32 a2) {
    s32 any = 0;
    s32 e;
    s32 h;
    u32 i;
    av1_fn_00220980(0xd);
    av1_gp_00429d7c++;
    while ((e = av1_fn_002c2638(o, av1_gp_00429d7c, 0)) != 0) {
        av1_fn_002c1318(*(s32 *)PS2_PTR(o + 4), *(s32 *)PS2_PTR(e + 0x10), *(s32 *)PS2_PTR(e + 8),
                        *(s32 *)PS2_PTR(e + 0xc), *(s32 *)PS2_PTR(e + 0x14), *(s32 *)PS2_PTR(e), k, a2);
        any = 1;
    }
    h = 0;
    av1_fn_002c1110(*(s32 *)PS2_PTR(o + 4));
    av1_gp_00429d7c++;
    while ((e = av1_fn_002c2638(o, av1_gp_00429d7c, 1)) != 0) {
        if (h == 0) {
            h = av1_fn_002c1070(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o + 4) + 4));
        }
        av1_fn_002c1318(h, *(s32 *)PS2_PTR(e + 0x10), *(s32 *)PS2_PTR(e + 8),
                        *(s32 *)PS2_PTR(e + 0xc), *(s32 *)PS2_PTR(e + 0x14), *(s32 *)PS2_PTR(e), k, a2);
        any = 1;
    }
    if (h != 0) {
        av1_fn_002c1110(h);
        av1_fn_002c10e0(h);
    }
    for (i = 0; i < *(u32 *)PS2_PTR(o); i++) {
        s32 ent = *(s32 *)PS2_PTR(o + 0xc) + i * 0x1c;
        if (*(s32 *)PS2_PTR(ent + 8) != 0 && *(s32 *)PS2_PTR(ent + 0x14) != 0
            && ((*(u8 *)PS2_PTR(*(s32 *)PS2_PTR(ent + 0x14) + 8) ^ 1) & 1)) {
            av1_fn_002c1700(*(s32 *)PS2_PTR(ent + 0x14), k);
            if (av1_fn_002c18e8(*(s32 *)PS2_PTR(ent + 0x14)) != 0) {
                s32 p = *(s32 *)PS2_PTR(ent + 0x14);
                u32 fl = *(u32 *)PS2_PTR(p + 8);
                if (fl & 0x40) {
                    if (k < 0) {
                        *(u16 *)PS2_PTR(*(s32 *)PS2_PTR(ent + 0x14)) = av1_fn_002c1580(*(s32 *)PS2_PTR(p + 0xc));
                    } else {
                        u32 r = av1_fn_002c1580(*(s32 *)PS2_PTR(p + 0xc));
                        *(u16 *)PS2_PTR(*(s32 *)PS2_PTR(ent + 0x14)) -= r;
                    }
                } else if (fl & 4) {
                    av1_fn_002c2860(o, *(s32 *)PS2_PTR(ent + 0x18), 0x14);
                }
            }
        }
    }
    av1_fn_00220ae0(0xd);
    return any;
}
