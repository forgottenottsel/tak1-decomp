#include "ps2_types.h"

#if defined(__mips__)
typedef u32 Av1S8AsUptr;
#define AV1_S8AS_UNCACHED_U32(p) ((u32 *)((u32)(p) | 0x20000000U))
#else
#include <stdint.h>
typedef uintptr_t Av1S8AsUptr;
#define AV1_S8AS_UNCACHED_U32(p) ((u32 *)(p))
#endif

extern u8 av1_s8as_003e78a8[48];
extern s8 av1_s8as_003e78d8[48];
extern u32 av1_s8as_003e79c8[64];
extern u32 av1_s8as_0042bd60;
extern s32 av1_s8as_0042bd68;
extern s32 av1_s8as_0042bd98;
extern s32 av1_s8as_0042bd9c;
extern s32 av1_s8as_0042bda0;
extern s32 av1_s8as_0042bdac;
extern u32 av1_s8as_0042bdec;
extern u32 av1_s8as_0042bdf0;
extern u32 av1_s8as_0042bdf4;
extern u32 av1_s8as_0042bdf8;
extern u32 av1_s8as_0042be18;
extern u32 av1_s8as_0042be1c;
extern u32 av1_s8as_0042be20;
extern u32 av1_s8as_0042be24;
extern u8 av1_s8as_0042be38;
extern u8 av1_s8as_0042be39;
extern u8 av1_s8as_0042be3a;
extern u32 av1_s8as_0042be68;
extern u8 av1_s8as_0042be6c;
extern s32 av1_s8as_0042be7c;
extern u8 av1_s8as_0042be80;
extern u8 av1_s8as_0042be81;
extern void *av1_s8as_0042beac;
extern u8 av1_s8as_0044ca80[2048];
extern u32 av1_s8as_0044dd40[16];
extern u8 av1_s8as_0044ddc0[64];
extern u32 av1_s8as_0044dfc0[256];

extern void av1_s8as_0035ab90(u32 a0);
extern void av1_s8as_0035ac40(s32 cmd);
extern void av1_s8as_0035acc8(void);
extern void av1_s8as_0035aef8(s32 v);
extern void av1_s8as_0035af98(s32 v);
extern void av1_s8as_0035b070(s32 v);
extern void av1_s8as_0035c6e0(void);
extern void av1_s8as_00362138(void);
extern void av1_s8as_00383290(void *p);
extern void av1_s8as_0038b390(u32 v);
extern void av1_s8as_0038e098(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, void *a5, u32 a6, void (*a7)(u32), u32 a8);

void av1_s8as_003621d8(void);

typedef struct Av1S8AsQuad32 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} Av1S8AsQuad32;

/* 0x0035abc8 (120B) */
s32 av1_s8as_0035abc8(u32 a0, u32 a1, u32 a2) {
    av1_s8as_0038e098(av1_s8as_0044ddc0, a0, a2, a1, 0x800U, av1_s8as_0044ca80, 0x800U, av1_s8as_0035ab90, 0U);
    return 0;
}

