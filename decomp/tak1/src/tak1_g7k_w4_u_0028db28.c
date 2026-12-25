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

extern s32 av1_fn_003811d0(const char *s1, const char *s2);
extern s32 av1_fn_003831b8(const char *s);
extern u8 av1_g_00429a48[];
extern u8 av1_g_00429a50[];
extern u8 av1_g_00441200[];
extern u8 av1_g_0044122c[];
extern u8 av1_g_00441234[];
extern void av1_fn_0028dd98(s32 a0);
extern void av1_fn_0028de58(s32 a0);
extern void av1_fn_00380c84(void *dst, const void *src, s32 len);

struct State {
    u32 f0;
    u8 pad4[0x38];
    s32 status;
    u8 pad40[0x54];
    s32 err;
};

s32 func_0028DB28(void) {
    u8 *dst = OPENTAK_ADDR(av1_g_0044122c);
    u8 *base = dst - 0x2c;
    struct State *st;
    s32 len;

    __builtin_memcpy(dst, *(void **)(base + 0x18), 32);
    len = av1_fn_003831b8((const char *)dst);
    if (len != 0) {
        av1_fn_00380c84(dst, *(u8 **)(base + 0x18) + len, 0x20);
    }
    if ((*(u32 *)base & 4) == 0) {
        av1_fn_0028dd98(len + 0x20);
    } else if (((len + 0x20) & 0x1f) != 0) {
        av1_fn_0028dd98(len + 0x20);
    } else {
        av1_fn_0028de58(len + 0x20);
    }
    if (av1_fn_003811d0((const char *)av1_g_00441234, (const char *)av1_g_00429a48) != 0 &&
        av1_fn_003811d0((const char *)av1_g_00441234, (const char *)av1_g_00429a50) != 0) {
        *(s32 *)(av1_g_00441234 + 0x60) = 3;
        return 0;
    }
    st = (struct State *)av1_g_00441200;
    if (st->status != 0x100) {
        st->err = 3;
        return 0;
    }
    return 1;
}
