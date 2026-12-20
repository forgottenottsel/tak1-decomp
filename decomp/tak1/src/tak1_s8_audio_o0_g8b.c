#include "ps2_types.h"

typedef struct Av1S8As0044Dde8 {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
} Av1S8As0044Dde8;

extern s16 av1_s8as_003e7908[48];
extern s16 av1_s8as_003e7968[48];
extern u32 av1_s8as_003e79c8[64];
extern s16 av1_s8as_0042bd88;
extern s32 av1_s8as_0042bd94;
extern s32 av1_s8as_0042bdac;
extern s32 av1_s8as_0042be04;
extern u8 av1_s8as_0042be08;
extern s32 av1_s8as_0042be28;
extern s16 av1_s8as_0042be40[4];
extern s16 av1_s8as_0042be48[4];
extern s32 av1_s8as_0042be60;
extern s8 av1_s8as_0042be64;
extern s32 (*av1_s8as_0042be70)(u32 a0, u32 a1);
extern s32 av1_s8as_0042be78;
extern s32 av1_s8as_0042be7c;
extern u8 av1_s8as_0042be80;
extern s32 av1_s8as_0042cf70[4];
extern s32 av1_s8as_0042cf8c[4];
extern Av1S8As0044Dde8 av1_s8as_0044dde8;
extern u8 av1_s8as_0044de18[24];
extern u8 av1_s8as_0044de30[144];
extern u8 av1_s8as_0044dec0[64];
extern u32 av1_s8as_0044dfc0[256];

extern void av1_s8as_0035ac40(s32 cmd);
extern void av1_s8as_0035acc8(void);
extern void av1_s8as_0035aef8(s32 v);
extern void av1_s8as_0035af98(s32 v);
extern void av1_s8as_0035b070(s32 v);
extern void av1_s8as_0035c078(s32 a0);
extern void av1_s8as_0035c1b0(s32 a0);
extern void av1_s8as_0035c6e0(void);
extern void av1_s8as_0035e340(void);
extern void av1_s8as_0035e390(void);
extern u8 av1_s8as_0035f3d0(void);
extern u32 av1_s8as_0035f418(void);
extern void av1_s8as_0035f9c8(void);
extern void av1_s8as_00360160(void);
#if defined(__mips__)
extern void av1_s8as_00360c20(u16 a0, u16 a1);
#else
extern void av1_s8as_00360c20(s16 a0, s16 a1);
#endif
extern s32 av1_s8as_003613d8(void);
extern void av1_s8as_003621d8(void);
extern s32 av1_s8as_003831e0(u32 a0, u32 a1);
extern s32 av1_s8as_0038b350(void);
extern void av1_s8as_0038b380(void);
extern void av1_s8as_0038e2c8(void *a0, s32 a1);
extern void av1_s8as_0038e360(void *a0, u32 a1, void (*a2)(void), void *a3, u32 a4, u32 a5, void *a6);
extern void av1_s8as_0038e6e8(void *a0);
extern void av1_s8as_00390218(void);
extern void av1_s8as_00390260(void);

void av1_s8as_00362138(void);
void av1_s8as_0035fae8(s32 a0, s32 a1);
void av1_s8as_0035fbc0(s32 a0, s16 a1, s16 a2);
s32 av1_s8as_0035fc98(s32 a0, s32 a1);
void av1_s8as_00360818(Av1S8As0044Dde8 *out);
s32 av1_s8as_00360de0(u32 a0, u32 a1);

/* 0x0035ab90 (52B) */
void av1_s8as_0035ab90(u32 a0) {
    (void)a0;
    av1_s8as_0035c6e0();
}

/* 0x0035bb58 (244B) */
s32 av1_s8as_0035bb58(s32 a0, s32 a1, s32 a2) {
    a0 &= 0xffff;
    if (a0 < 0 || a0 >= 0x30) {
        return -1;
    }
    av1_s8as_00362138();
    av1_s8as_0035fbc0(a0, (s16)a1, (s16)a2);
    av1_s8as_0035ac40(2);
    av1_s8as_0035aef8((s16)a0);
#if defined(__mips__)
    av1_s8as_0035aef8(*(s16 *)&av1_s8as_0042cf8c[0]);
    av1_s8as_0035aef8(*(s16 *)&av1_s8as_0042cf8c[1]);
#else
    av1_s8as_0035aef8((s16)av1_s8as_0042cf8c[0]);
    av1_s8as_0035aef8((s16)av1_s8as_0042cf8c[1]);
#endif
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return 0;
}

