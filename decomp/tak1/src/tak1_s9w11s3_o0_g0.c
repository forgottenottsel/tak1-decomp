#include "ps2_types.h"

extern s32 av1_s9w11s3_fn_00218490(s32, s32, s32, s32);
extern s32 av1_s9w11s3_fn_0021a658(s32);
extern s32 av1_s9w11s3_g_003e53cc;
extern u8 av1_s9w11s3_fn_0021b4b8(s32, void *, s32);
extern u8 av1_s9w11s3_fn_0021eef0(s32);
extern u8 av1_s9w11s3_g_0040d7f8[];
extern void av1_s9w11s3_fn_002174f0(u8 *, s32);
extern void av1_s9w11s3_fn_0021a138(void);
extern void av1_s9w11s3_fn_002215a0(s32);

u8 av1_s9w11s3_0021a1d0(void) {
    u8 ok;

    ok = 1;
    if (av1_s9w11s3_g_003e53cc != 0) {
        ok = av1_s9w11s3_fn_0021eef0(av1_s9w11s3_g_003e53cc);
        if (ok == 0) {
            av1_s9w11s3_fn_0021a138();
            return (u8)((s32)ok + 0);
        }
    }
    return (u8)((s32)ok + 0);
}
s32 av1_s9w11s3_0021b2b8(register u8 *a0, s32 a1, s32 a2, s32 a3) {
    u8 ok;

    if ((u8)((a3 & 1) + 0) != 0) {
        ok = av1_s9w11s3_fn_0021b4b8(av1_s9w11s3_fn_0021a658(a1), a0 + 4, a3);
        if (ok != 0) {
            *(s32 *)a0 = 2;
        }
    } else {
        *(s32 *)(a0 + 4) = av1_s9w11s3_fn_00218490(0, a1, 0, a3);
        if (*(s32 *)(a0 + 4) == 0) {
            ok = 0;
        } else {
            ok = 1;
            *(s32 *)a0 = 1;
        }
    }
    if (ok != 0) {
        return 1;
    } else {
        av1_s9w11s3_fn_002174f0(av1_s9w11s3_g_0040d7f8, a1);
        av1_s9w11s3_fn_002215a0(a2);
        return 0;
    }
}
