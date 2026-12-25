#include "ps2_types.h"

extern s16 av1_fn_00373ad8(u8 *d, s32 mode);
extern s32 av1_fn_0036fe00(u8 *a0, s32 a1, s32 a2);
extern s32 av1_fn_0036ffa8(u8 *a0);
extern s32 av1_fn_00372990(void *p);
extern s32 av1_fn_00374080(u8 *a0);
extern u32 av1_fn_00373e48(u8 *d, s32 n);
extern u8 av1_g_003e9800[];
extern u8 av1_g_003e9840[];
extern u8 av1_g_0041d7d8[];
extern u8 av1_g_0041d868[];
extern void av1_fn_003701d0(void *ctx, const char *fmt, u32 val);
extern void av1_fn_00370208(void *ctx, const char *msg);
extern void av1_fn_003703a8(u8 *a0);
extern void av1_fn_00370730(u8 *a0, u32 a1, u8 *a2);
extern void av1_fn_003735d8(s32 *p, s32 shift, s32 delta, s32 off, s32 flag);
extern void av1_fn_00373950(u32 *ctx, u32 cmd);
extern void av1_fn_00373980(u8 *ctx);
extern void av1_fn_00374258(u8 *a0);

s32 func_0036FB78(u8 *a0) {
    u8 *ctx = *((u8 **)(a0 + 0x40));
    s32 ret = 0;
    s32 marker = 1;

    *((s32 *)(ctx + 0x0)) = 0;
    if ((*((s32 *)(ctx + 0xd8)) & 0x3f) != 0) {
        av1_fn_003701d0(ctx, (const char *)av1_g_0041d7d8, *((u32 *)(ctx + 0xd8)));
        return -1;
    }
    *((s32 *)(ctx + 0x820)) = 0;
    while (!*((s32 *)(ctx + 0x0))) {
        if (ret != -1) {
            do {
                marker = av1_fn_00374080(ctx);
            } while (marker != 0 &&
                     *((s32 *)(ctx + 0x174)) != *((s32 *)(ctx + 0xd4)) &&
                     *((s32 *)(ctx + 0x848)) != 0);
        }
        switch (marker) {
            case 0:
                av1_fn_0036ffa8(a0);
                *((s32 *)(ctx + 0x0)) = 1;
                break;
            case 1:
                *((s32 *)(ctx + 0xa8)) = 0;
                *((s32 *)(ctx + 0xa4)) = 0;
                *((s32 *)(ctx + 0xa0)) = 0;
                ret = av1_fn_0036fe00(a0, 0, *((s32 *)(ctx + 0x94)));
                *((s32 *)(ctx + 0xa0)) += 1;
                break;
            case 2:
                ret = av1_fn_0036fe00(a0, *((s32 *)(ctx + 0xa4)), *((s32 *)(ctx + 0x98)));
                *((s32 *)(ctx + 0xa4)) += 1;
                break;
            case 3:
            case 4:
                ret = av1_fn_0036fe00(a0, *((s32 *)(ctx + 0xa8)), *((s32 *)(ctx + 0x9c)));
                *((s32 *)(ctx + 0xa8)) += 1;
                break;
        }
        if (*((s32 *)(ctx + 0x820)) != 0) {
            break;
        }
    }
    return 1;
}
void func_00370280(u8 *self) {
    u32 v;
    *(u32 *)(self + 0xd4) = 0;
    v = av1_fn_00373e48(self, 0x20);
    *(u32 *)(self + 0x124) = v >> 20;
    *(u32 *)(self + 0x128) = (v >> 8) & 0xfff;
    if (*(s32 *)(self + 0x128) > 2800) {
        av1_fn_00370208(self, (const char *)av1_g_0041d868);
    }
    v = av1_fn_00373e48(self, 0x1e);
    *(u32 *)(self + 0x134) = v >> 12;
    *(u32 *)(self + 0x138) = (v >> 1) & 0x3ff;
    if ((*(u32 *)(self + 0x840) = av1_fn_00373e48(self, 1)) != 0) {
        av1_fn_00373980(self);
        av1_fn_00373950((u32 *)self, 0x50000000);
        av1_fn_00373980(self);
    } else {
        av1_fn_00370730(self, 0x50000000, av1_g_003e9800);
    }
    if ((*(u32 *)(self + 0x844) = av1_fn_00373e48(self, 1)) != 0) {
        av1_fn_00373980(self);
        av1_fn_00373950((u32 *)self, 0x58000000);
        av1_fn_00373980(self);
    } else {
        av1_fn_00370730(self, 0x58000000, av1_g_003e9840);
    }
    av1_fn_00374258(self);
    av1_fn_003703a8(*(u8 **)(self + 0x858));
}
void func_00373800(u8 *a0, s32 *a1, s32 *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    s16 delta;
    u32 off;

    delta = av1_fn_00373ad8(a0, 2);
    if (a3 != 0 && delta != 0) {
        off = av1_fn_00373e48(a0, a3);
    } else {
        off = 0;
    }
    av1_fn_003735d8(a1, a3, delta, (s32)off, t3);
    if (t1 != 0) {
        a2[0] = av1_fn_00372990(a0);
    }

    delta = av1_fn_00373ad8(a0, 2);
    if (t0 != 0 && delta != 0) {
        off = av1_fn_00373e48(a0, t0);
    } else {
        off = 0;
    }
    if (t2 != 0) {
        a1[1] >>= 1;
    }
    av1_fn_003735d8(&a1[1], t0, delta, (s32)off, t3);
    if (t2 != 0) {
        a1[1] <<= 1;
    }
    if (t1 != 0) {
        a2[1] = av1_fn_00372990(a0);
    }
}
