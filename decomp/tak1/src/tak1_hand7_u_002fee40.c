#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002b8838(s32 self, s32 slot, s32 idx);
extern void av1_fn_002b88a8(s32 self, s32 slot, s32 n);
extern void av1_fn_002bdf98(s32 self, s32 slot, s32 v);
extern s32 av1_fn_002be098(s32 self, s32 slot);

#define W_2fee40(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define B_2fee40(p, o) (*(u8 *)PS2_PTR((p) + (o)))

/* Calls script function idx with three arguments, keeps the running state and handles its result:
 * -2 clears the wait, -1 changes nothing, anything else switches to that function. */
void func_002FEE40(s32 self, s32 idx, s32 a, s32 b, s32 c) {
    s32 st = W_2fee40(self, 0xfc);

    if (!(B_2fee40(st, 4) & 8)) {
        s32 s0 = W_2fee40(st, 0xc);
        s32 s1 = W_2fee40(st, 0x10);
        s32 s2 = W_2fee40(st, 0x14);
        s32 r;

        av1_fn_002bdf98(self, 3, a);
        av1_fn_002bdf98(self, 3, b);
        av1_fn_002bdf98(self, 3, c);
        av1_fn_002b8838(self, 3, idx);
        av1_fn_002b88a8(self, 3, 1);
        W_2fee40(W_2fee40(self, 0xfc), 0xc) = s0;
        W_2fee40(W_2fee40(self, 0xfc), 0x10) = s1;
        W_2fee40(W_2fee40(self, 0xfc), 0x14) = s2;
        r = av1_fn_002be098(self, 3);
        switch (r) {
        case -1:
            break;
        case -2:
            W_2fee40(W_2fee40(self, 0xfc), 0x10) = 0;
            break;
        default:
            {
                s32 cur = W_2fee40(self, 0xfc);
                *(s8 *)PS2_PTR(cur + 8) = *(s8 *)PS2_PTR(cur + 9) = -1;
            }
            av1_fn_002b8838(self, 3, r);
            break;
        }
    }
}
