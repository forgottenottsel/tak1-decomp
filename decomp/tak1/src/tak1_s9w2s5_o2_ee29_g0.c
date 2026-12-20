#include "ps2_types.h"

extern s32 av1_fn_0036f010(void *ctx);
extern s32 av1_fn_00375e88(const u64 *p, s32 bits);
extern s32 av1_fn_00375f40(void *p, s32 mode);
extern s32 av1_fn_00375f90(void *p);
extern s32 av1_s9w2s5_fn_0036f010(void *ctx, void *arg1);
extern s32 av1_s9w2s5_fn_00375e88(const u64 *p, s32 bits);
extern s32 av1_s9w2s5_fn_00375f40(void *p, s32 mode);
extern s32 av1_s9w2s5_fn_00375f90(void *p);

s32 av1_s9w2s5_0036eec0(void *arg0, void *arg1) {
    s32 *out;
    u32 a;
    s32 b;
    u32 c;
    u32 count;
    u32 i;

    out = (s32 *)arg1;
    av1_s9w2s5_fn_00375f40(arg0, 0x22);
    a = (u32)av1_s9w2s5_fn_00375f40(arg0, 3);
    av1_s9w2s5_fn_00375f90(arg0);
    b = av1_s9w2s5_fn_00375f40(arg0, 0xF);
    av1_s9w2s5_fn_00375f90(arg0);
    c = (u32)av1_s9w2s5_fn_00375f40(arg0, 0xF);
    av1_s9w2s5_fn_00375f90(arg0);
    out[0] = av1_s9w2s5_fn_00375f40(arg0, 9);
    av1_s9w2s5_fn_00375f40(arg0, 0x1E);
    count = (u32)av1_s9w2s5_fn_00375f40(arg0, 3);
    out[2] = (s32)((a >> 2) & 1U);
    out[1] = (s32)((a << 0x1E) | ((u32)b << 0xF) | c);
    for (i = 0; i < count; i++) {
        av1_s9w2s5_fn_00375f40(arg0, 8);
    }
    if (av1_s9w2s5_fn_00375e88((const u64 *)arg0, 0x20) == 0x1BB) {
        out[3] = 1;
        av1_s9w2s5_fn_0036f010(arg0, arg1);
    } else {
        out[3] = 0;
    }
    return 1;
}