/* 0x0035bc50 (176B) */
s32 av1_s8as_0035bc50(s32 a0, s32 a1) {
    if (a0 < 0 || a0 >= 0x30) {
        return -1;
    }
    av1_s8as_00362138();
    av1_s8as_0035ac40(3);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035aef8((s16)a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return 0;
}

/* 0x0035be30 (156B) */
s32 av1_s8as_0035be30(s32 a0) {
    if (a0 < 0 || a0 >= 0x30) {
        return -1;
    }
    av1_s8as_00362138();
    av1_s8as_0035ac40(4);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return 0;
}

/* 0x0035bed0 (156B) */
void av1_s8as_0035bed0(s32 a0, s32 a1) {
    av1_s8as_00362138();
    if (a0 != -1) {
        av1_s8as_0042bd94 = 1;
        av1_s8as_0042bdac = -1;
    }
    av1_s8as_0035ac40(9);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035aef8((s16)a1);
    av1_s8as_0035acc8();
    av1_s8as_0042be08 = 1;
    av1_s8as_003621d8();
}

/* 0x0035bfd0 (164B) */
void av1_s8as_0035bfd0(s32 a0, s32 a1, s32 a2) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0xc);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035aef8((s16)a1);
    av1_s8as_0035aef8((s16)a2);
    av1_s8as_0035aef8(av1_s8as_0042bd88);
    av1_s8as_0035acc8();
    av1_s8as_0042cf70[0] = 1;
    av1_s8as_003621d8();
}

/* 0x0035de90 (136B) */
void av1_s8as_0035de90(s32 a0, s32 a1, s32 a2) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x15);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035aef8((s16)a1);
    av1_s8as_0035aef8((s16)a2);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e0f0 (208B) */
u32 av1_s8as_0035e0f0(u32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    av1_s8as_00362138();
    if (a0 == 0xffffffffU) {
        a0 = av1_s8as_0035f418();
    }
    av1_s8as_0035ac40(0x1e);
    av1_s8as_0035af98((s32)a0);
    av1_s8as_0035af98(a1);
    av1_s8as_0035af98(a2);
    av1_s8as_0035aef8((s16)a3);
    av1_s8as_0035af98(a4);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return a0;
}

