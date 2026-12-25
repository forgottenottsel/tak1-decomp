#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.1 Remaining Sony SDK / libmpeg / libgraph / libm / libc / libgcc
 * (0x0036c000..0x0039abc8).
 * Compiled with ee-gcc 2.9-ee-991111-01 (-O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections).
 */

#if defined(__mips__)
typedef unsigned int Av1S7AsSdkU128 __attribute__((mode(TI)));
typedef u32 av1_s7as_uptr;
#define AV1_S7AS_REG32_NV(addr) (*(u32 *)(addr))
#define AV1_S7AS_REG32_V(addr) (*(volatile u32 *)(addr))
#define AV1_S7AS_REG8_NV(addr) (*(u8 *)(addr))
#define AV1_S7AS_SCRATCH32(off) (*(volatile u32 *)(0x70000000U + (off)))
#else
__extension__ typedef unsigned __int128 Av1S7AsSdkU128;
typedef uintptr_t av1_s7as_uptr;
extern volatile u32 av1_s7as_mmio_dummy;
extern volatile u8 av1_s7as_mmio_dummy8;
extern volatile u32 av1_s7as_scratch_dummy[16];
#define AV1_S7AS_REG32_NV(addr) (*((void)(addr), &av1_s7as_mmio_dummy))
#define AV1_S7AS_REG32_V(addr) (*((void)(addr), &av1_s7as_mmio_dummy))
#define AV1_S7AS_REG8_NV(addr) (*((void)(addr), &av1_s7as_mmio_dummy8))
#define AV1_S7AS_SCRATCH32(off) (av1_s7as_scratch_dummy[(off) / 4U])
#endif

typedef struct Av1S7AsPadSlot {
    s32 buf; /* u8 * */
    u32 words[3];
    s32 active;
    u32 tail[2];
} Av1S7AsPadSlot;

typedef struct Av1S7AsStrm {
    u8 pad0[0x40];
    s32 inner; /* u8 * */
} Av1S7AsStrm;

typedef struct Av1S7AsCmdPair {
    u32 fn;
    u32 arg;
} Av1S7AsCmdPair;

extern Av1S7AsPadSlot av1_s7as_00456b90[2][4];
extern u32 av1_s7as_00456d80[8];
extern u8 av1_s7as_00456b40[32];
extern u32 av1_s7as_003e96e0[4];
extern u8 av1_s7as_00458900[0x800];
extern u32 av1_s7as_gp_0042c2c8;
extern u8 *av1_s7as_gp_0042c2cc;
extern u8 *av1_s7as_gp_0042c2c4;
extern u32 av1_s7as_gp_00428a04;
extern const u8 av1_s7as_0041e1f0[16];
extern const u8 av1_s7as_0041e8a9[256];
extern u8 av1_s7as_0045a2c0[32];
extern s32 av1_s7as_003ea4b0[4];
extern s32 av1_s7as_003eb4b4[4];
extern s32 av1_s7as_003eb540[4];
extern s32 av1_s7as_003eb558[4];
extern u32 av1_s7as_003eb560[4];
extern u32 av1_s7as_0039c978[4];
extern Av1S7AsCmdPair *av1_s7as_0045a7e4[4];
extern Av1S7AsCmdPair *av1_s7as_0045a7ec[4];
extern u32 av1_s7as_0045a7d4[4];
extern u8 av1_s7as_0045d4e8[16];
extern u8 av1_s7as_0045d968[16];
extern u8 av1_s7as_0045d9e8[16];
extern u8 av1_s7as_00441338[16];
extern u32 av1_s7as_003e9a10[16];
extern u32 av1_s7as_003e9a04[4];
extern const char av1_s7as_003902c0[];
extern const char av1_s7as_str_0041d8c8[16];
extern const char av1_s7as_str_0041d8f8[16];
extern const char av1_s7as_str_0041d910[16];
extern u8 av1_s7as_003e99c3[16];
extern u8 av1_s7as_003e99c6[16];
extern u8 av1_s7as_003e99c7[16];
extern u32 av1_s7as_gp_0042c2c0;
extern u8 *av1_s7as_gp_0042c2bc;
extern u32 av1_s7as_gp_0042c2c8;
extern u32 av1_s7as_gp_0042c2b8;
extern s32 av1_s7as_003eb4b8[4];
extern s32 av1_s7as_003eb548[4];
extern u8 av1_s7as_0045d2c0[0x400];
extern u8 av1_s7as_004588e0[32];
extern u8 av1_s7as_00459230[32];
extern u32 av1_s7as_004588d0[4];
extern const char av1_s7as_str_0036e390[16];
extern u64 av1_s7as_003e9730[20];
extern const char av1_s7as_str_0041d838[16];
extern s16 av1_s7as_003e99c0[8];
extern u8 av1_s7as_00459860[16];
extern u8 av1_s7as_004598a0[16];
extern u8 av1_s7as_00459900[16];
extern u8 av1_s7as_0045c180[0x40];
extern u32 av1_s7as_0045d540[4];
extern u32 av1_s7as_0045d580[16];
extern u32 av1_s7as_003eb554[4];

