#include "ps2_types.h"

extern u8 av1_g_0043f9a0[];
extern void av1_fn_0026a060(u8 *a0, u8 *a1);

void func_002695F0(u8 *a0) {
    u8 *node = *(u8 **)(a0 + 0x34);
    u16 cur = *(u16 *)(a0 + 0x30);
    u16 max = *(u16 *)(a0 + 0x28);
    s32 rem = (s32)cur - (s32)max;

    if (node != 0 && cur > max) {
        if (rem > 0) {
            s32 count = rem;
            u8 *g = av1_g_0043f9a0;
            do {
                f32 dt = *(f32 *)(g + 0x1c);
                f32 life = *(f32 *)(node + 0x8c);
                if (life > 0.0f) {
                    life -= dt;
                    *(f32 *)(node + 0x8c) = life;
                    if (life < 0.0f) {
                        *(f32 *)(node + 0x8c) = 0.0f;
                    }
                }
                if (*(f32 *)(node + 0x8c) == 0.0f) {
                    u8 *next = *(u8 **)(node + 0xf8);
                    av1_fn_0026a060(a0, node);
                    (*(u16 *)(a0 + 0x30))--;
                    node = next;
                } else {
                    node = *(u8 **)(node + 0xf8);
                }
            } while (--count != 0);
        }
    }

    if ((*(u32 *)(a0 + 0x2c) & 1) != 0) {
        node = *(u8 **)(a0 + 0x34);
        if (node != 0) {
            u8 *g = av1_g_0043f9a0;
            do {
                f32 now = *(f32 *)(g + 0x24);
                f32 age = now - *(f32 *)(node + 0xf0);
                f32 fade_start = *(f32 *)(a0 + 0x8);
                if (age > fade_start) {
                    f32 fade_dur = *(f32 *)(a0 + 0x4);
                    if (age < fade_start + fade_dur) {
                        *(f32 *)(node + 0x8c) = *(f32 *)(a0 + 0xc) * (1.0f - (age - fade_start) / fade_dur);
                    }
                }
                if (age >= *(f32 *)(a0 + 0x8) + *(f32 *)(a0 + 0x4)) {
                    u8 *next = *(u8 **)(node + 0xf8);
                    av1_fn_0026a060(a0, node);
                    (*(u16 *)(a0 + 0x30))--;
                    node = next;
                } else {
                    node = *(u8 **)(node + 0xf8);
                }
            } while (node != 0);
        }
    }
}
