#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32, s32);
extern s32 av1_gp_0042c860;
extern s32 av1_gp_0042c864;
extern s32 av1_gp_0042c820;
extern s32 av1_gp_0042c824;
extern void av1_fn_0032ba48(s32, s32, s32, s32, s32, s32, s32, s32);
extern void av1_fn_002bdf98(s32, s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

void func_00167C08(s32 a0, s32 a1) {
    s32 r = 0;
    s32 x = av1_fn_002be098(a0, a1);
    s32 o = av1_fn_002be098(a0, a1);
    if ((W(o, 0) & av1_gp_0042c864) == av1_gp_0042c860) {
        s32 p;
        av1_fn_0032ba48(x, PS2_ADDR(&p), 0, 0, 0, 0, 0, 0);
        switch (W(W(p, 0), 0)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
        case 51:
        default:
            r = 1;
            break;
        case 0:
        case 52:
        case 53:
            r = 3;
            break;
        case 5:
        case 12:
            break;
        }
    } else if ((W(o, 0) & *(s32 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c820) + 4)) == av1_gp_0042c820) {
        r = 2;
        if (W(o, 0x268) != 2) {
            r = 0;
        }
    }
    av1_fn_002bdf98(a0, a1, r);
}