extern u8 *av1_s7as_0036d300_ext(s32 port, s32 slot);

extern void av1_s7as_0038bca0_ext(void *lo, void *hi);
extern void *av1_s7as_00380c84_ext(void *dst, const void *src, s32 n);
extern u32 av1_s7as_0036d9d0_ext(s32 port, s32 slot);
extern s32 av1_s7as_0036da88_ext(s32 port, s32 slot, s32 mask);
extern void av1_s7as_002143d0_ext(u64 a, u64 b);
extern s32 av1_s7as_0038bf28_ext(s32 ch);
extern s32 av1_s7as_0038b190_ext(s32 ch, s32 handler);
extern void av1_s7as_00380e38_ext(void *dst, s32 c, s32 n);
extern void av1_s7as_00390348_ext(u32 a0, u32 a1);
extern u8 *av1_s7as_003902f8_ext(const char *s);
extern void av1_s7as_00396cb8_ext(void *p);
extern void av1_s7as_00397cc0_ext(f32 f);
extern void av1_s7as_00370208_ext(void *p, const char *s);
extern void av1_s7as_00375ea8_ext(void *p, s32 z);
extern s32 av1_s7as_00376710_ext(void);
extern void av1_s7as_0038b510_ext(void *p);
extern void av1_s7as_0038b770_ext(void *p, s32 a, s32 b);
extern void av1_s7as_003780c0_ext(void *p, s32 m);
extern void av1_s7as_00377b00_ext(void *p, s32 m);
extern void av1_s7as_0021d2b8_ext(void *p);
extern void av1_s7as_0038d590_ext(void);
extern void av1_s7as_0038e728_ext(void);
extern void av1_s7as_0038b4a0_ext(s32 s);
extern void av1_s7as_0038b480_ext(s32 s);
extern void av1_s7as_00390260_ext(void);
extern s32 av1_s7as_00390218_ext(void);
extern void av1_s7as_00393cf0_ext(s32 a0);
extern s32 av1_s7as_0038e098_ext(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg);
extern s32 av1_s7as_0038d620_ext(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2);
extern void av1_s7as_0036fe48_ext(void *p);
extern void av1_s7as_0036fce8_ext(void *p);
extern void *av1_s7as_0036bcd8_ext(void);
extern s64 av1_s7as_0038b980_ext(void);
extern u32 av1_s7as_0038b350_ext(void);
extern void av1_s7as_0038b1e0_ext(u32 a0, const char *s, u32 a2);
extern void av1_s7as_0038b380_ext(void);
extern void av1_s7as_00375200_ext(void *p, u32 a1, u32 a2, u32 a3);
extern void av1_s7as_00375310_ext(void *p, u32 a1, u32 a2);
extern void av1_s7as_00372778_ext(s32 a0);
extern s32 av1_s7as_00373e48_ext(void *p, s32 tag);
extern s32 av1_s7as_00375e88_ext(void *p, s32 mode);
extern u32 av1_s7as_00376818_ext(void);
extern s32 av1_s7as_00376bc0_ext(s32 a0, s32 a1);
extern void av1_s7as_0037b488_ext(u8 *p);
extern void av1_s7as_0037a808_ext(u8 *p);
extern void av1_s7as_0037b258_ext(u8 *p);
extern s32 av1_s7as_0037f5f0_ext(f32 x, f64 *out);
extern f32 av1_s7as_00380458_ext(f32 a, f32 b, s32 c);
extern u8 *av1_s7as_0038dc40_ext(s32 a0);
extern void av1_s7as_0038ec90_ext(s32 a0);
extern void av1_s7as_0038ed90_ext(void);
extern void av1_s7as_0038ecc0_ext(void);
extern s32 av1_s7as_0038dec8_ext(void *p, u32 a1, s32 a2);
extern void av1_s7as_0038b8f0_ext(void);
extern u32 av1_s7as_003e972c[4];
extern u32 av1_s7as_003e9728[4];
extern u8 av1_s7as_00456e00[0x80];
extern u32 av1_s7as_00456e80[16];
extern u8 av1_s7as_004583c0[16];
extern const char av1_s7as_str_0041db80[16];
extern const char av1_s7as_str_0041dba8[16];
extern s8 av1_s7as_003e99c8[16];
extern const char av1_s7as_str_0041dc60[16];
extern const char av1_s7as_str_0041dc70[16];
extern const char av1_s7as_str_0041dc88[16];
extern u32 av1_s7as_0045a3d0[16];
extern u8 av1_s7as_0045a400[32];
extern u8 av1_s7as_0045a540[32];
extern const u8 av1_s7as_0038c4c8[16];

