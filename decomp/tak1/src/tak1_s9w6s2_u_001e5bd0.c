#include "ps2_types.h"

typedef struct S1e5bd0 {
    u32 a;
    u32 b;
} S1e5bd0;

extern u32 av1_s9w6s2_fn_002dcd88(u8 *a0, u8 *a1, u8 *a2);
extern u8 av1_s9w6s2_g_00426a78[];
extern u8 av1_s9w6s2_g_00426a80[];
extern u8 av1_s9w6s2_g_00426a88[];
extern u8 av1_s9w6s2_g_00426a90[];
extern u8 av1_s9w6s2_g_00426a98[];
extern u8 av1_s9w6s2_g_00426aa0[];
extern u8 av1_s9w6s2_g_00426ab0[];
extern void av1_s9w6s2_fn_001b3e18(u8 *a0);
extern void av1_s9w6s2_fn_001d3488(u8 *a0);
extern void av1_s9w6s2_fn_001dc450(u8 *p0);
extern void av1_s9w6s2_fn_001e0b78(u8 *p);
extern void av1_s9w6s2_fn_001e1c30(u8 *self);
extern void av1_s9w6s2_fn_001f2930(u8 *a0);
extern void av1_s9w6s2_fn_001f2fe8(u8 *arg0, u8 *arg1);
extern void av1_s9w6s2_fn_001f4590(u8 *self);
extern void av1_s9w6s2_fn_001fc730(u8 *self);
extern void av1_s9w6s2_fn_00204a90(u8 *a0);
extern void av1_s9w6s2_fn_002068b0(u8 *a0);

void av1_s9w6s2_001e5bd0(u8 *arg0) {
    S1e5bd0 tmp;
    u8 flag;
    u8 *cb;
    u8 *vt;
    u8 *s1;
    u8 *s2;
    u8 *s3;
    u8 *s4;
    u8 *s5;

    tmp = *(S1e5bd0 *)av1_s9w6s2_g_00426a78;
    s1 = arg0 + 0x11B0;
    *(u8 **)(s1 + 8) = arg0;
    *(S1e5bd0 *)(arg0 + 0x11BC) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x3F4) = s1;

    tmp = *(S1e5bd0 *)av1_s9w6s2_g_00426a80;
    s2 = arg0 + 0x1210;
    *(u8 **)(s2 + 8) = arg0;
    *(S1e5bd0 *)(arg0 + 0x121C) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x3F0) = s2;

    tmp = *(S1e5bd0 *)av1_s9w6s2_g_00426a88;
    s3 = arg0 + 0x1228;
    *(u8 **)(s3 + 8) = arg0;
    *(S1e5bd0 *)(arg0 + 0x1234) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x3F8) = s3;

    tmp = *(S1e5bd0 *)av1_s9w6s2_g_00426a90;
    s4 = arg0 + 0x1240;
    *(u8 **)(s4 + 8) = arg0;
    *(S1e5bd0 *)(arg0 + 0x124C) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x3FC) = s4;

    tmp = *(S1e5bd0 *)av1_s9w6s2_g_00426a98;
    s5 = arg0 + 0x1258;
    *(u8 **)(s5 + 8) = arg0;
    *(S1e5bd0 *)(arg0 + 0x1264) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x414) = s5;

    flag = 1;
    cb = *(u8 **)(*(u8 **)arg0 + 0x414);
    vt = *(u8 **)(cb + 4);
    ((void (*)(u8 *, u8 *))(size_t)(*(u32 *)(vt + 0xC)))(cb + *(s16 *)(vt + 8), &flag);
    av1_s9w6s2_fn_001f2fe8(arg0 + 0xE8, *(u8 **)arg0 + 0x2A8);
    av1_s9w6s2_fn_001e1c30(arg0 + 0x320);
    av1_s9w6s2_fn_001fc730(arg0 + 0x510);
    av1_s9w6s2_fn_00204a90(arg0 + 0x650);
    av1_s9w6s2_fn_001f4590(arg0 + 0x870);
    av1_s9w6s2_fn_002068b0(arg0 + 0x958);
    av1_s9w6s2_fn_001b3e18(arg0 + 0xA40);
    av1_s9w6s2_fn_001e0b78(arg0 + 0xB60);
    av1_s9w6s2_fn_001d3488(arg0 + 0xC5C);
    av1_s9w6s2_fn_001dc450(arg0 + 0xDD4);
    av1_s9w6s2_fn_001f2930(arg0 + 0xED4);
    *(s8 *)(arg0 + 0x1148) = 0;
    *(s32 *)(arg0 + 0xFD0) = 0;
    *(s32 *)(arg0 + 0xFD4) = 0;
    *(s32 *)(arg0 + 0xFD8) = 0;
    *(s32 *)(arg0 + 0xFC4) = 3;
    av1_s9w6s2_fn_002dcd88(*(u8 **)arg0, av1_s9w6s2_g_00426aa0, arg0 + 0x10D0);
    av1_s9w6s2_fn_002dcd88(*(u8 **)arg0, av1_s9w6s2_g_00426ab0, arg0 + 0x10D1);
    *(s32 *)(arg0 + 0x10C8) = 0;
    *(s32 *)(arg0 + 0xFE4) = 0;
    *(s32 *)(arg0 + 0x1160) = 0;
}
