#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c5d20(s32 reg, s32 var, u8 *name, s32 flags, f32 def, f32 lo, f32 hi);
extern u8 av1_g_003fcc50[];
extern u8 av1_g_003fcc68[];
extern u8 av1_g_003fcc80[];
extern u8 av1_g_004263d8[];
extern u8 av1_g_004263e8[];
extern u8 av1_g_004263f8[];
extern u8 av1_g_00426408[];
extern u8 av1_g_00426418[];

#define W_1d7678(p, o) (*(s32 *)PS2_PTR((p) + (o)))
/* Registers the float at self+off as a tunable named `name` with default, min and max. */
#define TUNE_1d7678(self, off, name, def, lo, hi) \
    av1_fn_001c5d20(W_1d7678(self, 0) + 0x2a8, (self) + (off), name, 0, def, lo, hi)

void func_001D7678(s32 self) {
    s32 pc0 = self + 0xc0;
    s32 pa0 = self + 0xa0;
    s32 pb0 = self + 0xb0;
    s32 pd0 = self + 0xd0;
    W_1d7678(self, 0x98) = pa0;
    W_1d7678(self, 0x1c) = pc0;
    W_1d7678(self, 0x18) = pb0;
    W_1d7678(self, 0x08) = pd0;
    TUNE_1d7678(self, 0x100, av1_g_004263d8, 10.0f, 1.0f, 100.0f);
    TUNE_1d7678(self, 0x104, av1_g_003fcc50, 5.0f, 1.0f, 100.0f);
    TUNE_1d7678(self, 0x108, av1_g_003fcc68, 1.0f, 0.0f, 1.0f);
    TUNE_1d7678(self, 0x10c, av1_g_003fcc80, 0.96f, 0.0f, 1.0f);
    TUNE_1d7678(self, 0x110, av1_g_004263e8, 1.0f, 0.0f, 100.0f);
    TUNE_1d7678(self, 0x114, av1_g_004263f8, 30.0f, 1.0f, 100.0f);
    TUNE_1d7678(self, 0x118, av1_g_00426408, 0.75f, 0.0f, 2.0f);
    TUNE_1d7678(self, 0x11c, av1_g_00426418, 0.8f, 0.0f, 1.0f);
}
