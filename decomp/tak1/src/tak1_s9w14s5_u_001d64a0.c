#include "ps2_types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec16_1d64a0 __attribute__((aligned(16)));

typedef void (*Vfn_1d64a0)(void *, void *);

void av1_s9w14s5_001d64a0(u8 *arg0) {
    u8 *obj = *(u8 **)(*(u8 **)(arg0 + 0x9c) + 0x380);
    if (obj != 0) {
        f32 m3[9];
        Vec16_1d64a0 v16;
        f32 *d;

        (*(Vfn_1d64a0 *)(*(u8 **)(obj + 0x30) + 0x1dc))(
            obj + *(s16 *)(*(u8 **)(obj + 0x30) + 0x1d8), &v16);

        obj = *(u8 **)(*(u8 **)(arg0 + 0x9c) + 0x380);
        (*(Vfn_1d64a0 *)(*(u8 **)(obj + 0x30) + 0x1e4))(
            obj + *(s16 *)(*(u8 **)(obj + 0x30) + 0x1e0), m3);

        *(Vec16_1d64a0 *)(*(u8 **)arg0 + 0x40) = v16;
        d = (f32 *)(*(u8 **)arg0 + 0x50);
        d[0] = m3[0];
        d[1] = m3[1];
        d[2] = m3[2];
        d[3] = m3[3];
        d[4] = m3[4];
        d[5] = m3[5];
        d[6] = m3[6];
        d[7] = m3[7];
        d[8] = m3[8];
        *(Vec16_1d64a0 *)(*(u8 **)arg0 + 0x80) = *(Vec16_1d64a0 *)(*(u8 **)(*(u8 **)(arg0 + 0x9c) + 0x380) + 0x80);
    }
}
