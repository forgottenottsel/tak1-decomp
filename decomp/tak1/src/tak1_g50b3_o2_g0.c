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

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_002d5500(s32 a0, u8 *a1, u8 *a2, s32 a3, s32 a4);
extern s32 av1_fn_002d5688(s32 a0, u8 *a1, u8 *a2, s32 a3, s32 a4);
extern s32 av1_fn_003538e8(const s32 *p0);
extern s32 av1_fn_00353ee0(s32 a0, s32 a1, s32 a2);
extern s32 av1_g_00440f30[];
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

s32 av1_g50_001e2b40(void *a0) {
    u8 *p0 = *(u8 **)a0;
    u8 *p1 = *(u8 **)(p0 + 0x3e48);
    s32 st = *(s32 *)(p1 + 0x318);
    u8 *p;
    u8 *q;
    u8 *r;
    s16 id;
    if (st != 0 && st != 2 && st != 1) {
        return 0;
    }
    p = *(u8 **)a0;
    q = *(u8 **)(p + 0xa4);
    r = *(u8 **)(q + 0xf0);
    id = *(s16 *)(r + 0xa);
    if (id == 0x3900 || id == 0x3a00 || id == 0x3b00) {
        return 0;
    }
    return 1;
}
void av1_g50_002adbc8(void) {
    if (av1_g_00440f30[0] != 0) {
        av1_fn_0021d098(av1_g_00440f30[0]);
    }
    if (av1_g_00440f30[0x24 / 4] != 0) {
        av1_fn_0021d098(av1_g_00440f30[0x24 / 4]);
    }
    if (av1_g_00440f30[0x38 / 4] != 0 && av1_g_00440f30[0x38 / 4] != av1_g_00440f30[0x60 / 4]) {
        av1_fn_0021d098(av1_g_00440f30[0x38 / 4]);
    }
    if (av1_g_00440f30[0x60 / 4] != 0) {
        av1_fn_0021d098(av1_g_00440f30[0x60 / 4]);
    }
    av1_fn_00380e38(av1_g_00440f30, 0, 0xa0);
}
void av1_g50_002d3318(u8 *a0, u8 *a1, s32 a2) {
    s32 obj = 0;
    s32 *node = 0;
    s32 prev;
    switch (*(s32 *)(a0 + 8)) {
    case 0:
        obj = av1_fn_002d5500(av1_fn_0021d158(0xa0), a1, a1 + 0x48, *(s32 *)(a1 + 0x40), a2);
        break;
    case 1:
        obj = av1_fn_002d5688(av1_fn_0021d158(0x90), a1, a1 + 0x48, *(s32 *)(a1 + 0x40), 0);
        break;
    }
    {
        s32 n = av1_fn_0021d158(8);
        node = OPENTAK_I2P(s32 *, n);
    }
    prev = *(s32 *)(a0 + 0xc);
    *(s32 **)(a0 + 0xc) = node;
    node[0] = obj;
    node[1] = prev;
}
s32 av1_g50_00350760(s32 a0, s32 a1) {
    s32 out = 0;
    s32 obj = *(s32 *)(OPENTAK_I2P(u8 *, a0) + 0x20);
    s32 vt = *(s32 *)(OPENTAK_I2P(u8 *, obj) + 0x20);
    s32 off = *(s16 *)(OPENTAK_I2P(u8 *, vt) + 0x98);
    s32 (*fn)(s32, s32, s32 *) = *(s32 (**)(s32, s32, s32 *))(OPENTAK_I2P(u8 *, vt) + 0x9c);
    s32 res = fn(obj + off, a1, &out);
    if (res != 0) {
        s32 res2 = av1_fn_00353ee0(*(s32 *)(OPENTAK_I2P(u8 *, a0) + 0x24), a0, res);
        if (res2 != 0) {
            return av1_fn_003538e8(OPENTAK_I2P(const s32 *, res2));
        }
    }
    return 0;
}
