#include "ps2_types.h"

extern void av1_s9w6s4_fn_0022b5c0(u8 *, u8 *, u8 *, f32 *, s32, f32, s32, s32, s32);
extern u8 *av1_s9w6s4_g_004283ac;
extern u8 av1_s9w6s4_g_00429fc8[];
extern u8 av1_s9w6s4_g_00429fd8[];
extern u8 av1_s9w6s4_g_00429fe8[];
extern u8 av1_s9w6s4_g_00429ff8[];
extern u8 av1_s9w6s4_g_0042a008[];
extern u8 av1_s9w6s4_g_0042a018[];
extern void av1_s9w6s4_fn_0022ad28(u8 *a0, u8 *a1, u8 *a2);
extern void av1_s9w6s4_fn_0022af58(u8 *self, u8 *key);

struct S2c55 {
    u8 pad0[4];
    f32 arr[6];
    f32 f1c;
    f32 arr2[6];
};

void av1_s9w6s4_002c55c0(u8 *arg0, u8 *arg1) {
    struct S2c55 *s = (struct S2c55 *)arg0;
    s32 i;
    f32 *p;
    f32 temp_f0;

    s->f1c = -0.1f;
    av1_s9w6s4_fn_0022ad28(av1_s9w6s4_g_004283ac, arg1, arg1);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_00429fc8, &s->arr[0], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_00429fd8, &s->arr[1], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_00429fe8, &s->arr[2], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_00429ff8, &s->arr[3], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_0042a008, &s->arr[4], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022b5c0(av1_s9w6s4_g_004283ac, arg1, av1_s9w6s4_g_0042a018, &s->arr[5], 0, 1.0f, 0, -1, 0);
    av1_s9w6s4_fn_0022af58(av1_s9w6s4_g_004283ac, arg1);
    p = &s->arr[1];
    for (i = 5; i >= 0; i--) {
        temp_f0 = (*p) * s->arr[0];
        *p = temp_f0;
        p[6] = temp_f0 * temp_f0;
        p++;
    }
}
