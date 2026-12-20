#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern s32 av1_m2c_c1_fn_002b88a8(u8 *, s32, s32);
extern s32 av1_m2c_c1_fn_002be098(u8 *, s32);
extern void av1_m2c_c1_fn_002b8838(u8 *ctx_p, s32 slot, s32 idx);
extern void av1_m2c_c1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

s32 av1_m2c_c1_002fef68(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = (*(void **)((u8 *)(arg0) + (0xFC)));
    temp_s2 = (*(s32 *)((u8 *)(temp_v0) + (0x10)));
    temp_s1 = (*(s32 *)((u8 *)(temp_v0) + (0xC)));
    av1_m2c_c1_fn_002bdf98(OPENTAK_P2I(s32, arg0), 3, arg2);
    av1_m2c_c1_fn_002b8838(arg0, 3, arg1);
    av1_m2c_c1_fn_002b88a8(arg0, 3, 1);
    (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0xFC)))) + (0xC))) = temp_s1;
    (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0xFC)))) + (0x10))) = temp_s2;
    temp_s0 = av1_m2c_c1_fn_002be098(arg0, 3);
    if ((arg3 != 0) && (temp_s0 != -1)) {
        temp_v0_2 = (*(void **)((u8 *)(arg0) + (0xFC)));
        (*(s8 *)((u8 *)(temp_v0_2) + (8))) = -1;
        (*(s8 *)((u8 *)(temp_v0_2) + (9))) = -1;
        av1_m2c_c1_fn_002b8838(arg0, 3, temp_s0);
    }
    return temp_s0;
}
