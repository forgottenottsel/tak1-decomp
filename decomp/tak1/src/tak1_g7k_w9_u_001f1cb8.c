#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_001f1e30(u8 *a0, ps2_u128 a1);
extern void func_00240a90(u8 *a0, ps2_u128 *a1, ps2_u128 *a2);

s32 func_001F1CB8(u8 *a0, u8 *a1) {
    ps2_u128 pos;
    ps2_u128 nrm;
    f32 ny;
    u8 *sub;

    if (*(s32 *)(a1 + 0x20) == 3) {
        func_00240a90(a1, &pos, &nrm);
        sub = a0 + 8;
        if (*(s32 *)(a1 + 0x34) == *(s32 *)(sub + 4)) {
            PS2_VU0J_V3_VF0(sub, xyzw, nrm, nrm);
        }
        PS2_MMI_PROT3W_W1_NV(ny, nrm);
        if (0.819152f < ny) {
            func_001f1e30(sub, pos);
            a0[4] = 1;
            return 1;
        }
    }
    a0[4] = 0;
    return 0;
}
