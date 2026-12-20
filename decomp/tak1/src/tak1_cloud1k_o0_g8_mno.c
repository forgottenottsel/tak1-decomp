#include "ps2_types.h"

extern const char *av1_c1k_g_003e5588[];
extern s32 *av1_c1k_gp_00427ea4;
extern s32 *av1_c1k_gp_00427ea4_ptr;
extern s32 av1_c1k_fn_00221650(s32 arg0);
extern s32 av1_c1k_g_004283ac[];
extern s32 av1_c1k_g_0042cb64[];
extern s32 av1_c1k_g_0042cb6c[];
extern s32 av1_c1k_g_0044d600[];
extern s32 av1_c1k_g_0044d8d0[];
extern s32 av1_c1k_g_0044da30[];
extern s32 av1_c1k_g_0044daf0[];
extern s32 av1_c1k_g_0044dbb0[];
extern s32 av1_c1k_g_0044dc70[];
extern s32 av1_c1k_gp_00427eac;
extern s32 av1_c1k_gp_00427eb0;
extern s32 av1_c1k_gp_00427eb4;
extern s32 av1_c1k_gp_0042bdfc;
extern s32 av1_c1k_gp_0042be04;
extern s32 av1_c1k_gp_0042be0c;
extern s32 av1_c1k_gp_0042be10;
extern s32 av1_c1k_gp_0042be28;
extern s8 av1_c1k_g_0044d780[];
extern struct S220520Elem *av1_c1k_gp_00427ea0;
extern u16 av1_c1k_g_003e7490[];
extern u16 av1_c1k_g_003e74f0[];
extern u16 av1_c1k_g_0044d870[];
extern u32 av1_c1k_g_0044d6c0[];
extern u8 av1_c1k_g_0040dac0[];
extern u8 av1_c1k_g_0040dad8[];
extern u8 av1_c1k_g_0041ad10[];
extern u8 av1_c1k_g_0041ad30[];
extern u8 av1_c1k_g_0041b708[];
extern u8 av1_c1k_g_0041b730[];
extern u8 av1_c1k_g_0041b758[];
extern u8 av1_c1k_g_0042cb68[];
extern u8 av1_c1k_g_0044d7b0[];
extern u8 av1_c1k_g_0044d7e0[];
extern u8 av1_c1k_g_0044d810[];
extern u8 av1_c1k_g_0044d840[];
extern u8 av1_c1k_gp_00427eb8;
extern u8 av1_c1k_gp_00427eb9;
extern u8 av1_c1k_gp_0042bd94;
extern u8 av1_c1k_gp_0042bda4;
extern u8 av1_c1k_gp_0042bda8;
extern u8 av1_c1k_gp_0042bde8;
extern u8 av1_c1k_gp_0042bde9;
extern u8 av1_c1k_gp_0042bdea;
extern void av1_c1k_fn_002174f0(const void *arg0, ...);
extern void av1_c1k_fn_00220980(s32 a0);
extern void av1_c1k_fn_00220ae0(u32 a0);
extern void av1_c1k_fn_0022a6e0(s32 a0, const void *fmt, ...);
extern void av1_c1k_fn_0038d258(const char *fmt, ...);

extern u8 av1_c1k_gp_00427ff8[4];
extern u8 av1_c1k_gp_00428008[4];

typedef struct {
    s32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0a[2];
    s32 f0c;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 pad15;
    u16 f16;
    s32 f18;
    s32 f1c;
    u16 f20;
    u8 pad22[2];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    u16 f40;
    u8 f42;
    u8 f43;
    u8 f44;
    u8 pad45[3];
    s32 f48;
} S35EF20;

