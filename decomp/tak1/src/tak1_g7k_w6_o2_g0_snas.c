#include "ps2_types.h"

extern u8 g_00426E98[];
extern void func_00288208(const char *name, s32 a1, u8 *handle, f32 f0, f32 f1);
extern void func_00288480(u8 *obj);

void func_001F8DB0(u8 *self, f32 x, f32 y) {
    u8 *obj;

    if (x < -0.2f || x > 0.2f) {
        *((f32 *)(*((u8 **)(self + 0xC)) + 0xC0)) = x * *((f32 *)(*((u8 **)(self + 0xC)) + 0x60));
    } else {
        *((f32 *)(*((u8 **)(self + 0xC)) + 0xC0)) = 0.0f;
    }

    if (self[0x104] == 0 && self[0x8] == 0) {
        if (y > 0.2f) {
            if (*((s32 *)(self + 0x108)) != 0 && *((s32 *)(self + 0x10C)) != 0) {
                func_00288480(self + 0x10C);
            }
            *((s32 *)(self + 0x108)) = 0;
            obj = *((u8 **)(self + 0xC));
            if ((*((u8 **)(obj + 0xAC)))[0x6B0] != 0) {
                *((f32 *)(obj + 0xC4)) = ((y - 0.2f) * *((f32 *)(obj + 0x6C)) - (1.0f - y) * *((f32 *)(obj + 0x70))) * 1.25f;
            } else {
                *((f32 *)(obj + 0xC4)) = (*((f32 *)(obj + 0x64)) * (y - 0.2f)) * 1.25f;
            }
        } else if (y < -0.2f) {
            if (*((s32 *)(self + 0x108)) != 2 && *((s32 *)(self + 0x10C)) == 0) {
                func_00288208((const char *)g_00426E98, *((s32 *)self), self + 0x10C, 1.0f, 0.0f);
            }
            *((s32 *)(self + 0x108)) = 2;
            obj = *((u8 **)(self + 0xC));
            if ((*((u8 **)(obj + 0xAC)))[0x6B0] != 0) {
                *((f32 *)(obj + 0xC4)) = ((y + 0.2f) * *((f32 *)(obj + 0x74)) - (y + 1.0f) * *((f32 *)(obj + 0x70))) * 1.25f;
            } else {
                *((f32 *)(obj + 0xC4)) = (*((f32 *)(obj + 0x68)) * (y + 0.2f)) * 1.25f;
            }
        } else {
            if (*((s32 *)(self + 0x108)) != 1 && *((s32 *)(self + 0x10C)) != 0) {
                func_00288480(self + 0x10C);
            }
            *((s32 *)(self + 0x108)) = 1;
            obj = *((u8 **)(self + 0xC));
            if ((*((u8 **)(obj + 0xAC)))[0x6B0] != 0) {
                *((f32 *)(obj + 0xC4)) = -*((f32 *)(obj + 0x70));
            } else {
                *((f32 *)(obj + 0xC4)) = 0.0f;
            }
        }
    } else {
        if (*((s32 *)(self + 0x108)) != 1 && *((s32 *)(self + 0x10C)) != 0) {
            func_00288480(self + 0x10C);
        }
        *((s32 *)(self + 0x108)) = 1;
        obj = *((u8 **)(self + 0xC));
        if ((*((u8 **)(obj + 0xAC)))[0x6B0] != 0) {
            *((f32 *)(obj + 0xC4)) = -*((f32 *)(obj + 0x70));
        } else {
            *((f32 *)(obj + 0xC4)) = 0.0f;
        }
    }
}