extern s32 av1_s7as_0038b4b0_ext(s32 s);
extern void av1_s7as_00376438_ext(void);
extern void av1_s7as_00376368_ext(s32 a0, s32 a1);
extern void av1_s7as_0036fa70_ext(void *p);
extern void av1_s7as_00396578_ext(void *a0, s32 n);
extern void av1_s7as_00374570_ext(void *p);
extern void av1_s7as_00374258_ext(void *p);
extern void av1_s7as_003745b8_ext(void *p, s32 a1);
extern void av1_s7as_00373980_ext(void *p);
extern void av1_s7as_00373950_ext(void *p, u32 a1);
extern s32 av1_s7as_0038f020_ext(const char *p, s32 f);
extern void av1_s7as_00381fe8_ext(const char *m, void *a1);
extern s32 av1_s7as_0038f428_ext(s32 fd, void *buf, s32 n);
extern void av1_s7as_0038f2a8_ext(s32 fd);
extern void av1_s7as_003778e8_ext(u8 *p);
extern s32 av1_s7as_003905a0_ext(s32 a0, void *a1, const void *a2);
extern void *av1_s7as_0038c420_ext(u32 a0);
extern void av1_s7as_0038b6e0_1_ext(s32 a0);
extern u8 av1_s7as_004573c0[0x400];
extern s32 av1_s7as_0038b890_ext(s32 cmd, void *arg);
extern void *av1_s7as_0038ddc8_ext(void *a0, void *a1);
extern void av1_s7as_0038d798_ext(u32 a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1);
extern void *av1_s7as_0021d158_ext(s32 sz);
extern s32 av1_s7as_00381438_ext(const char *s);
extern void av1_s7as_0038c488_ext(void *p);
extern u32 *av1_s7as_0045a3e8[4];
extern u64 av1_s7as_0036ea20_ext(u32 idx, u64 val);
extern const char av1_s7as_str_0041db00[16];
extern u8 av1_s7as_0045d740[16];
extern u8 av1_s7as_0045d940[64];
extern u32 av1_s7as_003e98c0[16];
extern s64 av1_s7as_00373a28_ext(void *p);
extern void av1_s7as_003760c8_ext(s32 x);
extern void av1_s7as_00376060_ext(s32 x);
extern u32 av1_s7as_003e9620[16];
extern s32 av1_s7as_003e9660[16];
extern void av1_s7as_0036c880_ext(void *p, s32 n);
extern void av1_s7as_0036c998_ext(void *p);
extern void av1_s7as_0036fa70_ext(void *p);
extern void av1_s7as_00396578_ext(void *a0, s32 n);

s32 av1_s7as_0036d460(s32 port, s32 slot, s32 val);

/* 0x0036d4c8 (80 B) */
u8 av1_s7as_0036d4c8(s32 port, s32 slot) {
    u8 *p;
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0U;
    }
    p = av1_s7as_0036d300_ext(port, slot);
    return p[0x71];
}

/* 0x0036d360 (124 B) */
s32 av1_s7as_0036d360(s32 port, s32 slot, void *dst) {
    u8 *p;
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0;
    }
    p = av1_s7as_0036d300_ext(port, slot);
    av1_s7as_00380c84_ext(dst, p, *(s32 *)(p + 0x60));
    return *(s32 *)(p + 0x60);
}

