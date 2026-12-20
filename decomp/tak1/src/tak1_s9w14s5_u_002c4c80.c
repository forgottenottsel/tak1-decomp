#include "ps2_types.h"

struct Pair_2c4c80 {
    s32 a;
    s32 b;
};

extern u8 av1_s9w14s5_g_00444350[];
extern u8 av1_s9w14s5_g_00411078[];
extern void *av1_s9w14s5_g_004283ac;
extern void *av1_s9w14s5_fn_002c4b80(u8 *a0, s32 a1, s32 a2);
extern void av1_s9w14s5_fn_0022a780(void *a0, u8 *fmt, ...);
extern u8 *av1_s9w14s5_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_s9w14s5_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w14s5_fn_00288920(void *s0, void *s1, s32 s2);
extern void av1_s9w14s5_fn_00285138(void *a0, void *a1, void *a2, s32 a3);
extern s32 av1_s9w14s5_fn_002889e8(const s32 *p0);
extern s32 av1_s9w14s5_fn_002c2328(s32 a0, s32 a1);
extern void av1_s9w14s5_fn_0028e6a0(u8 *obj, void *out);
extern void av1_s9w14s5_fn_002ae3e8(void *a0, s32 a1, s32 a2);

s32 av1_s9w14s5_002c4c80(void *arg0, s32 arg1) {
    struct Pair_2c4c80 *p;
    struct Pair_2c4c80 local_p;
    u8 *obj;
    s32 v;

    (void)arg0;
    p = (struct Pair_2c4c80 *)av1_s9w14s5_fn_002c4b80(av1_s9w14s5_g_00444350, arg1, 0);
    if (p == 0) {
        av1_s9w14s5_fn_0022a780(av1_s9w14s5_g_004283ac, av1_s9w14s5_g_00411078, arg1);
    }
    local_p = *p;
    obj = av1_s9w14s5_fn_0021ca78(0x1d0, 0x10, 0);
    av1_s9w14s5_fn_00380e38(obj, 0, 0x1d0);
    av1_s9w14s5_fn_00288920(obj, 0, 1);
    av1_s9w14s5_fn_00285138(&local_p, obj, obj + 0xb0, 1);
    v = av1_s9w14s5_fn_002889e8((const s32 *)obj);
    if (v != 0) {
        *(s32 *)(obj + 0x174) = av1_s9w14s5_fn_002c2328(1, v);
    }
    av1_s9w14s5_fn_0028e6a0(obj, &local_p);
    av1_s9w14s5_fn_002ae3e8(obj, 0, 0);
    return (s32)(size_t)obj;
}
