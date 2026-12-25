#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002c3920(void *dispatcher, s32 msg, s32 data, s32 sender, s32 target);
extern void av1_fn_0032ef68(s32 self, s32 msg, s32 data, s32 other);
extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern s32 av1_fn_002aa0b8(s32 handle);
extern s32 av1_fn_002deb50(s32 anim, s32 name);
extern void av1_fn_002a2f48(s32 name, s32 pos, s32 a2, s32 a3, s32 dir, s32 a5, f32 f12, f32 f13, f32 f14, f32 f15,
                            s32 a6, s32 a7, s32 a8);
extern void av1_fn_00288230(s32 name, ps2_u128 pos, s32 a2);
extern s32 av1_gp_00421f38;
extern u8 av1_g_004442a8[];

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define S8_AT(p, o) (*(s8 *)PS2_PTR((p) + (o)))
#define CFG(self) S32_AT(self, 0x65c)
#define CFG_FLAGS(self) S32_AT(CFG(self), 8)
/* Name string is present and not empty. */
#define HAS_NAME(s) ((s) != 0 && S8_AT(s, 0) != 0)

/* Runs the break/collect effects set up in the object's config: messages, animation, particles and sound. */
void func_0018F428(s32 self, s32 other) {
    if (CFG_FLAGS(self) & 0x30) {
        if (CFG_FLAGS(self) & 0x10) {
            av1_fn_002c3920(av1_g_004442a8, S32_AT(CFG(self), 0x24), S32_AT(CFG(self), 0x28), self, 0);
        }
        if (CFG_FLAGS(self) & 0x20) {
            av1_fn_0032ef68(self, S32_AT(CFG(self), 0x24), S32_AT(CFG(self), 0x28), other);
        }
    }
    if (CFG_FLAGS(self) & 0x100) {
        av1_fn_002dc8b8(self, 0.0f);
    }
    if (S32_AT(self, 0x66c) != 0) {
        av1_fn_002aa0b8(S32_AT(self, 0x66c));
        S32_AT(self, 0x66c) = 0;
    }
    if (CFG(self) != 0 && HAS_NAME(S32_AT(CFG(self), 0x14))) {
        av1_fn_002deb50(self + 0xc4, S32_AT(CFG(self), 0x14));
    }
    if (CFG(self) != 0 && HAS_NAME(S32_AT(CFG(self), 0x10))) {
        if ((CFG_FLAGS(self) & 0x100000) && (S32_AT(S32_AT(av1_gp_00421f38, 0x21c), 4) == 13 ||
                                             S32_AT(S32_AT(av1_gp_00421f38, 0x21c), 4) == 17)) {
            s32 cfg = CFG(self);
            ps2_u128 dir = PS2_LQ(PS2_PTR(other + 0x80));
            av1_fn_002a2f48(S32_AT(cfg, 0x10), self + 0x40, 0, 0, PS2_ADDR(&dir), 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        } else {
            av1_fn_002a2f48(S32_AT(CFG(self), 0x10), self + 0x40, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        }
    }
    if (CFG(self) != 0 && HAS_NAME(S32_AT(CFG(self), 0x18))) {
        av1_fn_00288230(S32_AT(CFG(self), 0x18), PS2_LQ(PS2_PTR(self + 0x40)), 0);
    }
}
