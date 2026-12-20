#include "ps2_types.h"

extern void av1_fn_00124080(s32 a0, s32 a1, s32 a2, f32 f12);
extern void av1_s9w1s4_fn_00124080(void *a0, s32 a1, s32 a2, f32 f12);

void av1_s9w1s4_00123fc8(void *arg0, f32 dt) {
    u8 *base = (u8 *)arg0;
    f32 *pf;
    s32 i;
    f32 val;

    if (dt == 0.0f) {
        return;
    }

    pf = (f32 *)(base + 4);
    for (i = 0x16; i >= 0; i--) {
        if (*pf > 0.0f) {
            val = *pf - dt;
            *pf = val;
            if (val < 0.0f) {
                *pf = 0.0f;
            }
        }
        pf += 2;
    }

    if (*(f32 *)(base + 0xBC) > 0.0f) {
        val = *(f32 *)(base + 0xBC) - dt;
        *(f32 *)(base + 0xBC) = val;
        if (val <= 0.0f) {
            *(f32 *)(base + 0xBC) = 0.0f;
            *(u8 *)(base + 0xC0) = 0;
            av1_s9w1s4_fn_00124080(arg0, 0, 0, 0.0f);
        }
    }
}
