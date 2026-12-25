#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0022a780(s32 log, u8 *fmt, s32 name, s32 where);
extern void av1_fn_0030ba40(u8 *cfg);
extern void av1_fn_0030ba48(u8 *cfg, u8 *section);
extern s32 av1_fn_0030baa0(u8 *cfg, u8 *key, u8 *def);
extern void av1_fn_0030d218(s32 self, s32 a1);
extern void av1_fn_00321868(s32 slot, s32 self);
extern s32 av1_fn_00324e30(void);
extern s32 av1_fn_003811d0(s32 a, u8 *b);
extern u8 av1_g_00414b68[];
extern u8 av1_g_0042b1b0[];
extern u8 av1_g_0042b1c0[];
extern u8 av1_g_0042b1d0[];
extern u8 av1_g_0042cf10[];
extern s32 av1_g_004283ac;

#define W_30bd90(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define B_30bd90(p, o) (*(s8 *)PS2_PTR((p) + (o)))

s32 func_0030BD90(s32 self) {
    s32 r;
    s32 ok = 1;
    s32 name;

    if (av1_fn_00324e30() != 0) {
        r = 2;
    } else {
        return 0;
    }
    W_30bd90(self, 0x550) = 0;
    B_30bd90(self, 0x522) = 0;
    B_30bd90(self, 0x523) = 0;
    W_30bd90(self, 0x554) = 0;
    W_30bd90(self, 0x488) = r;
    av1_fn_0030d218(self, 0);
    B_30bd90(self, 0x520) = 0;
    if (*(u8 *)PS2_PTR(self + 0x28a) != 0) {
        av1_fn_0030ba40(av1_g_0042cf10);
        av1_fn_0030ba48(av1_g_0042cf10, av1_g_0042b1b0);
        name = av1_fn_0030baa0(av1_g_0042cf10, av1_g_0042b1c0, av1_g_0042b1c0);
        if (name != 0 && B_30bd90(name, 0) != 0 && av1_fn_003811d0(name, av1_g_0042b1d0) != 0) {
            s32 slot = self + 0x4a0;
            av1_fn_00321868(slot, self);
            W_30bd90(self, 0x4a0) = self;
            if (W_30bd90(slot, 4) != 0) {
                B_30bd90(self, 0x520) = ok;
                return ok;
            } else {
                av1_fn_0022a780(av1_g_004283ac, av1_g_00414b68, name, W_30bd90(W_30bd90(self, 0xa4), 0x94) + 0x20);
            }
        }
    }
    return 1;
}
