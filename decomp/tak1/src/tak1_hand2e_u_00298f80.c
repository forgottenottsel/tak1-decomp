#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042cdd4;
extern s32 av1_gp_0042cdd8;
extern s32 av1_fn_0028e020(s32 a0, s32 a1);

#define FIX_298f80(o) \
    if (*(u32 *)PS2_PTR(a0 + (o)) == 0xffffffffU) *(s32 *)PS2_PTR(a0 + (o)) = 0; \
    else *(s32 *)PS2_PTR(a0 + (o)) = av1_gp_0042cdd4 + *(s32 *)PS2_PTR(a0 + (o))

void func_00298F80(s32 a0) {
    s32 c;
    FIX_298f80(0xc);
    FIX_298f80(0x4);
    FIX_298f80(0x8);
    switch (*(s32 *)PS2_PTR(a0 + 0x14) & 3) {
    case 0:
        if (av1_gp_0042cdd8 != 0) {
            s32 v = av1_fn_0028e020(av1_gp_0042cdd8, *(s32 *)PS2_PTR(a0));
            *(s32 *)PS2_PTR(a0) = v;
            if (*(u16 *)PS2_PTR(v + 2) & 0x200) {
                s32 p;
                for (p = a0; p != 0; p = *(s32 *)PS2_PTR(p + 0xc))
                    *(u32 *)PS2_PTR(p + 0x14) |= 0x20000000;
            }
        } else {
            *(s32 *)PS2_PTR(a0) = 0;
        }
        break;
    case 1:
        *(s32 *)PS2_PTR(a0) = a0 + 0x18;
        break;
    case 2:
        break;
    }
    for (c = *(s32 *)PS2_PTR(a0 + 4); c != 0; c = *(s32 *)PS2_PTR(c + 8))
        func_00298F80(c);
}