s32 av1_c1k_0035ef20(u32 a0, S35EF20 *a1) {
    u32 tmp;

    a1->f00 = av1_c1k_gp_0042bdfc;
    a1->f09 = av1_c1k_gp_0042bda8;
    a1->f07 = av1_c1k_gp_0042bda4;
    a1->f08 = av1_c1k_gp_0042bd94;
    a1->f04 = av1_c1k_gp_0042bde8;
    a1->f05 = av1_c1k_gp_0042bdea;
    a1->f06 = av1_c1k_gp_0042bde9;
    a1->f2c = av1_c1k_gp_0042be0c;
    a1->f30 = av1_c1k_gp_0042be10;
    a1->f3c = av1_c1k_gp_0042be28;
    if (a0 >= (u32)av1_c1k_gp_0042be04) {
        av1_c1k_fn_0038d258((const char *)av1_c1k_g_0041b708);
        av1_c1k_fn_0038d258((const char *)av1_c1k_g_0041ad10, a0);
        av1_c1k_fn_0038d258((const char *)av1_c1k_g_0041ad30);
        av1_c1k_fn_0038d258((const char *)av1_c1k_g_0041b730);
        av1_c1k_fn_0038d258((const char *)av1_c1k_g_0041b758);
        return -1;
    }
    if (av1_c1k_g_0044d780[a0] == 0 || av1_c1k_g_0044d780[a0] == 3) {
        a1->f11 = 0;
        a1->f20 = 0;
        a1->f42 = 0;
        a1->f43 = 0;
        a1->f44 = 0;
        a1->f48 = 0;
    } else if (av1_c1k_g_0044d780[a0] == 2 || av1_c1k_g_0044d780[a0] == 5) {
        a1->f11 = 6;
        a1->f20 = 0;
        a1->f42 = 0;
        a1->f43 = 0;
        a1->f44 = 0;
        a1->f48 = 0;
    } else {
        a1->f11 = 1;
        a1->f20 = av1_c1k_g_003e7490[a0];
        tmp = av1_c1k_g_0044d6c0[a0];
        a1->f42 = tmp % 60;
        a1->f43 = (tmp / 60) % 60;
        a1->f44 = (tmp / 3600) % 60;
        a1->f48 = tmp / 0x34bc0;
    }
    a1->f40 = av1_c1k_g_003e74f0[a0] & 0x7fff;
    a1->f38 = av1_c1k_g_0044da30[a0];
    a1->f0c = av1_c1k_g_0044daf0[a0];
    a1->f10 = av1_c1k_g_0044d7b0[a0];
    a1->f12 = av1_c1k_g_0044d810[a0];
    a1->f13 = av1_c1k_g_0044d7e0[a0];
    a1->f18 = av1_c1k_g_0044d600[a0];
    a1->f1c = av1_c1k_g_0044d8d0[a0];
    a1->f24 = av1_c1k_g_0044d8d0[a0];
    a1->f14 = av1_c1k_g_0044d840[a0];
    a1->f16 = av1_c1k_g_0044d870[a0];
    a1->f34 = av1_c1k_g_0044dbb0[a0];
    a1->f28 = av1_c1k_g_0044dc70[a0];
    return 0;
}
struct S220520Elem {
    s32 f00[15];
    s32 f3c[100];
    u8 pad1cc[0x10];
    u8 f1dc[0x4c];
};

void av1_c1k_00220520(void) {
    s32 i;

    if (av1_c1k_gp_00427ea0 == NULL) {
        return;
    }
    if (av1_c1k_gp_00427eb9 != 0) {
        av1_c1k_fn_002174f0(av1_c1k_g_0040dac0);
        av1_c1k_fn_0022a6e0(av1_c1k_fn_00221650(av1_c1k_g_004283ac[0]), av1_c1k_g_0040dad8);
        for (i = 0; i < av1_c1k_g_0042cb64[0]; i++) {
            av1_c1k_fn_002174f0(
                av1_c1k_gp_00427ff8,
                av1_c1k_g_003e5588[i % 6],
                av1_c1k_gp_00427ea0[av1_c1k_gp_00427ea4[i]].f1dc
            );
            av1_c1k_fn_0022a6e0(
                av1_c1k_fn_00221650(av1_c1k_g_004283ac[0]),
                av1_c1k_gp_00428008,
                av1_c1k_g_003e5588[i % 6],
                av1_c1k_gp_00427ea0[av1_c1k_gp_00427ea4[i]].f1dc
            );
        }
        av1_c1k_gp_00427eb9 = 0;
    }
    if (av1_c1k_g_0042cb68[0] != 0) {
        av1_c1k_fn_00220ae0(0);
        for (i = 0; i < av1_c1k_gp_00427eac; i++) {
            av1_c1k_gp_00427ea0[i].f3c[av1_c1k_gp_00427eb4] = av1_c1k_gp_00427ea0[i].f00[av1_c1k_gp_00427eb0];
        }
        av1_c1k_gp_00427eb4++;
        if (av1_c1k_gp_00427eb4 >= 100) {
            av1_c1k_gp_00427eb4 = 0;
            av1_c1k_gp_00427eb8 = 1;
        }
    }
    av1_c1k_g_0042cb68[0] = 1;
    av1_c1k_gp_00427eb0++;
    if (av1_c1k_gp_00427eb0 >= 15) {
        av1_c1k_gp_00427eb0 = 0;
    }
    i = 0;
    while (i < av1_c1k_gp_00427eac) {
        av1_c1k_gp_00427ea0[i].f00[av1_c1k_gp_00427eb0] = 0;
        i++;
    }
    av1_c1k_g_0042cb6c[0] = 0;
    av1_c1k_fn_00220980(0);
}
