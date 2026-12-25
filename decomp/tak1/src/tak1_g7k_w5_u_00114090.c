#include "ps2_types.h"

extern u8 *av1_gp_00420f04;
extern u8 av1_g_00406ee8[];
extern u8 av1_g_00420f08[];
extern void *av1_fn_001138d8(void *arg0);
extern void *av1_fn_0033b5d0(void *a0);
extern void *av1_fn_0033d468(void *a0);
extern void *av1_fn_0033f410(void *a0);
extern void av1_fn_0033f5a8(void *a0, void *a1);
extern void *av1_fn_00343a58(void *a0);

typedef struct {
    u8 raw[8];
} U8x8;

u8 *func_00114090(u8 *a0) {
    u8 *p;
    u8 *cur;

    av1_fn_0033f410(a0);
    *(u8 **)(a0 + 0x1a0) = av1_g_00406ee8;
    av1_fn_0033d468(a0 + 0x1b0);
    av1_fn_0033d468(a0 + 0x6a30);
    av1_fn_0033b5d0(a0 + 0xd2b0);
    av1_fn_001138d8(a0 + 0x185f0);
    av1_fn_0033b5d0(a0 + 0x3e570);
    av1_fn_00343a58(a0 + 0x498b0);
    av1_fn_0033f410(a0 + 0x49ab0);

    p = a0 + 0x48000;
    *(s32 *)(p + 0x1c78) = 0;
    *(s32 *)(p + 0x1c70) = 0;
    *(U8x8 *)(p + 0x1c7c) = *(U8x8 *)av1_g_00420f08;
    *(s32 *)(p + 0x1c74) = 0;

    if (av1_gp_00420f04 == 0) {
        av1_gp_00420f04 = a0;
    } else {
        cur = av1_gp_00420f04;
        while (*(u8 **)(cur + 0x49c70) != 0) {
            cur = *(u8 **)(cur + 0x49c70);
        }
        *(u8 **)(cur + 0x49c70) = a0;
    }

    av1_fn_0033f5a8(a0, a0 + 0x6a30);
    av1_fn_0033f5a8(a0, a0 + 0x1b0);
    av1_fn_0033f5a8(a0, a0 + 0x498b0);
    av1_fn_0033f5a8(a0, a0 + 0xd2b0);
    av1_fn_0033f5a8(a0, a0 + 0x185f0);
    av1_fn_0033f5a8(a0, a0 + 0x3e570);
    return a0;
}
