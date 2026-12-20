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

extern u8 *av1_fn_002be098(void);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

void func_0016DD40(s32 a0, s32 a1) {
    u8 *v = av1_fn_002be098();
    s32 p = *(s32 *)(v + 0x1FD4);
    if (p == OPENTAK_P2I(s32, (v + 0x1FE0))) {
        p = *(u8 *)(OPENTAK_I2P(u8 *, p) + 0x1B0);
    } else {
        p = 0;
    }
    av1_fn_002bdf98(a0, a1, p);
}
