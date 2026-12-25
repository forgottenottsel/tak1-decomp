#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_003e5700[];
extern void av1_fn_00254f38(void);
extern void av1_fn_00254f68(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern s32 av1_fn_002551e8(void *a0);
extern s32 av1_fn_00255310(void);
extern s32 av1_fn_0024de50(void);
extern void av1_fn_00256cf0(void);
extern void av1_fn_0024f660(void);
extern s32 av1_g_00428ad0;
extern u64 av1_g_003e58e0[];
extern void av1_fn_003949b0(void);
extern s32 av1_g_00428ad4;
extern u8 av1_g_00250258[];
extern void av1_fn_00223560(s32 val);
extern s32 av1_gp_00428ad0;
extern void av1_fn_0024cde8(void);
extern void av1_fn_00257b40(void);
extern void av1_fn_00394cb8(u32 v);
extern void av1_fn_00394bf8(void);

static inline u8 *GB(u8 *g) { return g; }
#define G(o) (*(u32 *)(GB(av1_g_003e5700) + (o)))

static inline void PUSH(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    n = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_g_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_gp_00428ad0 = n;
}

s32 func_0024FE10(void) {
    u8 buf[0x30];
    u64 d;
    s32 v;
    G(0xac) = 0x87654321;
    av1_fn_00254f38();
    switch (G(0x48)) {
    default: G(0x48) = 0x10; /* fallthrough */
    case 0x10: G(0x78) = 10; break;
    case 0x18: G(0x78) = 1; break;
    case 0x20: G(0x78) = 0; break;
    }
    switch (G(0x4c)) {
    default: G(0x4c) = 0x10; /* fallthrough */
    case 0x10: G(0x7c) = 10; break;
    case 0x18: G(0x7c) = 1; break;
    case 0x20: G(0x7c) = 0; break;
    }
    switch (G(0x44)) {
    default: G(0x44) = 0x20; /* fallthrough */
    case 0x20: G(0x80) = 0x30; break;
    case 0x10: G(0x80) = 0x3a; break;
    case 0x18: G(0x80) = 0x31; break;
    }
    av1_fn_00254f68(G(0x8c), G(0x90), G(0x8c), G(0x78), 1, buf);
    G(0x50) = av1_fn_002551e8(buf);
    av1_fn_00254f68(G(0), G(4), G(0), G(0x7c), 1, buf);
    G(0x54) = av1_fn_002551e8(buf);
    av1_fn_00254f68(G(0), G(4), G(0), G(0x80), 1, buf);
    G(0x5c) = av1_fn_002551e8(buf);
    v = av1_fn_00255310() + 1;
    G(0x60) = v;
    G(0x64) = v;
    G(0x68) = v;
    if (G(0x8c) == 0x200) G(0x9c) = 4; else G(0x9c) = 3;
    if (G(4) == 0xe0) {
        if (*(u8 *)(GB(av1_g_003e5700) + 0x74) == 0) {
            G(0xa0) = 0;
            G(0xa4) = 0xffffffe7U;
        } else if (*(u8 *)(GB(av1_g_003e5700) + 0x75) != 0) {
            G(0xa4) = 0;
            G(0xa0) = 0;
        } else {
            G(0xa4) = 0;
            G(0xa0) = 1;
        }
    } else {
        G(0xa0) = 0;
    }
    if (av1_fn_0024de50() == 0) return 0;
    av1_fn_00256cf0();
    av1_fn_0024f660();
    d = ((u64)(s64)(s32)G(0) << 16) | ((u64)(s64)(s32)G(4) << 48);
    G(0x70) = 0x4000;
    av1_g_003e58e0[0] = d;
    PUSH(d, 0x40);
    av1_fn_00223560(PS2_ADDR(av1_g_00250258));
    av1_fn_0024cde8();
    av1_fn_00257b40();
    av1_fn_00394cb8(0);
    av1_fn_00394bf8();
    av1_fn_003949b0();
    return 1;
}
