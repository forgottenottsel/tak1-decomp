#include "ps2_types.h"

extern void func_0026DF90(void *self, void *node);
extern void func_0026D3D0(void *self, void *node);
extern void func_0021D2B8(void *a0);

static inline void list_remove(u8 *list, u8 *n) {
    if (*(u8 **)(list + 0x00) == n) {
        *(u8 **)(list + 0x00) = *(u8 **)(n + 0x84);
    } else {
        *(u8 **)(*(u8 **)(n + 0x80) + 0x84) = *(u8 **)(n + 0x84);
    }
    if (*(u8 **)(list + 0x04) == n) {
        *(u8 **)(list + 0x04) = *(u8 **)(n + 0x80);
    } else {
        *(u8 **)(*(u8 **)(n + 0x84) + 0x80) = *(u8 **)(n + 0x80);
    }
    *(u8 **)(n + 0x80) = 0;
    *(u8 **)(n + 0x84) = 0;
    *(s32 *)(list + 0x0c) = *(s32 *)(list + 0x0c) - 1;
}

void func_0026CBC0(void *a0) {
    u8 *p = (u8 *)a0;
    u8 *n;
    while ((n = *(u8 **)(p + 0x2c0)) != 0) {
        func_0026DF90(p, n);
    }
    while ((n = *(u8 **)(p + 0x2a4)) != 0) {
        func_0026D3D0(p, n);
    }
    *(s32 *)(p + 0x2a0) = 0;
    while ((n = *(u8 **)(p + 0x00)) != 0) {
        list_remove(p, n);
        func_0021D2B8(n);
    }
    *(s32 *)(p + 0x10) = 0;
}
