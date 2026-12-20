#include "ps2_types.h"

extern s32 av1_fn_002a2f48(u8 *a0, u8 *a1, u32 a2, u32 a3, u32 a4, u32 a5, f32 f12, f32 f13, f32 f14, f32 f15, u32 a6, s32 a7, s32 a8);
extern s32 av1_fn_00343160(s8 *dst, const s8 *src, s32 max_len);
extern s8 *av1_fn_0021d208(s32 a0);
extern u8 *av1_fn_002be150(u8 *ctx_p, s32 slot, u8 *out_is_t4);
extern void av1_fn_0021d348(void *a0);

void av1_w1_003007e8(u8 *a0, s32 a1) {
    u8 flag;
    u8 *p = av1_fn_002be150(a0, a1, &flag);
    av1_fn_002a2f48(p, *(u8 **)(a0 + 0xc8) + 0x40, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    if (flag != 0 && p != 0) {
        av1_fn_0021d348(p);
    }
}
void av1_w1_00343468(u8 *a0, s32 a1) {
    s8 *buf = av1_fn_0021d208(a1 + 1);
    if (buf != 0) {
        const s8 *old = *(const s8 **)(a0 + 4);
        buf[a1] = 0;
        av1_fn_00343160(buf, old, a1);
        if (*(void **)(a0 + 4) != 0) {
            av1_fn_0021d348(*(void **)(a0 + 4));
        }
        *(s8 **)(a0 + 4) = buf;
        *(s32 *)a0 = a1;
    }
}
