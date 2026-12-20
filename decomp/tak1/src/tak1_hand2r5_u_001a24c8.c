#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002fed30(s32 a0);
extern void av1_fn_002eff90(s32 a0);

typedef struct {
    u8 pad[0x638];
    u8 arr[1][32];
} O_1a24c8;

void func_001A24C8(s32 a0, s32 a1, s32 a2) {
    s32 e = PS2_ADDR(((O_1a24c8 *)PS2_PTR(a0))->arr[a1]);
    s32 p = av1_fn_002fed30(a2);
    *(s32 *)PS2_PTR(e) = p;
    if (p != 0) {
        f32 y;
        PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(PS2_PTR(p + 0x40)));
        *(s32 *)PS2_PTR(e + 0x10) = 0;
        *(u8 *)PS2_PTR(e + 0x1c) = 1;
        *(f32 *)PS2_PTR(e + 0x14) = -0.5f;
        *(f32 *)PS2_PTR(e + 0x18) = 0.5f;
        *(f32 *)PS2_PTR(e + 0x4) = y;
        *(f32 *)PS2_PTR(e + 0x8) = y;
        *(f32 *)PS2_PTR(e + 0xc) = y - 1.0f;
        av1_fn_002eff90(p);
    }
}
