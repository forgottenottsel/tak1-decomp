#include "ps2_types.h"

extern f32 av1_s9w2s5_fn_0037f9d0(f32 x);

typedef union {
    f32 value;
    s32 bits;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d) \
    do { \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.bits; \
    } while (0)

#define SET_FLOAT_WORD(d, i) \
    do { \
        ieee_float_shape_type sf_u; \
        sf_u.bits = (i); \
        (d) = sf_u.value; \
    } while (0)

#define ONE      1.0f
#define PI_HI    3.141592502593994140625f
#define PI_FULL  3.14159274101257324219f
#define PIO2_HI  1.5707962512969970703125f
#define PIO2_LO  7.54978941586159635335e-08f
#define PIO2_SUM 1.57079637050628662109375f
#define PS0      1.6666667163e-01f
#define PS1     -3.2556581497e-01f
#define PS2      2.0121252537e-01f
#define PS3     -4.0055535734e-02f
#define PS4      7.9153501429e-04f
#define PS5      3.4793309169e-05f
#define QS1     -2.4033949375e+00f
#define QS2      2.0209457874e+00f
#define QS3     -6.8828397989e-01f
#define QS4      7.7038154006e-02f

f32 av1_s9w2s5_0037d948(f32 x) {
    f32 z;
    f32 p;
    f32 q;
    f32 r;
    f32 w;
    f32 s;
    f32 c;
    f32 df;
    s32 hx;
    s32 ix;
    u32 idf;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix == 0x3F800000) {
        if (hx > 0) {
            return 0.0f;
        } else {
            return PI_FULL;
        }
    } else if (ix > 0x3F800000) {
        return (x - x) / (x - x);
    }
    if (ix < 0x3F000000) {
        if (ix <= 0x23000000) {
            return PIO2_SUM;
        }
        z = x * x;
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = ONE + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        r = p / q;
        return PIO2_HI - (x - (PIO2_LO - x * r));
    } else if (hx < 0) {
        z = (ONE + x) * 0.5f;
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = ONE + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        s = av1_s9w2s5_fn_0037f9d0(z);
        r = p / q;
        w = r * s - PIO2_LO;
        return PI_HI - 2.0f * (s + w);
    } else {
        z = (ONE - x) * 0.5f;
        s = av1_s9w2s5_fn_0037f9d0(z);
        df = s;
        GET_FLOAT_WORD(idf, df);
        SET_FLOAT_WORD(df, idf & 0xFFFFF000U);
        c = (z - df * df) / (s + df);
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = ONE + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        r = p / q;
        w = r * s + c;
        return 2.0f * (df + w);
    }
}
