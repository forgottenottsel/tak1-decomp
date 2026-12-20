#include "ps2_types.h"

struct Av1Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

extern s32 av1_s9w13s2_fn_001145e8(u8 *a0);
extern u8 av1_s9w13s2_g_00420c50[];
extern void av1_s9w13s2_fn_001194f8(void *a0);
extern void av1_s9w13s2_fn_002503c8();
extern void av1_s9w13s2_fn_002503f0(s32 a0);
extern void av1_s9w13s2_fn_00335120(void *a0);

s32 av1_s9w13s2_0010f420(void *a0) {
    u8 *base;
    u8 *sub;
    struct Av1Color4 c;

    base = (u8 *)a0 + 0x48000;
    *(u8 *)(base + 0x2063) = 0xff;
    *(u8 *)(base + 0x2060) = 0;
    *(u8 *)(base + 0x2061) = 0;
    *(u8 *)(base + 0x2062) = 0;
    sub = (u8 *)a0 + 0x10;
    c = *(struct Av1Color4 *)(base + 0x2060);
    ((void (*)(struct Av1Color4))av1_s9w13s2_fn_002503c8)(c);
    av1_s9w13s2_fn_002503f0(1);
    av1_s9w13s2_fn_00335120(av1_s9w13s2_g_00420c50);
    av1_s9w13s2_fn_001194f8(sub);
    av1_s9w13s2_fn_001145e8(sub);
    return 1;
}
