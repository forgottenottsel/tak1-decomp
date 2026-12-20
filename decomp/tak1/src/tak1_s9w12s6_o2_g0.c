#include "ps2_types.h"

extern u8 av1_s9w12s6_g_00416c78[];
extern void *av1_s9w12s6_fn_00339598(void *);
extern void av1_s9w12s6_fn_00335988(void *);
extern void av1_s9w12s6_fn_00335de0(void *);
extern void av1_s9w12s6_fn_0033a858(void);
extern void av1_s9w12s6_fn_0033aaa8(void *, s32, f32);
extern void av1_s9w12s6_fn_0033b0f8(void *, s32, f32);
extern void av1_s9w12s6_fn_0033c630(void *, s32);
extern void av1_s9w12s6_fn_0033c838(void *, s32);
extern void av1_s9w12s6_fn_0033f410(void *);
extern void av1_s9w12s6_fn_0033f5a8(void *, void *);
extern void av1_s9w12s6_fn_00343a58(void *);

void *av1_s9w12s6_0033b5d0(void *arg0) {
    u8 *base;
    void *p1c0;
    void *p6100;
    void *p6300;
    void *pa6c0;
    void *pb0f0;

    base = (u8 *)arg0;
    p1c0 = base + 0x1c0;
    p6100 = base + 0x6100;
    p6300 = base + 0x6300;
    av1_s9w12s6_fn_0033a858();
    *(void **)(base + 0x1a0) = av1_s9w12s6_g_00416c78;
    av1_s9w12s6_fn_00343a58(p6100);
    av1_s9w12s6_fn_00335de0(p6300);
    pa6c0 = base + 0xa6c0;
    av1_s9w12s6_fn_00335988(pa6c0);
    av1_s9w12s6_fn_0033f410(base + 0xaf40);
    pb0f0 = base + 0xb0f0;
    av1_s9w12s6_fn_0033f410(pb0f0);
    av1_s9w12s6_fn_00339598(base + 0xb2b0);
    *(u32 *)(base + 0xb2a4) = 0x80000000U;
    *(s32 *)(base + 0xb2c4) = 0;
    *(s32 *)(base + 0xb2c8) = 0;
    *(s32 *)(base + 0xb330) = 0;
    *(s32 *)(base + 0xb334) = 0;
    *(s8 *)(base + 0x1b0) = 0;
    *(u32 *)(base + 0xb2f8) = 0x80000002U;
    *(f32 *)(base + 0xb304) = 0.0f;
    *(s32 *)(base + 0xb2ac) = 0;
    *(s32 *)(base + 0xb2a8) = 0;
    av1_s9w12s6_fn_0033c630(arg0, 1);
    av1_s9w12s6_fn_0033c838(arg0, 0);
    av1_s9w12s6_fn_0033f5a8(p1c0, p6100);
    av1_s9w12s6_fn_0033f5a8(p1c0, pb0f0);
    av1_s9w12s6_fn_0033f5a8(p1c0, pa6c0);
    av1_s9w12s6_fn_0033f5a8(p1c0, p6300);
    av1_s9w12s6_fn_0033aaa8(arg0, 0, 0.0f);
    av1_s9w12s6_fn_0033b0f8(arg0, 0, 0.0f);
    return arg0;
}
