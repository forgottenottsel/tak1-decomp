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

extern s32 av1_gp_0042c8d0;
extern u8 av1_g_0042c8d4[];
extern void av1_fn_001e72b8(s32 a0);
extern void av1_fn_00206b30(s32 a0);

void func_002069F8(s32 a0) {
    s32 *temp_a1;

    temp_a1 = *(s32 **)((u8 *)(*(void **)(OPENTAK_I2P(u8 *, a0) + 0x9C)) + 0xFF0);
    if (temp_a1 != NULL) {
        if ((*temp_a1 & (*(s32 *)av1_g_0042c8d4)) != av1_gp_0042c8d0) {
            *(s32 **)(OPENTAK_I2P(u8 *, a0) + 0xD8) = NULL;
        } else {
            *(s32 **)(OPENTAK_I2P(u8 *, a0) + 0xD8) = temp_a1;
        }
    } else {
        *(s32 **)(OPENTAK_I2P(u8 *, a0) + 0xD8) = NULL;
    }
    av1_fn_00206b30(a0);
    av1_fn_001e72b8(OPENTAK_P2I(s32, *(void **)(OPENTAK_I2P(u8 *, a0) + 0x9C)));
}
