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

extern u8 av1_g_0045d9e8[];
extern s32 av1_fn_0038b890(s32 a0, void *a1);

struct args_003905a0 {
    u32 a;
    s32 b;
    s32 c;
    u32 d;
};

s32 func_003905A0(u16 a0, s32 a1, s32 a2) {
    struct args_003905a0 buf;
    buf.a = a0;
    buf.b = a1;
    buf.c = a2;
    buf.d = OPENTAK_P2I(u32, av1_g_0045d9e8) | 0x20000000;
    return av1_fn_0038b890(1, &buf);
}