/* 0x0035bf80 (76B) */
void av1_s8as_0035bf80(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(7);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035c670 (108B) */
void av1_s8as_0035c670(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0042be38 = 1;
    av1_s8as_0042bd98 = a0;
    av1_s8as_0035ac40(0xe);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035d9e8 (116B) */
s32 av1_s8as_0035d9e8(s32 a0) {
    if (a0 < 0 || a0 >= 0x30) {
        return -1;
    }
    return av1_s8as_003e78a8[a0];
}

/* 0x0035df18 (96B) */
void av1_s8as_0035df18(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x18);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035df78 (96B) */
void av1_s8as_0035df78(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x19);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035dfd8 (96B) */
void av1_s8as_0035dfd8(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x16);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e038 (108B) */
void av1_s8as_0035e038(s32 a0, s32 a1) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x1c);
    av1_s8as_0035af98(a0);
    av1_s8as_0035af98(a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e0a8 (72B) */
u32 av1_s8as_0035e0a8(u32 a0) {
    return (a0 * 4096U) / 0xbb80U;
}

/* 0x0035e270 (108B) */
void av1_s8as_0035e270(s32 a0, s32 a1) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x22);
    av1_s8as_0035af98(a0);
    av1_s8as_0035b070(a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e2e0 (92B) */
void av1_s8as_0035e2e0(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x20);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e340 (80B) */
void av1_s8as_0035e340(void) {
    av1_s8as_00362138();
    av1_s8as_0042be68 = 0;
    av1_s8as_0035ac40(0x24);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e390 (76B) */
void av1_s8as_0035e390(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x26);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e3e8 (92B) */
void av1_s8as_0035e3e8(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x28);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e448 (124B) */
void av1_s8as_0035e448(s32 a0, s32 a1, s32 a2) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x29);
    av1_s8as_0035af98(a0);
    av1_s8as_0035af98(a1);
    av1_s8as_0035af98(a2);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e4c8 (96B) */
void av1_s8as_0035e4c8(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x2a);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035e540 (128B) */
s32 av1_s8as_0035e540(u32 a0) {
    s32 v;
    if (a0 >= 0x30U) {
        return -2;
    }
    v = av1_s8as_003e78d8[a0];
    if (v == 0xff) {
        v = -1;
    }
    return v;
}

/* 0x0035f3d0 (68B) */
u8 av1_s8as_0035f3d0(void) {
    u8 v = av1_s8as_0042be6c;
    av1_s8as_0042be6c++;
    return v;
}

/* 0x0035f418 (92B) */
u32 av1_s8as_0035f418(void) {
    u32 v = av1_s8as_0042be68;
    av1_s8as_0042be68++;
    if (av1_s8as_0042be68 == 0xffffffffU) {
        av1_s8as_0042be68 = 0;
    }
    return v;
}

/* 0x0035f478 (100B) */
u8 av1_s8as_0035f478(Av1S8AsQuad32 *out) {
    out->f0 = av1_s8as_0042bdec;
    out->f4 = av1_s8as_0042bdf0;
    out->f8 = av1_s8as_0042bdf4;
    out->fc = av1_s8as_0042bdf8;
    return *(u8 *)&av1_s8as_0042bdf8;
}

/* 0x0035f4e0 (108B) */
void av1_s8as_0035f4e0(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0042be39 = 1;
    av1_s8as_0042bda0 = a0;
    av1_s8as_0035ac40(0x31);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035f550 (108B) */
void av1_s8as_0035f550(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0042be3a = 1;
    av1_s8as_0042bd9c = a0;
    av1_s8as_0035ac40(0x32);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035f6d0 (76B) */
void av1_s8as_0035f6d0(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x35);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035f720 (76B) */
void av1_s8as_0035f720(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x37);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035f9c8 (76B) */
void av1_s8as_0035f9c8(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x4f);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035fa28 (84B) */
void av1_s8as_0035fa28(Av1S8AsQuad32 *out) {
    out->fc = av1_s8as_0042be24;
    out->f0 = av1_s8as_0042be18;
    out->f4 = av1_s8as_0042be1c;
    out->f8 = av1_s8as_0042be20;
}

/* 0x0035faa0 (72B) */
void av1_s8as_0035faa0(s32 idx, u32 val) {
    av1_s8as_003e79c8[idx] = val;
}

/* 0x0035fe18 (64B) */
void av1_s8as_0035fe18(void) {
    u32 *p = AV1_S8AS_UNCACHED_U32(av1_s8as_0044dd40);
    av1_s8as_0042bd60 = *p;
}

/* 0x0035fe58 (108B) */
s32 av1_s8as_0035fe58(void) {
    u32 *p = AV1_S8AS_UNCACHED_U32(av1_s8as_0044dd40);
    if (*p != av1_s8as_0042bd60) {
        av1_s8as_0042bd60 = *p;
        return 1;
    }
    return 0;
}

/* 0x0035fec8 (92B) */
void av1_s8as_0035fec8(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x49);
    av1_s8as_0035af98((s32)(Av1S8AsUptr)av1_s8as_0044dd40);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x0035ff28 (88B) */
void av1_s8as_0035ff28(void) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x49);
    av1_s8as_0035af98(0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x003608e0 (96B) */
void av1_s8as_003608e0(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x54);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00360940 (96B) */
void av1_s8as_00360940(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x53);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x003609a0 (96B) */
void av1_s8as_003609a0(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x56);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00360a00 (96B) */
void av1_s8as_00360a00(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x55);
    av1_s8as_0035aef8((s16)a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00360a60 (116B) */
s32 av1_s8as_00360a60(u32 a0) {
    if (a0 >= 0x30U) {
        return -1;
    }
    if (av1_s8as_003e78a8[a0] == 0) {
        return 1;
    }
    return 0;
}

/* 0x00360c20 (124B) */
void av1_s8as_00360c20(s16 a0, s16 a1) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x5c);
    av1_s8as_0035aef8(a0);
    av1_s8as_0035aef8(a1);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00360d60 (48B) */
s32 av1_s8as_00360d60(void) {
    return av1_s8as_0042bdac;
}

/* 0x00360d98 (48B) */
s32 av1_s8as_00360d98(void) {
    return av1_s8as_0042bd68;
}

/* 0x003610a8 (92B) */
void av1_s8as_003610a8(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x68);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x00361108 (92B) */
void av1_s8as_00361108(s32 a0) {
    av1_s8as_00362138();
    av1_s8as_0035ac40(0x69);
    av1_s8as_0035af98(a0);
    av1_s8as_0035acc8();
    av1_s8as_003621d8();
}

/* 0x003613d8 (116B) */
s32 av1_s8as_003613d8(void) {
    av1_s8as_00362138();
    if (av1_s8as_0042beac != NULL) {
        av1_s8as_00383290(av1_s8as_0042beac);
        av1_s8as_0042beac = NULL;
        av1_s8as_003621d8();
        return 0;
    }
    av1_s8as_003621d8();
    return -1;
}

/* 0x00361fa0 (72B) */
s32 av1_s8as_00361fa0(s32 a0, s32 a1) {
    return (a0 * a1) * 2;
}

/* 0x003621d8 (112B) */
void av1_s8as_003621d8(void) {
    if (av1_s8as_0042be80 != av1_s8as_0042be81) {
        av1_s8as_0038b390(av1_s8as_0044dfc0[av1_s8as_0042be81]);
        av1_s8as_0042be81++;
    }
    av1_s8as_0042be7c = -1;
}
