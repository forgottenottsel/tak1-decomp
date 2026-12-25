#include "ps2_types.h"

extern s32 func_0038e098(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 sp0);
extern s32 func_0038fb48(void);
extern s32 func_0038fc48(void);
extern u8 g_0045d740[];
extern u8 g_0045d940[];
extern void func_00380c84(void *dst, const void *src, s32 n);
extern void func_00381908(void *dst, const void *src, s32 n);

s32 func_0038FD20(const void *a0, s32 a1, const void *a2, s32 *a3, s32 t0) {
    s32 ret;

    if (func_0038fb48() < 0) {
        return (s32)0xffff0000U;
    }
    if (func_0038fc48() != 0) {
        return (s32)0xfffefffcU;
    }

    func_00381908(g_0045d740 + 8, a0, 0xfc);
    g_0045d740[0x103] = 0;

    if (a2 != (const void *)0) {
        if (a1 >= 0xfd) {
            __builtin_memcpy(g_0045d740 + 0x104, a2, 0xfc);
            *(s32 *)g_0045d740 = 0xfc;
        } else {
            func_00380c84(g_0045d740 + 0x104, a2, a1);
            *(s32 *)g_0045d740 = a1;
        }
    } else {
        g_0045d740[0x104] = 0;
        *(s32 *)g_0045d740 = 0;
    }

    ret = func_0038e098(g_0045d940, t0, 0, g_0045d740, 0x200, g_0045d740, 8, 0, 0);
    if (ret < 0) {
        return (s32)0xfffeffffU;
    } else {
        s32 out = *(s32 *)(g_0045d740 + 4);
        ret = *(s32 *)g_0045d740;
        *a3 = out;
        return ret;
    }
}
