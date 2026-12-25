#include "ps2_types.h"

extern s16 av1_fn_00373ad8(u8 *d, s32 mode);
extern s32 av1_fn_003727a0(void *a0);
extern s32 av1_fn_00372e80(void *a0, s32 a1);
extern u32 av1_fn_00373c50(u8 *d, s32 nbits);
extern u8 av1_g_0041da40[];
extern u8 av1_g_0041da78[];
extern void av1_fn_003701d0(void *ctx, const char *fmt, u32 val);
extern void av1_fn_00370208(void *ctx, const char *msg);
extern void av1_fn_003717a8(void *a0, s32 a1);
extern void av1_fn_00373980(void *ctx);
extern void av1_fn_00373d58(u8 *d, u32 cmd);

s32 func_00372B38(u8 *a0) {
    s32 inc = 0;
    s32 again;
    do {
        u32 code = (u32)av1_fn_00373ad8(a0, 0);
        switch (code) {
        case 0x22:
            again = 1;
            break;
        case 0x23:
            again = 1;
            inc += 0x21;
            break;
        case 0: {
            u32 v = av1_fn_00373c50(a0, 0xb);
            if (*(s32 *)(a0 + 0x848) != 0 && v == 0xf) {
                av1_fn_00373d58(a0, 0xb);
                again = 1;
                break;
            }
            av1_fn_003701d0(a0, (const char *)av1_g_0041da40, code);
            *(s32 *)(a0 + 0x11c) = 1;
            return 1;
        }
        default:
            inc += (s32)code;
            again = 0;
            break;
        }
    } while (again);
    return inc;
}
s32 func_00372C48(u8 *a0) {
    s32 size;
    s32 ret;

    *(s32 *)(a0 + 0x810) = 0;
    *(s32 *)(a0 + 0x814) = 0;
    size = *(s32 *)(a0 + 0x12c) * *(s32 *)(a0 + 0x130);
    if (*(s32 *)(a0 + 0x174) != 3) {
        size >>= 1;
    }

    do {
        ret = av1_fn_00372e80(a0, size);
    } while (ret == 1 || ret == 3);

    av1_fn_00373980(a0);
    if (av1_fn_003727a0(a0) == 0) {
        ret = 2;
    }

    while (((*(volatile u32 *)0x1000d400) >> 8) & 1) {
    }

    if (ret == 0) {
        av1_fn_003717a8(a0, *(s32 *)(a0 + 0x810) == 0);
    }
    if (ret == 1 || ret == 2) {
        av1_fn_00370208(a0, (const char *)av1_g_0041da78);
    }
    return ret == 0;
}
