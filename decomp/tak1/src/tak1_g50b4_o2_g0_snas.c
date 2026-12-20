#include "ps2_types.h"

extern s32 av1_fn_001c19a0(u8 *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern void av1_fn_001fc480(u8 *a0);
extern void av1_fn_001fc550(u8 *a0);

void av1_g50_001f9e80(u8 *a0, f32 f0, f32 f1) {
    (void)f0;
    switch (*(s32 *)(a0 + 0x104)) {
    case 0xa: {
        u8 *p = *(u8 **)a0;
        u8 *q = *(u8 **)(p + 0xa4);
        u8 *r = *(u8 **)(q + 0xf0);
        s16 id = *(s16 *)(r + 0xa);
        if (id != 0x300) {
            if (f1 > 0.25f) {
                if (id == 0x2101) return;
                av1_fn_001c19a0(p, 0x2101, 1, 0, 0, 1);
            } else {
                if (id != 0x2101) return;
                av1_fn_001c19a0(p, 0x2102, 1, 0, 0, 1);
            }
        }
        break;
    }
    case 0x12:
        if (f1 > 0.25f) {
            av1_fn_001fc480(a0);
        } else {
            av1_fn_001fc550(a0);
        }
        break;
    }
}
