#include "ps2_types.h"
extern s32 av1_fn_00376710(void);
extern void av1_fn_0038b510(void *a0);
extern s32 av1_fn_0038b770(void *a0, s32 a1, s32 a2);
extern u8 av1_g_003e99c0[];
typedef struct {
    u32 lo:13;
    u32 ver:3;
    u32 hi:16;
} cfg_a_t;
typedef struct {
    u8 x:4;
    u8 b4:1;
    u8 b5:1;
    u8 b6:2;
} cfg_b_t;
u32 func_00376818(void)
{
    cfg_a_t a;
    cfg_b_t b;
    u32 r;
    if (av1_fn_00376710() != 0) {
        r = av1_g_003e99c0[6];
    } else {
        av1_fn_0038b510(&a);
        if (a.ver == 0) {
            r = 0;
        } else {
            av1_fn_0038b770(&b, 1, 1);
            r = b.b4;
        }
    }
    return r;
}