/* 0x0036d3e0 (120 B) */
s32 av1_s7as_0036d3e0(s32 port, s32 slot) {
    u8 *p;
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0x63;
    }
    p = av1_s7as_0036d300_ext(port, slot);
    if (p[0x70] == 6U) {
        if (p[0x71] == 2U) {
            return 5;
        }
    }
    return (s32)p[0x70];
}

/* 0x0036d460 (100 B) */
s32 av1_s7as_0036d460(s32 port, s32 slot, s32 mode) {
    u8 *p;
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0;
    }
    p = av1_s7as_0036d300_ext(port, slot);
    p[0x71] = (u8)mode;
    return 1;
}

/* 0x0036db38 (92 B) */
s32 av1_s7as_0036db38(s32 port, s32 slot) {
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0;
    }
    return av1_s7as_0036d9d0_ext(port, slot) == 0x3ffffU;
}

/* 0x0036db98 (84 B) */
s32 av1_s7as_0036db98(s32 port, s32 slot) {
    if (av1_s7as_00456b90[port][slot].active == 0) {
        return 0;
    }
    return av1_s7as_0036da88_ext(port, slot, 0xfff);
}

/* 0x0037c640 (28 B) */
u32 *av1_s7as_0037c640(u32 *p, u32 a1, u32 a2) {
    p[2] = (u32)(av1_s7as_uptr)av1_s7as_0041e1f0;
    p[0] = a1;
    p[1] = a2;
    return p;
}

/* 0x003806f0 (36 B) */
s32 av1_s7as_003806f0(u8 *p) {
    u64 v = *(u64 *)(p + 8);
    av1_s7as_002143d0_ext(v, v);
    return 0;
}

/* 0x0038c420 (36 B) */
typedef struct Av1S7AsSifQ {
    u32 val;
    u32 f4;
    s32 p8; /* u8 * */
    s32 pc; /* u8 * */
} Av1S7AsSifQ;

/* 0x0038d590 (52 B) */
void av1_s7as_0038d590(void) {
    av1_s7as_0038bf28_ext(5);
    av1_s7as_0038b190_ext(5, (s32)av1_s7as_0045a7d4[0]);
    av1_s7as_003eb4b4[0] = 0;
}

/* 0x0038efe8 (52 B) */
s32 av1_s7as_0038efe8(void) {
    av1_s7as_003eb540[0] = 0;
    av1_s7as_00380e38_ext(av1_s7as_0045d4e8, 0, 4);
    return 0;
}

/* 0x0038fcd8 (56 B) */
s32 av1_s7as_0038fcd8(void) {
    av1_s7as_003eb558[0] = -1;
    av1_s7as_00380e38_ext(av1_s7as_0045d968, 0, 4);
    return 0;
}

/* 0x00390308 (60 B) */
u8 *av1_s7as_00390308(void) {
    av1_s7as_00390348_ext(av1_s7as_003eb560[0], av1_s7as_003eb560[1]);
    return av1_s7as_003902f8_ext(av1_s7as_003902c0) - 0x20c;
}

/* 0x00397c70 (76 B) */
typedef struct Av1S7AsVec12 {
    u32 w[3];
} Av1S7AsVec12;

void av1_s7as_00397c70(void) {
    Av1S7AsVec12 tmp = *(const Av1S7AsVec12 *)av1_s7as_00441338;
    av1_s7as_00396cb8_ext(&tmp);
    av1_s7as_00397cc0_ext(1.0f);
}

/* --- Batch 3B (ee-gcc 2.9 -G8) --- */

/* 0x003709c8 (12 B) */
void av1_s7as_003709c8(void *p) {
    av1_s7as_00370208_ext(p, av1_s7as_str_0041d8c8);
}

/* 0x003709d8 (12 B) */
void av1_s7as_003709d8(void *p) {
    av1_s7as_00370208_ext(p, av1_s7as_str_0041d8f8);
}

/* 0x003709e8 (12 B) */
void av1_s7as_003709e8(void *p) {
    av1_s7as_00370208_ext(p, av1_s7as_str_0041d910);
}

/* 0x00375620 (112 B) */
void av1_s7as_00375620(u32 addr, s32 qwc) {
#if defined(__mips__)
    av1_s7as_00390218_ext();
    AV1_S7AS_REG32_V(0x1000b010U) = (addr & 0x0fffffffU) | 0x80000000U;
    AV1_S7AS_REG32_V(0x1000b020U) = (u32)(qwc >> 4);
    AV1_S7AS_REG32_V(0x1000b000U) = 0x100U;
    av1_s7as_00390260_ext();
#else
    (void)addr;
    (void)qwc;
#endif
}

