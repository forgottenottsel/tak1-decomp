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

extern s32 av1_m2c_c1_fn_0021d158(s32);
extern s32 av1_m2c_c1_fn_0022a418(s32);
extern s32 av1_m2c_c1_fn_002d79b0(u8 *);
extern s32 av1_m2c_c1_fn_002d8758(u8 *);
extern s32 av1_m2c_c1_fn_002dae18(s32);
extern s32 av1_m2c_c1_fn_00348710(s32);
extern s32 av1_m2c_c1_g_004283ac;
extern s32 av1_m2c_c1_g_0042a8fc;
extern s32 av1_m2c_c1_g_0042b988;
extern u8 *av1_m2c_c1_gp_0042a8f8;
extern u8 av1_m2c_c1_g_00413158[];
extern void * av1_m2c_c1_fn_002d84d0(u8 *a0);

u8 *av1_m2c_c1_002d7548(u8 *arg0) {
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    u8 *temp_s1;

    temp_s2 = OPENTAK_P2I(s32, arg0 + 0x100);
    temp_s3 = OPENTAK_P2I(s32, arg0 + 0xF0);
    av1_m2c_c1_fn_002d84d0(arg0);
    temp_s1 = arg0 + 0x2DC;
    (*(s32 **)((u8 *)(arg0) + (4))) = (s32 *)(av1_m2c_c1_g_00413158);
    av1_m2c_c1_fn_002dae18(temp_s3);
    av1_m2c_c1_fn_00348710(temp_s2);
    av1_m2c_c1_fn_002d8758(temp_s1);
    av1_m2c_c1_fn_002d79b0(arg0 + 0xC);
    (*(s32 *)((u8 *)(arg0) + (8))) = 0;
    av1_m2c_c1_g_0042a8fc = temp_s3;
    av1_m2c_c1_g_0042b988 = temp_s2;
    av1_m2c_c1_gp_0042a8f8 = temp_s1;
    temp_v0 = av1_m2c_c1_fn_0022a418(av1_m2c_c1_fn_0021d158(0x28));
    (*(s32 *)((u8 *)(arg0) + (0x2D4))) = temp_v0;
    av1_m2c_c1_g_004283ac = temp_v0;
    (*(s32 *)((u8 *)(arg0) + (0x2D8))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x378))) = 0;
    return arg0;
}
