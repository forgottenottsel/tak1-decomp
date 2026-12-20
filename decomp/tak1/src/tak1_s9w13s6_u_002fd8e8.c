#include "ps2_types.h"

extern s32 av1_s9w13s6_fn_00381438(const char *s);
extern u8 av1_s9w13s6_g_004145f8[];
extern u8 av1_s9w13s6_g_0042b060[];
extern u8 av1_s9w13s6_g_0042b068[];
extern s32 av1_s9w13s6_fn_00212798(f32 v);
extern void av1_s9w13s6_fn_002c6b30(u8 *obj, const char *s, s32 len);
extern void av1_s9w13s6_fn_003821d0(char *buf, const char *fmt, s32 val);

struct av1_s9w13s6_entry {
    s32 type;
    f32 cor;
    f32 cog;
};

void av1_s9w13s6_002fd8e8(u8 *arg0, s32 arg1) {
    char buf[80];
    s32 off;

    off = arg1 * 12;
    av1_s9w13s6_fn_003821d0(buf, (const char *)av1_s9w13s6_g_004145f8, (*(struct av1_s9w13s6_entry **)(arg0 + 0x2c))[arg1].type);
    av1_s9w13s6_fn_002c6b30(*(u8 **)arg0, buf, av1_s9w13s6_fn_00381438(buf));
    av1_s9w13s6_fn_003821d0(buf, (const char *)av1_s9w13s6_g_0042b060, av1_s9w13s6_fn_00212798((*(struct av1_s9w13s6_entry **)(arg0 + 0x2c))[arg1].cor));
    av1_s9w13s6_fn_002c6b30(*(u8 **)arg0, buf, av1_s9w13s6_fn_00381438(buf));
    av1_s9w13s6_fn_003821d0(buf, (const char *)av1_s9w13s6_g_0042b068, av1_s9w13s6_fn_00212798((*(struct av1_s9w13s6_entry **)(arg0 + 0x2c))[arg1].cog));
    av1_s9w13s6_fn_002c6b30(*(u8 **)arg0, buf, av1_s9w13s6_fn_00381438(buf));
    (void)off;
}
