#include "ps2_types.h"

extern s32 av1_s9w14s4_fn_002aa0b8(u32);
extern u8 av1_s9w14s4_g_00403798[];
extern u8 av1_s9w14s4_g_00403860[];
extern u8 av1_s9w14s4_g_00403880[];
extern u8 av1_s9w14s4_g_00403928[];
extern u8 av1_s9w14s4_g_004442a8[];
extern void *av1_s9w14s4_fn_00257d70(s32);
extern void av1_s9w14s4_fn_002574a8(f32, f32, f32, f32);
extern void av1_s9w14s4_fn_00257c30(void);
extern void av1_s9w14s4_fn_00257cf8(void);
extern void av1_s9w14s4_fn_002c3920(void *, s32, s32, void *, s32);
extern void av1_s9w14s4_fn_002c3a80(void *, s32, void *, void *, void *);
extern void av1_s9w14s4_fn_0030d8d0(void *, s32);
extern void av1_s9w14s4_fn_00394bf8(void);
extern void av1_s9w14s4_fn_00394cb8(u32);

void av1_s9w14s4_0012fc58(void *arg0) {
    u8 *p0 = (u8 *)arg0;
    u8 *p_sub = p0 + 0x1c0;
    u8 **p_vt_arr = (u8 **)(p0 + 0x360);
    s32 i;

    for (i = 0; i < 9; i++) {
        u8 *vt0 = *p_vt_arr;
        u8 *vt1;
        u8 *vt2;
        u8 *vt3;

        p_vt_arr = (u8 **)((u8 *)p_vt_arr + 0x200);
        ((void (*)(void *))(size_t)(*(u32 *)(vt0 + 0x34)))(p_sub + *(s16 *)(vt0 + 0x30));
        p_sub += 0x200;

        vt1 = *(u8 **)(p0 + 0x1a0);
        ((void (*)(void *, s32, f32, f32, f32, f32))(size_t)(*(u32 *)(vt1 + 0x3b4)))(
            p0 + *(s16 *)(vt1 + 0x3b0), i, 1.0f, 1.0f, 0.6f, 1.0f);

        vt2 = *(u8 **)(p0 + 0x1a0);
        ((void (*)(void *, s32, f32, f32, f32))(size_t)(*(u32 *)(vt2 + 0x3bc)))(
            p0 + *(s16 *)(vt2 + 0x3b8), i, 40.0f, 0.0f, 0.0f);

        vt3 = *(u8 **)(p0 + 0x1a0);
        ((void (*)(void *, s32, s32, s32, s32, s32))(size_t)(*(u32 *)(vt3 + 0x3c4)))(
            p0 + *(s16 *)(vt3 + 0x3c0), i, 0, 0xff, 2, 2);
    }
}
void av1_s9w14s4_0018e548(void *arg0, s32 arg1) {
    u8 *p0 = (u8 *)arg0;
    void *t0;

    *(void **)(p0 + 0x1f0) = av1_s9w14s4_g_00403880;
    *(void **)(p0 + 0x218) = av1_s9w14s4_g_00403860;
    *(void **)(p0 + 0x51c) = av1_s9w14s4_g_00403798;
    *(void **)(p0 + 0x30) = av1_s9w14s4_g_00403928;
    if (*(u32 *)(p0 + 0x66c) != 0) {
        av1_s9w14s4_fn_002aa0b8(*(u32 *)(p0 + 0x66c));
    }
    t0 = *(void **)(p0 + 0x650);
    if (t0 != NULL) {
        av1_s9w14s4_fn_002c3a80(av1_s9w14s4_g_004442a8, 0x24, p0, p0, t0);
    }
    av1_s9w14s4_fn_002c3920(av1_s9w14s4_g_004442a8, 0x10024, 0, p0, 0);
    av1_s9w14s4_fn_0030d8d0(p0, arg1);
}
void * av1_s9w14s4_00252ac0(void *arg0) {
    u8 *p0 = (u8 *)arg0;
    f32 *dst;
    f32 *src;

    if (*(u8 *)(p0 + 0x70) != 0) {
        av1_s9w14s4_fn_00394cb8(0);
        av1_s9w14s4_fn_00257c30();
        av1_s9w14s4_fn_00394bf8();
        av1_s9w14s4_fn_002574a8(
            *(f32 *)(p0 + 8),
            *(f32 *)(p0 + 0xc),
            *(f32 *)(p0 + 0),
            *(f32 *)(p0 + 4)
        );
        src = (f32 *)av1_s9w14s4_fn_00257d70(0);
        dst = (f32 *)(p0 + 0x30);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
        dst[12] = src[12];
        dst[13] = src[13];
        dst[14] = src[14];
        dst[15] = src[15];
        av1_s9w14s4_fn_00257cf8();
        *(u8 *)(p0 + 0x70) = 0;
    }
    return p0 + 0x30;
}
