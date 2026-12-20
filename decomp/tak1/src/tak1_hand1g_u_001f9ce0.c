#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

void func_001F9CE0(s32 a0) {
    switch (W(a0, 0x104)) {
    case 6:
        av1_fn_001c19a0(W(a0, 0), 0x501, 1, 1, 0, 1);
        *(s16 *)PS2_PTR(a0 + 0xf8) = 0x501;
        break;
    case 7:
        av1_fn_001c19a0(W(a0, 0), 0x1001, 1, 1, 0, 1);
        *(s16 *)PS2_PTR(a0 + 0xf8) = 0x1001;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        break;
    }
}
