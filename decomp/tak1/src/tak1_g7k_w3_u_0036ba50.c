#include "ps2_types.h"

extern s32 g_003e7b90;
extern s32 g_003e7bac;
extern u8 g_003e8d80[];
extern u8 g_003e95c8[];
extern u8 g_0041d2e8[];
extern u8 g_0041d308[];
extern s32 func_0036b2c0(s32 a0);
extern void func_0038b480(s32 a0);
extern void func_0038d258(const char *fmt, ...);
extern s32 func_0038e098(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, u8 *t1, s32 t2, s32 t3, s32 s0);

struct u64p_0036ba50 {
    u64 v;
} __attribute__((packed));

s32 func_0036BA50(struct u64p_0036ba50 *a0) {
    if (func_0036b2c0(0xf) == 0) {
        return 0;
    }
    if (g_003e7b90 > 0) {
        func_0038d258((const char *)g_0041d2e8);
    }
    if (func_0038e098(g_003e95c8, 1, 0, 0, 0, g_003e8d80, 0x10, 0, 0) < 0) {
        func_0038b480(g_003e7bac);
        return 0;
    }
    *a0 = *(struct u64p_0036ba50 *)((unsigned long)(g_003e8d80 + 4) | 0x20000000UL);
    if (g_003e7b90 > 0) {
        func_0038d258((const char *)g_0041d308);
    }
    {
        s32 ret = *(s32 *)((unsigned long)g_003e8d80 | 0x20000000UL);
        func_0038b480(g_003e7bac);
        return ret;
    }
}