/* 0x00375e50 (52 B) */
typedef struct Av1S7AsReq375e {
    u64 f0;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u64 f18;
    u32 f20;
    u32 f24;
    u32 f28;
} Av1S7AsReq375e;

/* 0x00377a48 (104 B) */
typedef struct Av1S7AsVec377a {
    f32 x;
    f32 y;
    f32 z;
    u32 w;
} Av1S7AsVec377a;

/* 0x0038db50 (36 B) */
void av1_s7as_0038db50(void) {
    av1_s7as_0038d590_ext();
    av1_s7as_003eb4b8[0] = 0;
}

/* 0x0038ed60 (44 B) */
void av1_s7as_0038ed60(u32 a0, const u32 *p) {
    (void)a0;
#if defined(__mips__)
    {
        typedef void (*Av1S7AsCb)(u32);
        if (p[0] != 0U) {
            ((Av1S7AsCb)p[0])(p[1]);
        }
        __asm__ volatile("sync\n\tei");
    }
#else
    (void)p;
#endif
}

/* 0x00399b80 (112 B) */
typedef struct Av1S7AsPack16 {
    u8 b[16];
} OPENTAK_PACKED Av1S7AsPack16;

s32 av1_s7as_00399b80(const Av1S7AsPack16 *v) {
    if (av1_s7as_gp_0042c2b8 != 0U) {
        *(Av1S7AsPack16 *)av1_s7as_004588e0 = *v;
    } else {
        *(Av1S7AsPack16 *)av1_s7as_00459230 = *v;
    }
    av1_s7as_004588d0[0] = 1U;
    return 1;
}

/* --- Batch 4B (ee-gcc 2.9 -G8) --- */

/* 0x0036cfe0 (128 B) */
s32 av1_s7as_0036cfe0(void) {
    av1_s7as_00456d80[0] = 0xfU;
    if (av1_s7as_0038e098_ext(av1_s7as_00456b40, 1, 0, av1_s7as_00456d80, 0x80,
                              av1_s7as_00456d80, 0x80, 0, 0) < 0) {
        return 0;
    }
    {
        s32 st = (s32)av1_s7as_00456d80[3];
        if (st == 1) {
            av1_s7as_003e96e0[0] = 0U;
        }
        return st;
    }
}

/* 0x0036dc08 (100 B) */
s32 av1_s7as_0036dc08(void) {
    av1_s7as_00456d80[0] = 0x12U;
    if (av1_s7as_0038e098_ext(av1_s7as_00456b40, 1, 0, av1_s7as_00456d80, 0x80,
                              av1_s7as_00456d80, 0x80, 0, 0) < 0) {
        return 0;
    }
    return (s32)av1_s7as_00456d80[3];
}

/* 0x003735d8 (136 B) */
void av1_s7as_003735d8(s32 *p, s32 shift, s32 delta, s32 off, s32 flag) {
    s32 lim = 16 << shift;
    s32 v = *p;
    if (flag != 0) {
        v >>= 1;
    }
    if (delta > 0) {
        v += ((delta - 1) << shift) + off + 1;
        if (v >= lim) {
            v -= (lim << 1);
        }
    } else if (delta < 0) {
        v -= ((~delta) << shift) + off + 1;
        if (v < -lim) {
            v += (lim << 1);
        }
    }
    *p = (flag != 0) ? (v << 1) : v;
}

/* 0x00374890 (144 B) */
void av1_s7as_00374890(void *p) {
    av1_s7as_00373e48_ext(p, 1);
    av1_s7as_00373e48_ext(p, 8);
    av1_s7as_00373e48_ext(p, 1);
    av1_s7as_00373e48_ext(p, 7);
    av1_s7as_00373e48_ext(p, 1);
    av1_s7as_00373e48_ext(p, 0x14);
    av1_s7as_00373e48_ext(p, 1);
    av1_s7as_00373e48_ext(p, 0x16);
    av1_s7as_00373e48_ext(p, 1);
    av1_s7as_00373e48_ext(p, 0x16);
}

/* 0x00375f40 (76 B) */
s32 av1_s7as_00375f40(void *p, s32 mode) {
    s32 r = av1_s7as_00375e88_ext(p, mode);
    av1_s7as_00375ea8_ext(p, mode);
    return r;
}

