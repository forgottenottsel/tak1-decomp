#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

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

struct S_2bce68 {
    u8 pad[0xf0];
    s32 arr[1]; /* u8 * */
};

s32 av1_g50_002bce68(struct S_2bce68 *a0, s32 a1, s32 **a2) {
    u8 *obj = (u8 *)PS2_PTR(a0->arr[a1]);
    s32 idx;
    void (*fn)(struct S_2bce68 *, s32, s32);
    if (obj != 0 && *(s32 *)(*(u8 **)(obj + 0x1c) + 0x38) != 0) {
        *a2 += 1;
    }
    idx = **a2;
    *a2 += 1;
    fn = (OPENTAK_I2P(void (**)(struct S_2bce68 *, s32, s32), (*(s32 *)(obj + 0x20))))[idx];
    if (fn != 0) {
        fn(a0, a1, (OPENTAK_I2P(s32 *, (*(s32 *)(obj + 0x24))))[idx]);
    }
    return 0;
}
