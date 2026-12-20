#include "ps2_types.h"

extern u8 av1_s9w13s6_g_004265f8[];
extern u8 av1_s9w13s6_g_00426600[];
extern void av1_s9w13s6_fn_001d5eb0(u8 *a0);
extern void av1_s9w13s6_fn_001d8628(u8 *self);

struct av1_s9w13s6_pair8 {
    s32 a;
    s32 b;
};

void av1_s9w13s6_001e1218(u8 *arg0) {
    u8 *p4;
    u8 *sub1;
    u8 *sub2;
    struct av1_s9w13s6_pair8 tmp;
    s32 buf[4];
    u8 *a2;
    u8 *v1;

    sub1 = arg0 + 0x350;
    tmp = *(struct av1_s9w13s6_pair8 *)av1_s9w13s6_g_004265f8;
    p4 = arg0 + 0x10;
    *(u8 **)(sub1 + 8) = arg0;
    *(struct av1_s9w13s6_pair8 *)(arg0 + 0x35c) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x40c) = sub1;

    sub2 = arg0 + 0x368;
    tmp = *(struct av1_s9w13s6_pair8 *)av1_s9w13s6_g_00426600;
    *(u8 **)(sub2 + 8) = arg0;
    *(struct av1_s9w13s6_pair8 *)(arg0 + 0x374) = tmp;
    *(u8 **)(*(u8 **)arg0 + 0x410) = sub2;

    buf[0] = 0;
    a2 = *(u8 **)(*(u8 **)arg0 + 0x410);
    v1 = *(u8 **)(a2 + 4);
    (*(void (**)(u8 *, s32 *))(v1 + 0xc))(a2 + *(s16 *)(v1 + 8), buf);

    av1_s9w13s6_fn_001d8628(p4);
    av1_s9w13s6_fn_001d5eb0(arg0 + 0x13c);
    *(u8 **)(arg0 + 8) = p4;
    *(u8 **)(arg0 + 0xc) = p4;
}
