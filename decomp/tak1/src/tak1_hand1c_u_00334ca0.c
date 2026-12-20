#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042b8a4;

void func_00334CA0(s32 a0) {
    s32 vt = *(s32 *)PS2_PTR(a0 + 44);
    s32 p;
    if (PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 244))(a0 + *(s16 *)PS2_PTR(vt + 240)) == 0) {
        return;
    }
    if (av1_gp_0042b8a4 == a0) {
        av1_gp_0042b8a4 = *(s32 *)PS2_PTR(a0 + 28);
    } else {
        p = av1_gp_0042b8a4;
        while (*(s32 *)PS2_PTR(p + 28) != 0) {
            if (*(s32 *)PS2_PTR(p + 28) == a0) {
                *(s32 *)PS2_PTR(p + 28) = *(s32 *)PS2_PTR(a0 + 28);
                break;
            }
            p = *(s32 *)PS2_PTR(p + 28);
        }
    }
    *(u8 *)PS2_PTR(a0 + 16) &= 0xfe;
}
