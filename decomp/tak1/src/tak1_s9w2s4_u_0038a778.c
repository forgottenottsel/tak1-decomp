#include "ps2_types.h"

extern u8 *av1_s9w2s4_fn_00389fc0(u8 *, s32);
extern void av1_s9w2s4_fn_0038a068(u8 *pool, u8 *blk);

u8 * av1_s9w2s4_0038a778(u8 *arg0, u8 *arg1, s32 k) {
    typedef struct {
        s32 f00;
        s32 k;
        s32 maxwds;
        s32 sign;
        s32 wds;
        u32 x[1];
    } BigInt;
    BigInt *b;
    BigInt *b1;
    s32 i, k1, n, n1;
    u32 *x, *x1, *xe, z;

    b = (BigInt *)arg1;
    n = k >> 5;
    k1 = b->k;
    n1 = n + b->wds + 1;
    for (i = b->maxwds; n1 > i; i <<= 1) {
        k1++;
    }
    b1 = (BigInt *)av1_s9w2s4_fn_00389fc0(arg0, k1);
    x1 = b1->x;
    for (i = 0; i < n; i++) {
        *x1++ = 0;
    }
    x = b->x;
    xe = x + b->wds;
    if ((k &= 0x1F) != 0) {
        k1 = 32 - k;
        z = 0;
        do {
            *x1++ = (*x << k) | z;
            z = *x++ >> k1;
        } while (x < xe);
        if ((*x1 = z) != 0) {
            ++n1;
        }
    } else {
        do {
            *x1++ = *x++;
        } while (x < xe);
    }
    b1->wds = n1 - 1;
    av1_s9w2s4_fn_0038a068(arg0, arg1);
    return (u8 *)b1;
}
