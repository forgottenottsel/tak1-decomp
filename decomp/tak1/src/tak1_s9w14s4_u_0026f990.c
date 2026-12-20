#include "ps2_types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} av1_s9w14s4_rgba8;

typedef struct {
    s32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    u8 f10;
    s8 f11;
    u8 pad12[2];
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    s32 f28;
    f32 f2c;
    s32 f30;
    u8 pad34[0xc];
    u8 f40[0x40];
    u8 f80[0x20];
    av1_s9w14s4_rgba8 fa0[4];
} av1_s9w14s4_s0;

typedef struct {
    s32 f00;
    f32 f04;
    f32 f08;
    av1_s9w14s4_rgba8 f0c;
    u8 f10;
    u8 pad11[3];
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
} av1_s9w14s4_s1;

extern s32 av1_s9w14s4_fn_002b2640(s32, s32, s32, s32, void *, void *, void *, u32);

void av1_s9w14s4_0026f990(void *arg0, void *arg1, f32 fparg0) {
    av1_s9w14s4_s0 *s0 = (av1_s9w14s4_s0 *)arg0;
    av1_s9w14s4_s1 *s1 = (av1_s9w14s4_s1 *)arg1;
    f32 half_scale;
    f32 tmp_f;
    f32 f1;
    f32 f2;
    s8 flag;

    half_scale = fparg0 * 0.5f;
    s0->f00 = s1->f00;
    s0->fa0[0].a = s1->f0c.a;
    s0->fa0[0].b = s1->f0c.b;
    s0->fa0[0].c = s1->f0c.c;
    s0->fa0[0].d = s1->f0c.d;
    s0->fa0[1] = s0->fa0[0];
    s0->fa0[2] = s0->fa0[0];
    s0->fa0[3] = s0->fa0[0];

    tmp_f = s1->f08;
    s0->f04 = tmp_f * 0.5f;
    s0->f08 = tmp_f * half_scale;
    s0->f0c = s1->f04;
    s0->f10 = s1->f10;

    f1 = s1->f14;
    s0->f14 = f1;
    f2 = s1->f18;
    s0->f18 = f2;
    flag = (f1 != f2);
    s0->f11 = flag;

    s0->f20 = s1->f1c;
    s0->f24 = s1->f20;
    s0->f1c = (f32)s1->f0c.d * (1.0f / 255.0f);
    s0->f28 = 0;
    s0->f2c = s1->f24;
    s0->f30 = av1_s9w14s4_fn_002b2640(
        s0->f00,
        0x44,
        0x8000,
        0x123,
        s0->f40,
        s0->f80,
        s0->fa0,
        0xffffffffU
    );
}
