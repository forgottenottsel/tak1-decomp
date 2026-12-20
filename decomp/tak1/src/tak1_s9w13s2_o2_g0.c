#include "ps2_types.h"

extern u8 av1_s9w13s2_g_004442a8[];
extern void *av1_s9w13s2_fn_002be098(void);
extern void av1_s9w13s2_fn_001b93c0(void *a0, s32 a1);
extern void av1_s9w13s2_fn_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w13s2_fn_002c3920(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);

void av1_s9w13s2_0016a3f0(s32 a0) {
    void *obj;

    obj = av1_s9w13s2_fn_002be098();
    av1_s9w13s2_fn_001b93c0(obj, 0);
    av1_s9w13s2_fn_001c19a0(obj, 0x3D00, 1, 1, 0, 1);
    av1_s9w13s2_fn_002c3920(av1_s9w13s2_g_004442a8, 0xA00D1, 0, a0, 0);
    *(s32 *)((u8 *)obj + 0x294) = 3;
}
