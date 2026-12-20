#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002fb5b8(s32 arg0, s32 arg1, s32 arg2);
extern s32 av1_gp_00421f38;
extern u32 av1_fn_001515b0(s32 a0, s32 a1);
extern s32 av1_fn_00151640(s32 a0, s32 a1);
extern void av1_fn_002ee298(s32 a0, s32 *a1);
extern s32 av1_fn_0014f6d8(s32 a0);

static __inline__ s32 slot_14f718(u32 i) {
    s32 g = av1_gp_00421f38;
    return i < *(u32 *)PS2_PTR(g + 0x254) ? *(s32 *)PS2_PTR(g + 0x24c) : 0;
}

void func_0014F718(s32 a0, s32 a1, s32 a2) {
    a1 += av1_fn_002fb5b8(a0, a1, a2);
    if (a2 != 0) {
        *(s32 *)PS2_PTR(a1) = *(s32 *)PS2_PTR(a0 + 0x420);
        *(s32 *)PS2_PTR(a1 + 4) = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x424)));
    } else {
        s32 buf[2];
        s32 e;
        *(s32 *)PS2_PTR(a0 + 0x420) = *(s32 *)PS2_PTR(a1);
        if (*(u32 *)PS2_PTR(a1 + 4) != 0xffffffffU) {
            s32 m = slot_14f718(a2) + 0x3e90;
            av1_fn_001515b0(m, *(s32 *)PS2_PTR(a1 + 4));
            *(s32 *)PS2_PTR(a0 + 0x424) = av1_fn_00151640(m, *(s32 *)PS2_PTR(a1 + 4));
        }
        e = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x424));
        if (e != 0) buf[0] = *(s32 *)PS2_PTR(e + 4);
        else buf[0] = 0;
        buf[1] = 0;
        av1_fn_002ee298(a0, buf);
    }
    av1_fn_0014f6d8(a0);
}
