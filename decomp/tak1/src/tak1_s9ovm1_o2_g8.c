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

extern s32 av1_s9ovm1_fn_00381908(s32, s32, s32);
extern u8 *av1_s9ovm1_gp_0042b7fc;
extern void av1_s9ovm1_fn_00331278(s32 arg0);

void av1_s9ovm1_00331230(s32 arg0, s32 arg1) {
    av1_s9ovm1_fn_00381908(OPENTAK_P2I(s32, av1_s9ovm1_gp_0042b7fc), arg0, arg1);
    *(av1_s9ovm1_gp_0042b7fc + arg1) = 0;
    av1_s9ovm1_fn_00331278(OPENTAK_P2I(s32, av1_s9ovm1_gp_0042b7fc));
}