/* 0x0035e1c0 (172B) */
u32 av1_s8as_0035e1c0(u32 a0, s32 a1, s32 a2) {
    av1_s8as_00362138();
    if (a0 == 0xffffffffU) {
        a0 = av1_s8as_0035f418();
    }
    av1_s8as_0035ac40(0x1f);
    av1_s8as_0035af98((s32)a0);
    av1_s8as_0035af98(a2);
    av1_s8as_0035b070(a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return a0;
}

/* 0x0035f5c0 (136B) */
u8 av1_s8as_0035f5c0(s32 a0) {
    u8 id;
    av1_s8as_00362138();
    id = av1_s8as_0035f3d0();
    av1_s8as_0035ac40(0x33);
    av1_s8as_0035aef8(id);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return id;
}

/* 0x0035f648 (132B) */
void av1_s8as_0035f648(s32 a0, s32 a1, s32 a2) {
    av1_s8as_00362138();
    av1_s8as_0042be28 = 2;
    av1_s8as_0035ac40(0x34);
    av1_s8as_0035af98(a0);
    av1_s8as_0035af98(a1);
    av1_s8as_0035af98(a2);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035f8f0 (176B) */
s32 av1_s8as_0035f8f0(s32 a0, s32 a1) {
    if (a0 < 0 || a0 >= av1_s8as_0042be04) {
        return -1;
    }
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x42);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035af98(a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
    return 0;
}

/* 0x0035fae8 (216B) */
void av1_s8as_0035fae8(s32 a0, s32 a1) {
    a0 >>= 16;
    a0--;
    av1_s8as_0042cf8c[0] = av1_s8as_0035fc98(av1_s8as_0042be40[a0], av1_s8as_003e7908[a1]);
    av1_s8as_0042cf8c[1] = av1_s8as_0035fc98(av1_s8as_0042be48[a0], av1_s8as_003e7968[a1]);
}

/* 0x0035fbc0 (216B) */
void av1_s8as_0035fbc0(s32 a0, s16 a1, s16 a2) {
    s32 v = (s32)av1_s8as_003e79c8[a0];
    if (v == 0) {
        av1_s8as_0042cf8c[0] = a1;
        av1_s8as_0042cf8c[1] = a2;
    } else {
        av1_s8as_003e7908[a0] = a1;
        av1_s8as_003e7968[a0] = a2;
        av1_s8as_0035fae8(v, a0);
    }
}

/* 0x0035fc98 (168B) */
s32 av1_s8as_0035fc98(s32 a0, s32 a1) {
    s32 neg = 0;
    if (a1 >= 0x4000) {
        a1 = 0x7fff - a1;
        neg = 1;
    }
    a1 = (a1 * a0) / 4096;
    if (neg == 1) {
        a1 = 0x7fff - a1;
    }
    return a1;
}

/* 0x0035ff98 (144B) */
void av1_s8as_0035ff98(void) {
    s32 th = av1_s8as_0038b350();
    av1_s8as_0038e2c8(av1_s8as_0044de18, th);
    av1_s8as_0038e360(av1_s8as_0044de30, 0x12344321U, av1_s8as_00360160, av1_s8as_0044dec0, 0U, 0U, av1_s8as_0044de18);
    av1_s8as_0038e6e8(av1_s8as_0044de18);
}

/* 0x00360768 (172B) */
s32 av1_s8as_00360768(Av1S8As0044Dde8 *out) {
    s32 ret = 0;
    ret = (s8)(*(volatile u8 *)&av1_s8as_0042be64);
    if (!av1_s8as_0042be60) {
        do {
            *(volatile u8 *)&av1_s8as_0042be64 = 0;
            av1_s8as_00360818(out);
        } while ((s8)(*(volatile u8 *)&av1_s8as_0042be64) == 1);
    } else {
        av1_s8as_00360818(out);
    }
    return ret;
}

/* 0x00360818 (196B) */
void av1_s8as_00360818(Av1S8As0044Dde8 *out) {
    out->f14 = av1_s8as_0044dde8.f14;
    out->f18 = av1_s8as_0044dde8.f18;
    out->f00 = av1_s8as_0044dde8.f00;
    out->f04 = av1_s8as_0044dde8.f04;
    out->f08 = av1_s8as_0044dde8.f08;
    out->f0c = av1_s8as_0044dde8.f0c;
    out->f1c = av1_s8as_0044dde8.f10;
    out->f20 = av1_s8as_0044dde8.f20;
    out->f24 = av1_s8as_0044dde8.f24;
    out->f28 = av1_s8as_0044dde8.f28;
}

/* 0x00360cb0 (172B) */
void av1_s8as_00360cb0(s16 a0, s16 a1, s32 a2, s32 a3, s32 a4) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x5f);
    av1_s8as_0035aef8(a0);
    av1_s8as_0035aef8(a1);
    av1_s8as_0035af98(a2);
    av1_s8as_0035af98(a3);
    av1_s8as_0035af98(a4);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00360de0 (224B) */
s32 av1_s8as_00360de0(u32 a0, u32 a1) {
    u32 ch;
    u32 core;
    if (a1 >= 0x20U) {
        return -1;
    }
    if (a0 >= 0x30U) {
        return -2;
    }
    ch = a0 % 0x18U;
    ch <<= 1;
    core = a0 / 0x18U;
    a1 |= 0x1fc0U;
    av1_s8as_00360c20((u16)((core | ch) | 0x400U), (u16)a1);
    return 0;
}

/* 0x00361ea0 (244B) */
void av1_s8as_00361ea0(void) {
    s32 i;
    av1_s8as_00362138();
    for (i = 0; i < av1_s8as_0042be04; i++) {
        av1_s8as_0035c078(i);
    }
    av1_s8as_0035e340();
    av1_s8as_0035e390();
    av1_s8as_0035f9c8();
    for (i = 0; i < 0x30; i++) {
        av1_s8as_00360de0((u32)i, 0U);
        av1_s8as_0035be30(i);
    }
    av1_s8as_0035c1b0(0);
    av1_s8as_003613d8();
    av1_s8as_003621d8();
}

/* 0x00362080 (148B) */
s32 av1_s8as_00362080(u32 a0, u32 a1) {
    av1_s8as_0042be78++;
    if (av1_s8as_0042be70 == NULL) {
        return av1_s8as_003831e0(a0, a1);
    } else {
        return av1_s8as_0042be70(a0, a1);
    }
}

/* 0x00362138 (160B) */
void av1_s8as_00362138(void) {
    s32 th = av1_s8as_0038b350();
    if (av1_s8as_0042be7c != -1 && av1_s8as_0042be7c != th) {
        av1_s8as_00390218();
        av1_s8as_0044dfc0[av1_s8as_0042be80] = (u32)th;
        av1_s8as_0042be80++;
        av1_s8as_00390260();
        av1_s8as_0038b380();
    }
    av1_s8as_0042be7c = th;
}
