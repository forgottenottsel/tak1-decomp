#include "ps2_types.h"

extern u8 av1_s9w14s2_g_004060c0[];
extern u8 av1_s9w14s2_g_00434930[];
extern void av1_s9w14s2_fn_0033f410(void *a0);
extern void av1_s9w14s2_fn_00343a58(void *a0);

void * av1_s9w14s2_0010e9e0(void *arg0, s32 arg1, s32 arg2) {
    s32 i;
    u8 *p;

    *(s32 *)((u8 *)arg0 + 4) = arg1;
    *(s32 *)((u8 *)arg0 + 8) = arg2;
    *(u8 **)arg0 = av1_s9w14s2_g_004060c0;
    av1_s9w14s2_fn_00343a58((u8 *)arg0 + 0x20);
    av1_s9w14s2_fn_0033f410((u8 *)arg0 + 0x220);
    av1_s9w14s2_fn_0033f410((u8 *)arg0 + 0x3D0);
    p = (u8 *)arg0 + 0x580;
    i = 2;
    do {
        i -= 1;
        av1_s9w14s2_fn_0033f410(p);
        p += 0x1B0;
    } while (i != -1);
    av1_s9w14s2_fn_0033f410((u8 *)arg0 + 0xA90);
    av1_s9w14s2_fn_0033f410((u8 *)arg0 + 0xC40);
    av1_s9w14s2_fn_0033f410((u8 *)arg0 + 0xDF0);
    av1_s9w14s2_g_00434930[0x15] = 0;
    return arg0;
}
