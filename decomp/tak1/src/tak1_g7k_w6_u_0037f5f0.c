#include "ps2_types.h"

extern f32 av1_fn_0037cb20(f32 x);
extern s32 av1_fn_0037fb08(f32 *x, f32 *y, s32 e0, s32 nx, s32 prec, const s32 *ipio2);
extern u8 av1_g_0041e430[];
extern u8 av1_g_0041e748[];

#define GET_FLOAT_WORD(iv, fv)              \
    do {                                    \
        union { f32 _f; s32 _i; } _u;       \
        _u._f = (fv);                       \
        (iv) = _u._i;                       \
    } while (0)

#define GET_FLOAT_UWORD(iv, fv)             \
    do {                                    \
        union { f32 _f; u32 _i; } _u;       \
        _u._f = (fv);                       \
        (iv) = _u._i;                       \
    } while (0)

#define SET_FLOAT_WORD(fv, iv)              \
    do {                                    \
        union { f32 _f; s32 _i; } _u;       \
        _u._i = (iv);                       \
        (fv) = _u._f;                       \
    } while (0)

s32 func_0037F5F0(f32 *y, f32 x) {
    f32 z, w, t, r, fn;
    f32 tx[3];
    s32 e0, i, nx, n, ix, hx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;

    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = 0.0f;
        return 0;
    }
    if (ix <= 0x4016cbe3) {
        if (hx > 0) {
            z = x - 1.5707855224609375e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - 1.0804334124259185e-05f;
                y[1] = (z - y[0]) - 1.0804334124259185e-05f;
            } else {
                z -= 1.0804273188114166e-05f;
                y[0] = z - 6.07709993438732e-11f;
                y[1] = (z - y[0]) - 6.07709993438732e-11f;
            }
            return 1;
        } else {
            z = x + 1.5707855224609375e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z + 1.0804334124259185e-05f;
                y[1] = (z - y[0]) + 1.0804334124259185e-05f;
            } else {
                z += 1.0804273188114166e-05f;
                y[0] = z + 6.07709993438732e-11f;
                y[1] = (z - y[0]) + 6.07709993438732e-11f;
            }
            return -1;
        }
    }
    if (ix <= 0x43490f80) {
        u32 iw;
        t = av1_fn_0037cb20(x);
        n = (s32)(t * 0.6366198062896729f + 0.5f);
        fn = (f32)n;
        r = t - fn * 1.5707855224609375e+00f;
        w = fn * 1.0804334124259185e-05f;
        if (n < 32) {
            const u8 *tab = av1_g_0041e748;
            s32 idx = n - 1;
            if ((s32)((u32)ix & 0xffffff00u) != *(const s32 *)((idx << 2) + tab)) {
                y[0] = r - w;
                goto recompute_done;
            }
        }
        {
            s32 high = (ix >> 23);
            y[0] = r - w;
            GET_FLOAT_UWORD(iw, y[0]);
            i = high - (s32)((iw >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * 1.0804273188114166e-05f;
                r = t - w;
                w = fn * 6.07709993438732e-11f - ((t - r) - w);
                y[0] = r - w;
                GET_FLOAT_UWORD(iw, y[0]);
                i = high - (s32)((iw >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * 6.077094383272197e-11f;
                    r = t - w;
                    w = fn * 6.123234262925839e-17f - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
    recompute_done:
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        }
        return n;
    }
    if (ix >= 0x7f800000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    e0 = (ix >> 23) - 134;
    SET_FLOAT_WORD(z, ix - (e0 << 23));
    for (i = 0; i < 2; i++) {
        tx[i] = (f32)(s32)z;
        z = (z - tx[i]) * 256.0f;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == 0.0f) {
        nx--;
    }
    n = av1_fn_0037fb08(tx, y, e0, nx, 2, (const s32 *)av1_g_0041e430);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
