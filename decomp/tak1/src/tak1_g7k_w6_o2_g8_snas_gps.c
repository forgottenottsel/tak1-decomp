#include "ps2_types.h"

extern f32 av1_g_0042b860;
extern s32 av1_fn_001c19a0(u8 *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern s32 av1_fn_002a8b38(u32 id);
extern s32 av1_fn_002a8ba0(u32 id);
extern s32 av1_fn_002b2da0(u32 a0);
extern s32 av1_fn_002c0900(void *self, void **out, const char *name);
extern s32 av1_fn_002c6370(s32 a0, const s8 *a1, s32 a2);
extern s32 av1_gp_00425f2c;
extern s32 av1_gp_00426074;
extern u8 av1_g_003e3f88[];
extern u8 av1_g_00426178[];
extern u8 av1_g_004261d0[];
extern u8 av1_g_00426208[];
extern u8 av1_g_00426218[];
extern u8 av1_g_00426228[];
extern u8 av1_g_004350c8[];
extern u8 av1_g_00437778[];
extern u8 av1_gp_00426078;
extern void *av1_fn_00288340(u32 a0);
extern void av1_fn_00100240(u8 *self);
extern void av1_fn_00100340(u8 *a0, s32 a1);
extern void av1_fn_00100bf0(u8 *a0, u8 *a1);
extern void av1_fn_001b9458(u8 *p, u8 *v);
extern void av1_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_fn_002712c0(u8 *a0);
extern void av1_fn_00287fb8(const char *name, u32 *out);
extern void av1_fn_00288480(u8 *obj);

void func_001D1F70(u8 *self) {
    void *out;
    s32 i;

    *(self + 0xf45) = 0;
    *(self + 0xf58) = 0;
    *(self + 0xf50) = 0;
    av1_fn_002712c0(av1_g_00437778);

    *(self + 0xff8) = 0;
    *((s32 *)(self + 0xffc)) = 0;
    *((s32 *)(self + 0x1000)) = 0;
    *((s32 *)(self + 0x1004)) = 0;
    *((s32 *)(self + 0x1008)) = 0;
    *((s32 *)(self + 0x100c)) = 0;
    av1_fn_00288480(self + 0xf7c);

    *(self + 0xf5d) = 0;
    if (av1_fn_002c0900(*(void **)(*(u8 **)(*(u8 **)self + 0xa4) + 0xc), &out, (const char *)av1_g_004261d0) != 0) {
        *(self + 0xf5d) = 1;
    }

    *((f32 *)(self + 0x1040)) = av1_g_0042b860 * 60.0f;
    *((s32 *)(self + 0x1044)) = 0;
    *((f32 *)(self + 0xfcc)) = 0.25f;
    *((f32 *)(self + 0xfd0)) = 20.0f;
    {
        u8 *sub = self + 0x1050;
        u8 *vtbl;
        av1_fn_00100340(sub, 0);

        *(sub + 0x50) = 1;
        {
            s32 vx = *((s32 *)(self + 0x102c));
            s32 vy = *((s32 *)(self + 0x1030));
            s32 vz = *((s32 *)(self + 0x1034));
            *((s32 *)(sub + 0x58)) = vx;
            *((s32 *)(sub + 0x5c)) = vy;
            *((s32 *)(sub + 0x60)) = vz;
        }

        av1_gp_00426078 = 0;
        *((s32 *)(self + 0x1024)) = 0;
        *((s32 *)(self + 0xff0)) = 0;

        if (*((u32 *)(*(u8 **)self + 0x42cc)) != 0) {
            av1_fn_002a8b38(*((u32 *)(*(u8 **)self + 0x42cc)));
        }
        if (*((u32 *)(*(u8 **)self + 0x42d0)) != 0) {
            av1_fn_002a8ba0(*((u32 *)(*(u8 **)self + 0x42d0)));
        }

        *((s32 *)(self + 0xf54)) = av1_fn_002c6370(av1_gp_00425f2c, (const s8 *)av1_g_00426208, -1);

        if (av1_fn_00288340(*((u32 *)(self + 0xf74))) == 0) {
            av1_fn_00287fb8((const char *)av1_g_00426218, (u32 *)(self + 0xf74));
        }
        if (av1_fn_00288340(*((u32 *)(self + 0xf78))) == 0) {
            av1_fn_00287fb8((const char *)av1_g_00426228, (u32 *)(self + 0xf78));
        }

        av1_fn_001be1d8(*(u8 **)self, av1_g_00426178, 0, 0);
        av1_fn_001b9458(*(u8 **)self, self + 8);

        vtbl = *(u8 **)(self + 4);
        (__extension__ (void (*)(u8 *))(*(void **)(vtbl + 0xfc)))(self + *((s16 *)(vtbl + 0xf8)));

        av1_fn_001c19a0(*(u8 **)self, 0x101, 1, 1, 0, 1);

        *(self + 0xf5c) = 1;
        *(*(u8 **)self + 0x380) = 1;
        av1_fn_00100240(sub);
        *((f32 *)(sub + 0x24)) = 1.0f;
        av1_fn_00100bf0(sub, av1_g_003e3f88);
    }
    *((u8 **)(self + 0x11e0)) = av1_g_003e3f88;

    for (i = 6; i >= 0; i--) {
        ((u32 *)av1_g_004350c8)[i] = 0;
    }

    if (av1_gp_00426074 != 0) {
        av1_fn_002b2da0((u32)av1_gp_00426074);
    }
    av1_gp_00426074 = 0;
}
