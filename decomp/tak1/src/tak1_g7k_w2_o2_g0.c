#include "ps2_types.h"

extern s32 av1_fn_003535e0(void *a0);
extern s32 av1_fn_003536e0(void *p0);
extern s32 av1_fn_00385298(const s8 *s1, const s8 *s2);
extern s32 func_00385298(const char *s1, const char *s2);
extern void *av1_fn_003543e0(void *a0, void *a1);
extern void *av1_fn_00354400(void *a0, void *a1, void *a2);
extern void *func_002743a0(s32 a0, void *a1);
extern void func_002583e0(u8 *a0, s32 a1, s16 a2, u8 a3, u8 a4, u8 a5, s32 a6, u8 a7);

void *func_00273928(void *a0) {
    u8 *self = (u8 *)a0;
    u8 *node = (u8 *)func_002743a0(*(s32 *)self, a0);

    if (node != 0) {
        u8 *sub = node + 0x4c;
        u8 *src = self + 0xc;
        s32 f3c = *(s32 *)(self + 0x3c);
        *(s32 *)(sub + 8) = 0;
        *(s32 *)(sub + 4) = f3c;
        func_002583e0(sub, 0, *(s16 *)(src + 6), src[8], src[0xa], src[0xb], 1, src[9]);
        *(s32 *)(node + 0x70) = *(s32 *)(self + 0xc);
        {
            u8 *list = self + 0x40;
            if (*(s32 *)list == 0) {
                *(u8 **)(list + 4) = node;
                *(u8 **)list = node;
                *(s32 *)(node + 0x7c) = 0;
                *(s32 *)(node + 0x80) = 0;
            } else {
                *(s32 *)(node + 0x7c) = 0;
                *(s32 *)(node + 0x80) = *(s32 *)(list + 4);
                *(u8 **)(*(u8 **)(list + 4) + 0x7c) = node;
                *(u8 **)(list + 4) = node;
            }
            (*(s32 *)(list + 0xc))++;
        }
    }
    return node;
}
s32 func_002D2FC8(void *a0, const char *a1, u32 a2) {
    u8 **slot = (u8 **)((u8 *)a0 + 8);
    s32 i;

    for (i = 0; i < 0x20; i++, slot++) {
        u8 *entry = *slot;
        if (entry != 0 && (a2 & *(u32 *)(entry + 4)) != 0) {
            u8 *node = *(u8 **)(entry + 0xc);
            while (node != 0) {
                if (func_00385298(a1, *(const char **)(*(u8 **)node + 4)) == 0) {
                    return *(s32 *)node;
                }
                node = *(u8 **)(node + 4);
            }
        }
    }
    return 0;
}
u8 *func_0034EF40(u8 *self, const s8 *a1) {
    s32 i;
    for (i = 0; i < *(s32 *)(self + 8); i++) {
        u8 *e = *(u8 **)(self + 4) + i * 0x4c;
        if (av1_fn_00385298(a1, (const s8 *)e) == 0 && *(s32 *)(*(u8 **)(self + 4) + i * 0x4c + 0x44) >= 0) {
            *(s32 *)(*(u8 **)(self + 4) + i * 0x4c + 0x40) = *(s32 *)self;
            return *(u8 **)(self + 4) + i * 0x4c;
        }
    }
    return (u8 *)0;
}
void func_00350A88(u8 *a0) {
    if (*(s32 *)(a0 + 0x28) == 1) {
        s32 ok = 1;
        void *item = av1_fn_003543e0(*(void **)(a0 + 0x24), a0);
        while (item != 0 && ok) {
            if (!av1_fn_003536e0(item) && !av1_fn_003535e0(item)) {
                ok = 0;
            }
            item = av1_fn_00354400(*(void **)(a0 + 0x24), a0, item);
        }
        if (ok) {
            *(s32 *)(a0 + 0x28) = 2;
        }
    }
}
