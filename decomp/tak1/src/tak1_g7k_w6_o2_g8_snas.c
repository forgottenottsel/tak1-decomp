#include "ps2_types.h"

extern f32 func_00349948(u8 *self);
extern f32 func_003499A0(u8 *self);
extern f32 g_0043F9BC[];
extern u8 *gp_00421628;
extern u8 *gp_0042B988;
extern void func_00349910(u8 *self, f32 v);
extern void func_00349968(u8 *self, f32 v);

void func_0013E0B0(u8 *self) {
    f32 dt;
    f32 target;
    f32 val;
    f32 speed;
    f32 scale;

    if (*((u32 *)(self + 0x392C)) == 0) {
        return;
    }

    dt = g_0043F9BC[0];
    if (dt == 0.0f) {
        return;
    }

    if (*((u32 *)(self + 0x392C)) & 1) {
        scale = *((f32 *)(gp_00421628 + 0xF4));
        speed = ((1.0f - *((f32 *)(self + 0x3930))) * scale) * 2.0f;
        val = func_003499A0(gp_0042B988) - speed * dt;
        target = *((f32 *)(self + 0x3930)) * scale;
        if (val <= target) {
            *((u32 *)(self + 0x392C)) = (*((u32 *)(self + 0x392C)) & ~1U) | 2U;
            val = target;
        }
        func_00349968(gp_0042B988, val);
    }

    if (*((u32 *)(self + 0x392C)) & 8) {
        scale = *((f32 *)(gp_00421628 + 0xF0));
        speed = ((1.0f - *((f32 *)(self + 0x3934))) * scale) * 2.0f;
        val = func_00349948(gp_0042B988) - speed * dt;
        target = *((f32 *)(self + 0x3934)) * scale;
        if (val <= target) {
            *((u32 *)(self + 0x392C)) = (*((u32 *)(self + 0x392C)) & ~8U) | 0x10U;
            val = target;
        }
        func_00349910(gp_0042B988, val);
    }

    if ((*((u32 *)(self + 0x392C)) & 0x1B) != 0 && *((s32 *)(gp_0042B988 + 0x148)) == 0) {
        if (*((u32 *)(self + 0x392C)) & 3) {
            *((u32 *)(self + 0x392C)) = (*((u32 *)(self + 0x392C)) & ~3U) | 4U;
        }
        if (*((u32 *)(self + 0x392C)) & 0x18) {
            *((u32 *)(self + 0x392C)) = (*((u32 *)(self + 0x392C)) & ~0x18U) | 0x20U;
        }
    }

    if (*((u32 *)(self + 0x392C)) & 4) {
        scale = *((f32 *)(gp_00421628 + 0xF4));
        speed = ((1.0f - *((f32 *)(self + 0x3930))) * scale) * 2.0f;
        val = func_003499A0(gp_0042B988) + speed * dt;
        if (val >= scale) {
            *((u32 *)(self + 0x392C)) &= ~4U;
            val = scale;
        }
        func_00349968(gp_0042B988, val);
    }

    if (*((u32 *)(self + 0x392C)) & 0x20) {
        scale = *((f32 *)(gp_00421628 + 0xF0));
        speed = ((1.0f - *((f32 *)(self + 0x3934))) * scale) * 2.0f;
        val = func_00349948(gp_0042B988) + speed * dt;
        if (val >= scale) {
            *((u32 *)(self + 0x392C)) &= ~0x20U;
            val = scale;
        }
        func_00349910(gp_0042B988, val);
    }
}
