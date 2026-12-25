#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0030bc98(s32 self, const char *name);
extern s32 av1_fn_00105dd0(s32 item);
extern u8 av1_g_003ed2e0[];
extern u8 av1_g_003ed3a8[];
extern u8 av1_g_003ed3c8[];
extern u8 av1_g_003ed470[];
extern const char av1_g_0042c950[8];

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Constructor: base class, virtual tables, three 0x30-byte members at 0x570, then the default settings. */
s32 func_00105888(s32 self) {
    s32 item;
    s32 left;

    av1_fn_0030bc98(self, av1_g_0042c950);
    S32AT(self, 0x1f0) = PS2_ADDR(av1_g_003ed3c8);
    S32AT(self, 0x218) = PS2_ADDR(av1_g_003ed3a8);
    S32AT(self, 0x51c) = PS2_ADDR(av1_g_003ed2e0);
    S32AT(self, 0x30) = PS2_ADDR(av1_g_003ed470);
    item = self + 0x570;
    for (left = 2; left != -1; left--) {
        av1_fn_00105dd0(item);
        item += 0x30;
    }
    F32AT(self, 0x568) = 1.5f;
    F32AT(self, 0x56c) = 0.3f;
    S32AT(self, 0x560) = 0;
    S32AT(self, 0x564) = 0;
    return self;
}
