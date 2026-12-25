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
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_0030bf08(s32 a0, s32 a1, s32 a2, f32 f12);

void func_00305E18(s32 a0, s32 a1) {
    ps2_u128 v;
    s32 obj = *(s32 *)(OPENTAK_I2P(u8 *, a0) + 0xc8);
    f32 y = av1_fn_002be0f8(a0, a1);
    #if !defined(__mips__)
    v = PS2_U128_ZERO;
    #endif
    PS2_VU0J_SETI_K(y, v, y);
    av1_fn_0030bf08(obj, PS2_ADDR(&v), 2, 0.0f);
}
