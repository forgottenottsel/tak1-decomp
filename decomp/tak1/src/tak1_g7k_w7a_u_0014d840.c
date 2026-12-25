#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042820c;
extern u8 av1_g_00422e60[];
extern u8 av1_g_00422e70[];
extern u8 av1_g_00422e80[];
extern u8 av1_g_004442a8[];
extern void av1_fn_002273c0(s32 a0, ps2_u128 a1, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16);
extern void av1_fn_00288230(const char *s, ps2_u128 pos, s32 a2);
extern void av1_fn_002a2f48(const char *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, f32 f12, f32 f13, f32 f14, f32 f15);
extern void av1_fn_002c3920(void *a0, s32 a1, void *a2, s32 a3, s32 a4);

typedef struct HitParam {
    ps2_u128 pos;
    f32 r0;
    f32 r1;
    f32 r2;
    u8 flag;
} HitParam;

s32 func_0014D840(u8 *a0, f32 f12) {
    if (*(f32 *)(a0 + 0xd8) > 0.0f) {
        *(f32 *)(a0 + 0xd8) -= f12;
        if (*(f32 *)(a0 + 0xd8) <= 0.0f) {
            HitParam hp;
            av1_fn_002a2f48((const char *)av1_g_00422e60, a0 + 0x10, a0 + 0x40,
                            0, 0, 0, 0, -1, 0,
                            0.0f, *(f32 *)(a0 + 0xd0), 1.0f, 1.0f);
            hp.pos = *(ps2_u128 *)(a0 + 0x10);
            hp.r0 = *(f32 *)(a0 + 0xd0);
            hp.r1 = hp.r0 + hp.r0;
            hp.r2 = 0.2f;
            hp.flag = 1;
            av1_fn_002c3920(av1_g_004442a8, 0x30016, &hp, 0, 0);
            av1_fn_002273c0(av1_g_0042820c, *(ps2_u128 *)(a0 + 0x10),
                            *(f32 *)(a0 + 0xd0), *(f32 *)(a0 + 0xd0) * 0.25f,
                            20.0f, 5.0f, 15.0f);
            if (*(f32 *)(a0 + 0xd0) > 0.9f) {
                av1_fn_00288230((const char *)av1_g_00422e70, *(ps2_u128 *)(a0 + 0x10), 0);
            } else {
                av1_fn_00288230((const char *)av1_g_00422e80, *(ps2_u128 *)(a0 + 0x10), 0);
            }
            return 0;
        }
    }
    return 1;
}