/* 0x00375f90 (68 B) */
s32 av1_s7as_00375f90(void *p) {
    s32 r = av1_s7as_00375e88_ext(p, 1);
    av1_s7as_00375ea8_ext(p, 1);
    return r;
}

/* 0x0038d758 (60 B) */
s32 av1_s7as_0038d758(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) {
    return av1_s7as_0038d620_ext(a0, 0, a1, a2, a3, t0, t1);
}

/* 0x0038d798 (60 B) */
s32 av1_s7as_0038d798(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) {
    return av1_s7as_0038d620_ext(a0, 1, a1, a2, a3, t0, t1);
}

/* 0x0036d780 (180 B) */
s32 av1_s7as_0036d780(s32 port, s32 slot, s32 a2, s32 a3) {
    u32 *pkt = av1_s7as_00456d80;
    s32 ret;
    pkt[3] = (u32)a2;
    pkt[4] = (u32)a3;
    pkt[0] = 6U;
    pkt[1] = (u32)port;
    pkt[2] = (u32)slot;
    ret = av1_s7as_0038e098_ext(av1_s7as_00456b40, 1, 0, pkt, 0x80, pkt, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    ret = (s32)pkt[5];
    if (ret == 1) {
        av1_s7as_0036d460(port, slot, 2);
        ret = (s32)pkt[5];
    }
    return ret;
}

/* 0x0036da88 (176 B) */
s32 av1_s7as_0036da88(s32 port, s32 slot, s32 a2) {
    u32 *pkt = av1_s7as_00456d80;
    s32 ret;
    pkt[3] = (u32)a2;
    pkt[0] = 0xaU;
    pkt[1] = (u32)port;
    pkt[2] = (u32)slot;
    ret = av1_s7as_0038e098_ext(av1_s7as_00456b40, 1, 0, pkt, 0x80, pkt, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    ret = (s32)pkt[4];
    if (ret == 1) {
        av1_s7as_0036d460(port, slot, 2);
        ret = (s32)pkt[4];
    }
    return ret;
}

/* 0x00374630 (160 B) */
void av1_s7as_00374630(u8 *self) {
    *(s32 *)(self + 0xe8) = 0;
    *(s32 *)(self + 0x854) = 1;
    *(s32 *)(self + 0x84c) = *(s32 *)(self + 0x850) + 1;
    av1_s7as_00373e48_ext(self, 1);
    av1_s7as_00373e48_ext(self, 5);
    av1_s7as_00373e48_ext(self, 6);
    av1_s7as_00373e48_ext(self, 1);
    av1_s7as_00373e48_ext(self, 6);
    av1_s7as_00373e48_ext(self, 6);
    *(s32 *)(self + 0x1a4) = av1_s7as_00373e48_ext(self, 1);
    *(s32 *)(self + 0x1a8) = av1_s7as_00373e48_ext(self, 1);
    av1_s7as_00374258_ext(self);
}

/* 0x003746d0 (196 B) */
void av1_s7as_003746d0(u8 *self) {
    if ((*(s32 *)(self + 0x840) = av1_s7as_00373e48_ext(self, 1)) != 0) {
        av1_s7as_00373980_ext(self);
        av1_s7as_00373950_ext(self, 0x50000000U);
        av1_s7as_00373980_ext(self);
    }
    if ((*(s32 *)(self + 0x844) = av1_s7as_00373e48_ext(self, 1)) != 0) {
        av1_s7as_00373980_ext(self);
        av1_s7as_00373950_ext(self, 0x58000000U);
        av1_s7as_00373980_ext(self);
    }
    if (av1_s7as_00373e48_ext(self, 1) != 0) {
        av1_s7as_00370208_ext(self, av1_s7as_str_0041db80);
    }
    if (av1_s7as_00373e48_ext(self, 1) != 0) {
        av1_s7as_00370208_ext(self, av1_s7as_str_0041dba8);
    }
}

/* --- Batch 6C (ee-gcc 2.9 -G8) --- */

/* 0x0038d5f8 (40 B) */
void av1_s7as_0038d5f8(s32 idx) {
#if defined(__mips__)
    if (idx < 0) {
        av1_s7as_0045a7e4[0][idx].fn = 0U;
    } else {
        av1_s7as_0045a7ec[0][idx].fn = 0U;
    }
#else
    if (idx < 0) {
        if (idx >= -8 && av1_s7as_0045a7e4[0] != NULL) {
            av1_s7as_0045a7e4[0][idx].fn = 0U;
        }
    } else if (idx < 8 && av1_s7as_0045a7ec[0] != NULL) {
        av1_s7as_0045a7ec[0][idx].fn = 0U;
    }
#endif
}

/* 0x0038d5c8 (44 B) */
void av1_s7as_0038d5c8(s32 idx, u32 fn, u32 arg) {
#if defined(__mips__)
    if (idx < 0) {
        av1_s7as_0045a7e4[0][idx].fn = fn;
        av1_s7as_0045a7e4[0][idx].arg = arg;
    } else {
        av1_s7as_0045a7ec[0][idx].fn = fn;
        av1_s7as_0045a7ec[0][idx].arg = arg;
    }
#else
    if (idx < 0) {
        if (idx >= -8 && av1_s7as_0045a7e4[0] != NULL) {
            av1_s7as_0045a7e4[0][idx].fn = fn;
            av1_s7as_0045a7e4[0][idx].arg = arg;
        }
    } else if (idx < 8 && av1_s7as_0045a7ec[0] != NULL) {
        av1_s7as_0045a7ec[0][idx].fn = fn;
        av1_s7as_0045a7ec[0][idx].arg = arg;
    }
#endif
}

/* 0x0038b8f0 (144 B) */
void av1_s7as_0038b8f0(void) {
#if defined(__mips__)
    volatile u32 *const stat = (volatile u32 *)0x1000f000;
    s32 prev = av1_s7as_00390218_ext();
    *stat = 4U;
    __asm__ volatile("sync");
    if (prev != 0) {
        av1_s7as_00390260_ext();
    }
    while ((*stat & 4U) == 0U) {
    }
    prev = av1_s7as_00390218_ext();
    *stat = 4U;
    __asm__ volatile("sync");
    if (prev != 0) {
        av1_s7as_00390260_ext();
    }
#endif
}

/* 0x0036fad0 (20 B) */
void av1_s7as_0036fad0(u32 *p, u32 a1, u32 a2) {
    p[0] = a1;
    p[2] = a1;
    p[1] = a2;
    p[3] = a1;
}

/* 0x00370260 (32 B) */
s32 av1_s7as_00370260(s32 *p, s32 a1, s32 a2) {
    p[1] = a1;
    p[2] = a2;
    p[3] = a1 >> 4;
    p[4] = a2 >> 4;
    return 1;
}

/* 0x00376130 (228 B) */
void av1_s7as_00376130(u32 *out) {
#if defined(__mips__)
    av1_s7as_003760c8_ext(1);
    out[0] = *(volatile u32 *)0x1000b410U;
    out[1] = *(volatile u32 *)0x1000b430U;
    out[2] = *(volatile u32 *)0x1000b420U;
    out[3] = *(volatile u32 *)0x1000b400U;
    while ((*(volatile u32 *)0x10002010U & 0xf0U) != 0U) {
    }
    av1_s7as_00376060_ext(0);
    out[4] = *(volatile u32 *)0x1000b010U;
    out[5] = *(volatile u32 *)0x1000b020U;
    out[6] = *(volatile u32 *)0x1000b000U;
    out[7] = *(volatile u32 *)0x10002020U;
    out[8] = *(volatile u32 *)0x10002010U;
#else
    (void)out;
#endif
}

/* 0x0036d8f8 (216 B) */
s32 av1_s7as_0036d8f8(s32 port, s32 slot, const u8 *src) {
    u8 *pkt = (u8 *)av1_s7as_00456d80;
    u8 *dst = pkt + 0x0c;
    s32 i;
    s32 ret;
    *(u32 *)(pkt + 0) = 8U;
    *(s32 *)(pkt + 4) = port;
    *(s32 *)(pkt + 8) = slot;
    for (i = 0; i < 6; i++) {
        dst[i] = src[i];
    }
    ret = av1_s7as_0038e098_ext(av1_s7as_00456b40, 1, 0, pkt, 0x80, pkt, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    ret = *(s32 *)(pkt + 0x14);
    if (ret == 1) {
        av1_s7as_0036d460(port, slot, 2);
        ret = *(s32 *)(pkt + 0x14);
    }
    return ret;
}
