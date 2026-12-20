#include "ps2_types.h"

extern f32 av1_s9w2s5_fn_0037cb20(f32 x);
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

#define ONE     1.0f
#define HUGE    1.0e30f
#define PIO2_HI 1.5707962512969970703125f
#define PIO2_LO 7.54978941586159635335e-08f
#define PIO4_HI 0.78539818525314331055f
#define PS0     1.6666667163e-01f
#define PS1    -3.2556581497e-01f
#define PS2     2.0121252537e-01f
#define PS3    -4.0055535734e-02f
#define PS4     7.9153501429e-04f
#define PS5     3.4793309169e-05f
#define QS1    -2.4033949375e+00f
#define QS2     2.0209457874e+00f
#define QS3    -6.8828397989e-01f
#define QS4     7.7038154006e-02f

f32 av1_s9w2s5_0037dd78(f32 x) {
    f32 t = t;
    f32 w;
    f32 p;
    f32 q;
    f32 c;
    f32 r;
    f32 s;
    s32 hx;
    s32 ix;
    u32 iw;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix == 0x3F800000) {
        return x * PIO2_HI + x * PIO2_LO;
    } else if (ix > 0x3F800000) {
        return (x - x) / (x - x);
    } else if (ix < 0x3F000000) {
        if (ix >= 0x32000000) {
            t = x * x;
        } else if (HUGE + x > ONE) {
            return x;
        }
        p = t * (PS0 + t * (PS1 + t * (PS2 + t * (PS3 + t * (PS4 + t * PS5)))));
        q = ONE + t * (QS1 + t * (QS2 + t * (QS3 + t * QS4)));
        w = p / q;
        return x + x * w;
    }
    w = ONE - av1_s9w2s5_fn_0037cb20(x);
    t = w * 0.5f;
    p = t * (PS0 + t * (PS1 + t * (PS2 + t * (PS3 + t * (PS4 + t * PS5)))));
    q = ONE + t * (QS1 + t * (QS2 + t * (QS3 + t * QS4)));
    s = av1_s9w2s5_fn_0037f9d0(t);
    if (ix > 0x3F799999) {
        w = p / q;
        t = PIO2_HI - (2.0f * (s + s * w) - PIO2_LO);
    } else {
        w = s;
        GET_FLOAT_WORD(iw, w);
        SET_FLOAT_WORD(w, iw & 0xFFFFF000U);
        c = (t - w * w) / (s + w);
        r = p / q;
        p = 2.0f * s * r - (PIO2_LO - 2.0f * c);
        q = PIO4_HI - 2.0f * w;
        t = PIO4_HI - (p - q);
    }
    if (hx > 0) {
        return t;
    } else {
        return -t;
    }
}
