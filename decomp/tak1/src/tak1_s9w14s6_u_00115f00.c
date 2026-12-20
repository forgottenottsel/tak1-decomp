#include "ps2_types.h"

extern u8 av1_s9w14s6_g_00116cb8[];
extern u8 av1_s9w14s6_g_00116db0[];
extern u8 av1_s9w14s6_g_00420f08[];
extern s32 av1_s9w14s6_fn_0021f688(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2);

typedef struct {
    u16 f0;
    u16 f2;
    s32 f4;
} Av1Pair8;

void av1_s9w14s6_00115f00(u8 *arg0, Av1Pair8 arg1) {
    u8 *vtbl;

    vtbl = *(u8 **)(arg0 + 0x1A0);
    (*(void (**)(void *))(void *)(vtbl + 0x3CC))(arg0 + *(s16 *)(vtbl + 0x3C8));
    if (arg1.f2 == 0) {
        *(Av1Pair8 *)(arg0 + 0x49C7C) = *(Av1Pair8 *)av1_s9w14s6_g_00420f08;
    } else {
        *(Av1Pair8 *)(arg0 + 0x49C7C) = arg1;
    }
    *(s32 *)(arg0 + 0x49C78) = av1_s9w14s6_fn_0021f688(av1_s9w14s6_g_00116cb8, av1_s9w14s6_g_00116db0, 0, 0, 0x10000, 0x10000, 3);
}
