#include "ps2_types.h"
#if !defined(__mips__)
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Sony SDK / libmpeg / libgraph / libm / libc / libgcc
 * (0x00368000..0x0039abc8).
 * Compiled with ee-gcc 2.9-ee-991111-01 (-O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections).
 */

#if defined(__mips__)
typedef u32 av1_s72as_uptr;
#define AV1_S72AS_REG32_NV(addr) (*(u32 *)(addr))
#define AV1_S72AS_REG32_V(addr) (*(volatile u32 *)(addr))
#define AV1_S72AS_REG64_NV(addr) (*(volatile u64 *)(addr))
#define AV1_S72AS_SCRATCH32(off) (*(volatile u32 *)(0x70000000U + (off)))
#define AV1_S72AS_UNCACHED_U32(p) ((u32)((u32)(p) | 0x20000000U))
#else
typedef uintptr_t av1_s72as_uptr;
extern volatile u32 av1_s72as_mmio_dummy;
extern volatile s64 av1_s72as_mmio_dummy64;
extern volatile u32 av1_s72as_scratch_dummy[16];
extern void av1_s72as_ptr32_write(void *base, s32 off, const void *p);
extern void *av1_s72as_ptr32_read(const void *base, s32 off);
static inline s16 av1_s72as_rd_s16_sdk(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline s32 av1_s72as_rd_s32_sdk(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline u32 av1_s72as_rd_u32_sdk(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline void av1_s72as_wr_s32_sdk(void *base, s32 off, s32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
static inline void av1_s72as_wr_u32_sdk(void *base, s32 off, u32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
#define AV1_S72AS_REG32_NV(addr) (*((void)(addr), &av1_s72as_mmio_dummy))
#define AV1_S72AS_REG32_V(addr) (*((void)(addr), &av1_s72as_mmio_dummy))
#define AV1_S72AS_REG64_NV(addr) (*((void)(addr), &av1_s72as_mmio_dummy64))
#define AV1_S72AS_SCRATCH32(off) (av1_s72as_scratch_dummy[(off) / 4U])
#define AV1_S72AS_UNCACHED_U32(p) ((u32)(uintptr_t)(p))
#endif

typedef struct Av1S72AsPadSlot {
    u8 *buf;
    u8 *pkt_buf;
    u32 words[2];
    s32 active;
    u32 tail[2];
} Av1S72AsPadSlot;

typedef struct Av1S72AsSifQ {
    u32 val;
    u32 f4;
    u8 *p8;
    u8 *pc;
} Av1S72AsSifQ;

typedef struct Av1S72AsMcSlot {
    u64 data;
    u64 mask;
} Av1S72AsMcSlot;

typedef struct Av1S72AsDmaVec {
    f32 x;
    f32 y;
    f32 z;
} Av1S72AsDmaVec;

typedef struct Av1S72AsIntcEntry {
    void *fn;
    void *arg;
    u8 pad[8];
} Av1S72AsIntcEntry;

typedef struct Av1S72AsSifClient {
    u32 f00[9];
    s32 active;
    u8 pad[24];
} Av1S72AsSifClient;

typedef struct Av1S72AsCdDev {
    volatile s32 fd;
    u32 f04;
    u32 f08;
    u32 f0c;
    void *f10;
    void *f14;
    void *f18;
    u32 pad;
} Av1S72AsCdDev;

typedef struct Av1S72AsCdCfg {
    s16 f00;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    s8 f08[16];
} Av1S72AsCdCfg;

typedef struct Av1S72AsRpcPkt {
    u32 f00[5];
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
} Av1S72AsRpcPkt;

typedef struct Av1S72AsQ {
    u32 f00[5];
    u8 *p14;
    s32 cap;
    u8 *p1c;
    s32 max;
    s32 idx;
} Av1S72AsQ;

typedef struct Av1S72AsCdStat {
    u32 status;
    u8 buf[4];
} Av1S72AsCdStat;

/* --- External symbols --- */
extern u8 *av1_s72as_gp_0042c2c4;
extern u8 *av1_s72as_gp_0042c2c0;
extern u8 *av1_s72as_gp_0042c2bc;
extern u32 av1_s72as_gp_0042c2c8;
extern f32 av1_s72as_gp_004289e8;
extern f32 av1_s72as_004289ec[3];
extern f32 av1_s72as_004289f0[3];
extern f32 av1_s72as_004289f4[3];
extern u32 av1_s72as_gp_00428afc;
extern u32 av1_s72as_003e9a10[16];
extern u8 av1_s72as_0045a2c0[32];
extern s16 av1_s72as_003e99c0[8];
extern u8 av1_s72as_003e99c3[16];
extern u8 av1_s72as_003e99c6[16];
extern u8 av1_s72as_003e99c7[16];
extern s8 av1_s72as_003e99c8[16];
extern u8 av1_s72as_0045d9e8[16];
extern u8 av1_s72as_00459860[16];
extern u8 av1_s72as_004598a0[16];
extern u8 av1_s72as_00459900[16];
extern u32 av1_s72as_003e5700[32];
extern Av1S72AsPadSlot av1_s72as_00456b90[2][4];
extern u32 av1_s72as_003eb4b0[4];
extern Av1S72AsMcSlot av1_s72as_003e9730[10];
extern s32 av1_s72as_003e9728[4];
extern s32 av1_s72as_003e972c[4];
extern s32 av1_s72as_003eb548[4];
extern s32 av1_s72as_003eb540[4];
extern s32 av1_s72as_003eb554[4];
extern u8 av1_s72as_0045d2c0[0x200];
extern u8 av1_s72as_0045d580[0x40];
extern u8 av1_s72as_004573c0[0x400];
extern Av1S72AsIntcEntry av1_s72as_0045d540;
extern u8 av1_s72as_0045c180[0x40];
extern u8 av1_s72as_00456b40[32];
extern u32 av1_s72as_00456d80[8];
extern Av1S72AsSifClient av1_s72as_00456e00;
extern u32 av1_s72as_00456e80[16];
extern u8 av1_s72as_004583c0[16];
extern Av1S72AsCdDev av1_s72as_0045a3d0;
extern u8 av1_s72as_0045a400[32];
extern u8 av1_s72as_0045a540[32];
extern const u8 av1_s72as_0038c4c8[16];
extern const u8 av1_s72as_0036e390_ext[16];
extern s32 av1_s72as_003eacf8[4];
extern const char av1_s72as_str_0041d838[32];
extern const char av1_s72as_str_0041db00[48];
extern const char av1_s72as_str_0041dc60[16];
extern const char av1_s72as_str_0041dc70[32];
extern const char av1_s72as_str_0041dc88[32];

extern s32 av1_s72as_0038b490_ext(u32 a0);
extern void av1_s72as_00393cf0_ext(u32 a0);
extern void av1_s72as_003778e8_ext(u8 *p);
extern void av1_s72as_0038b1e0_ext(u32 a0, const void *s, u32 a2);
extern s32 av1_s72as_0038b350_ext(void);
extern void av1_s72as_0038b380_ext(void);
extern void av1_s72as_0036fe48_ext(void *p);
extern void av1_s72as_0036fce8_ext(void *p);
extern s32 av1_s72as_00376818_ext(void);
extern void av1_s72as_00376bc0_ext(void *p, s32 a1);
extern void av1_s72as_0037b488_ext(u8 *p);
extern void av1_s72as_0037a808_ext(u8 *p);
extern void av1_s72as_0037b258_ext(u8 *p);
extern void av1_s72as_00396cb8_ext(void *p);
extern void av1_s72as_00397cc0_ext(f32 f);
extern s32 av1_s72as_00376710_ext(void);
extern void av1_s72as_0038b510_ext(u32 *out);
extern void av1_s72as_0038b770_ext(u8 *out, s32 a1, s32 a2);
extern void *av1_s72as_0021ca78_ext(s32 sz, s32 align, s32 flags);
extern void *av1_s72as_00380c84_ext(void *dst, const void *src, s32 n);
extern void av1_s72as_00396578_ext(s32 a0, s32 a1);
extern void av1_s72as_0021d098_ext(void *p);
extern s32 av1_s72as_00375ea8_ext(void *p, s32 z);
extern void av1_s72as_00372778_ext(s32 a0);
extern void av1_s72as_0038bca0_ext(void *lo, void *hi);
extern void av1_s72as_0038cc58_ext(const char *fmt, void *va);
extern void av1_s72as_0038d798_ext(u32 a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1);
extern void av1_s72as_003780c0_ext(void *p, s32 mode);
extern void av1_s72as_00377b00_ext(void *p, s32 mode);
extern void av1_s72as_0021d2b8_ext(void *p);
extern void av1_s72as_0038e728_ext(void);
extern s32 av1_s72as_0038b4a0_ext(s32 sid);
extern s32 av1_s72as_0038b480_ext(s32 sid);
extern s32 av1_s72as_0038b4b0_ext(s32 sid);
extern s32 av1_s72as_0038dec8_ext(void *p, u32 a1, s32 a2);
extern s32 av1_s72as_00381438_ext(const char *s);
extern void av1_s72as_0038ec90_ext(s32 a0);
extern void av1_s72as_0038ed90_ext(void);
extern void av1_s72as_00390260_ext(void);
extern void av1_s72as_0038ecc0_ext(void);
extern u8 *av1_s72as_0036bcd8_ext(void);
extern s64 av1_s72as_0038b980_ext(void);
extern void av1_s72as_00399b80_ext(void *p);
extern s32 av1_s72as_0038e098_ext(void *p, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0);
extern void av1_s72as_00376438_ext(void);
extern void av1_s72as_00376368_ext(s32 a0, s32 a1);
extern s32 av1_s72as_0038f020_ext(const char *p, s32 flags);
extern void av1_s72as_00381fe8_ext(const char *fmt, ...);
extern s32 av1_s72as_00390218_ext(void);
extern s32 av1_s72as_00376760_ext(void);
extern s32 av1_s72as_0038f428_ext(s32 fd, void *buf, s32 n);
extern void av1_s72as_0038f2a8_ext(s32 fd);
extern void av1_s72as_00370208_ext(void *p, const char *s);
extern void av1_s72as_00375200_ext(void *p, u32 a1, u32 a2, u32 a3);
extern void av1_s72as_00375310_ext(void *p, u32 a1, u32 a2);
extern s32 av1_s72as_0038b6e0_ext(s32 a0);
extern s32 av1_s72as_003905a0_ext(s32 a0, void *a1, const void *a2);
extern u32 av1_s72as_0036cce8_ext(s32 port, s32 slot);
extern s32 av1_s72as_00373e48_ext(void *p, s32 tag);
extern void av1_s72as_00374570_ext(void *p);
extern void av1_s72as_00374258_ext(void *p);
extern void av1_s72as_003745b8_ext(void *p, s32 a1);
extern void av1_s72as_0038b440_ext(void);
extern s32 *av1_s72as_00380be0_ext(void);
extern void av1_s72as_0038dc20_ext(u32 a0);
extern void *av1_s72as_0038ddc8_ext(void *a0, void *a1);
extern void av1_s72as_0036fa70_ext(void *p);
extern s32 av1_s72as_0038c978_ext(void);
extern void av1_s72as_0038b8f0_ext(void);

/* Forward declarations for same-TU calls */
u8 *av1_s72as_0038dc40(Av1S72AsQ *q);
u8 *av1_s72as_0036d300(s32 port, s32 slot);
u8 *av1_s72as_0038c420(u32 val);

/* 0x0036a8f8 (36 B) */
void av1_s72as_0036a8f8(u32 a0, u32 a1, u32 a2) {
    (void)a0;
    (void)a1;
    av1_s72as_0038b490_ext(a2);
#if defined(__mips__)
    __asm__ volatile("sync\n\tei");
#endif
}

/* 0x0038c420 (36 B) */
u8 *av1_s72as_0038c420(u32 val) {
    Av1S72AsSifQ *sq = (Av1S72AsSifQ *)av1_s72as_0045a2c0;
    u8 *base = av1_s72as_0045a2c0 + 0x10;
    sq->val = val;
    sq->f4 = 0U;
    sq->pc = base;
    sq->p8 = base;
    return (u8 *)sq;
}

/* 0x003768e8 (44 B) */
u8 av1_s72as_003768e8(u8 bin) {
    return (u8)((bin / 10U) * 6 + bin);
}

/* 0x0038dc40 (48 B) */
u8 *av1_s72as_0038dc40(Av1S72AsQ *q) {
#if !defined(__mips__)
    s32 cap;
    s32 idx;
    s32 rem;
    u8 *p14;
    if (q == NULL) {
        return NULL;
    }
    cap = av1_s72as_rd_s32_sdk((const void *)(uintptr_t)q, 0x18);
    if (cap == 0) {
        return NULL;
    }
    idx = av1_s72as_rd_s32_sdk((const void *)(uintptr_t)q, 0x24);
    rem = idx % cap;
    av1_s72as_wr_s32_sdk((void *)(uintptr_t)q, 0x24, rem + 1);
    p14 = (u8 *)av1_s72as_ptr32_read((const void *)(uintptr_t)q, 0x14);
    if (p14 == NULL) {
        return NULL;
    }
    return p14 + (rem << 6);
#else
    q->idx = q->idx % q->cap;
    return q->p14 + (q->idx++ << 6);
#endif
}

/* 0x0038dc70 (64 B) */
u8 *av1_s72as_0038dc70(Av1S72AsQ *q, s32 idx) {
#if !defined(__mips__)
    s32 max;
    u8 *p1c;
    if (q == NULL) {
        return NULL;
    }
    max = av1_s72as_rd_s32_sdk((const void *)(uintptr_t)q, 0x20);
    if (idx < 0 || idx >= max) {
        return av1_s72as_0038dc40(q);
    }
    p1c = (u8 *)av1_s72as_ptr32_read((const void *)(uintptr_t)q, 0x1c);
    if (p1c == NULL) {
        return NULL;
    }
    return p1c + (idx << 6);
#else
    if (idx < 0 || idx >= q->max) {
        return av1_s72as_0038dc40(q);
    }
    return q->p1c + (idx << 6);
#endif
}

/* 0x0036e3b8 (68 B) */
void av1_s72as_0036e3b8(u16 a0) {
    const void *cb = av1_s72as_0036e390_ext;
    s32 tid = av1_s72as_0038b350_ext();
    av1_s72as_0038b1e0_ext((u32)a0, cb, (u32)tid);
    av1_s72as_0038b380_ext();
}

/* 0x00376c50 (72 B) */
void av1_s72as_00376c50(void *p) {
    s32 base = av1_s72as_00376760_ext();
    s32 off = av1_s72as_00376818_ext() * 60 - 540;
    av1_s72as_00376bc0_ext(p, base + off);
}

/* 0x0036d300 (96 B) */
u8 *av1_s72as_0036d300(s32 port, s32 slot) {
    u8 *p;
    s32 off;
#if !defined(__mips__)
    if (port < 0 || port >= 2 || slot < 0 || slot >= 4) {
        return NULL;
    }
#endif
    p = av1_s72as_00456b90[port][slot].buf;
#if !defined(__mips__)
    if (p == NULL) {
        return NULL;
    }
#endif
    av1_s72as_0038bca0_ext(p, p + 0x100);
#if !defined(__mips__)
    off = (av1_s72as_rd_s32_sdk(p, 0x58) < av1_s72as_rd_s32_sdk(p, 0xd8)) << 7;
#else
    off = (*(s32 *)(p + 0x58) < *(s32 *)(p + 0xd8)) << 7;
#endif
    return p + off;
}

/* 0x003700a0 (96 B) */
void av1_s72as_003700a0(u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    av1_s72as_00372778_ext(1);
    av1_s72as_ptr32_write(self, 0x590, NULL);
    av1_s72as_ptr32_write(self, 0x594, NULL);
    av1_s72as_ptr32_write(self, 0x6d0, NULL);
    av1_s72as_ptr32_write(self, 0x6d4, NULL);
    av1_s72as_wr_u32_sdk(self, 0x810, 0U);
#else
    u8 *spad = (u8 *)0x70000000U;
    av1_s72as_00372778_ext(1);
    *(u8 **)(self + 0x590) = spad;
    *(u8 **)(self + 0x594) = spad + 0x1800;
    *(u8 **)(self + 0x6d0) = spad + 0x1b00;
    *(u8 **)(self + 0x6d4) = spad + 0x3300;
    *(u32 *)(self + 0x810) = 0U;
#endif
}

/* 0x0038d258 (96 B) */
void av1_s72as_0038d258(const char *fmt, ...) {
#if defined(__mips__)
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 56);
    s32 prev = av1_s72as_003eb4b0[0];
    av1_s72as_003eb4b0[0] = (s32)(u32)av1_s72as_0038c978_ext;
    av1_s72as_0038cc58_ext(fmt, ap);
    av1_s72as_003eb4b0[0] = prev;
#else
    va_list ap;
    s32 prev;
    va_start(ap, fmt);
    prev = (s32)av1_s72as_003eb4b0[0];
    av1_s72as_0038cc58_ext(fmt, &ap);
    av1_s72as_003eb4b0[0] = (u32)prev;
    va_end(ap);
#endif
}

/* 0x0038dd68 (96 B) */
void av1_s72as_0038dd68(const Av1S72AsRpcPkt *src, Av1S72AsQ *q) {
    Av1S72AsRpcPkt *pkt = (Av1S72AsRpcPkt *)av1_s72as_0038dc40(q);
    u32 f14;
    u32 f1c;
#if !defined(__mips__)
    if (src == NULL || pkt == NULL) {
        return;
    }
    f14 = av1_s72as_rd_u32_sdk((const void *)(uintptr_t)src, 0x14);
    f1c = av1_s72as_rd_u32_sdk((const void *)(uintptr_t)src, 0x1c);
    av1_s72as_wr_u32_sdk((void *)(uintptr_t)pkt, 0x14, f14);
    av1_s72as_wr_u32_sdk((void *)(uintptr_t)pkt, 0x1c, f1c);
    av1_s72as_wr_u32_sdk((void *)(uintptr_t)pkt, 0x20, 0x8000000cU);
    av1_s72as_0038d798_ext(0x80000008U, pkt, 0x40U,
                           av1_s72as_rd_u32_sdk((const void *)(uintptr_t)src, 0x20),
                           av1_s72as_rd_u32_sdk((const void *)(uintptr_t)src, 0x24),
                           av1_s72as_rd_u32_sdk((const void *)(uintptr_t)src, 0x28));
#else
    f14 = src->f14;
    f1c = src->f1c;
    pkt->f14 = f14;
    pkt->f1c = f1c;
    pkt->f20 = 0x8000000cU;
    av1_s72as_0038d798_ext(0x80000008U, pkt, 0x40U, src->f20, src->f24, src->f28);
#endif
}

/* 0x0038e810 (108 B) */
u8 *av1_s72as_0038e810(u32 idx) {
    u8 *res;
    av1_s72as_0038e728_ext();
    av1_s72as_0038b4a0_ext(av1_s72as_003eb548[0]);
    if (idx >= 32U) {
        av1_s72as_0038b480_ext(av1_s72as_003eb548[0]);
        return NULL;
    }
    res = av1_s72as_0045d2c0 + (idx << 4);
    av1_s72as_0038b480_ext(av1_s72as_003eb548[0]);
    return res;
}

/* 0x0038e788 (136 B) */
u8 *av1_s72as_0038e788(void) {
    u8 *p;
    u8 *end;
    av1_s72as_0038e728_ext();
    av1_s72as_0038b4a0_ext(av1_s72as_003eb548[0]);
    p = av1_s72as_0045d2c0;
    end = p + 0x200;
    while (p < end) {
#if !defined(__mips__)
        if (av1_s72as_rd_u32_sdk(p, 4) == 0U) {
            av1_s72as_wr_u32_sdk(p, 4, 0x10000000U);
            av1_s72as_0038b480_ext(av1_s72as_003eb548[0]);
            return p;
        }
#else
        if (*(u32 *)(p + 4) == 0U) {
            *(u32 *)(p + 4) = 0x10000000U;
            av1_s72as_0038b480_ext(av1_s72as_003eb548[0]);
            return p;
        }
#endif
        p += 0x10;
    }
    av1_s72as_0038b480_ext(av1_s72as_003eb548[0]);
    return NULL;
}

/* 0x0038ecd0 (144 B) */
void *av1_s72as_0038ecd0(void *fn, void *arg) {
    void *prev;
    Av1S72AsIntcEntry *e = &av1_s72as_0045d540;
    av1_s72as_0038ec90_ext(27);
    if (av1_s72as_003eb540[0] == 0) {
        av1_s72as_0038ed90_ext();
    }
    av1_s72as_00390218_ext();
    prev = e->fn;
    e->arg = arg;
    e->fn = fn;
    av1_s72as_00390260_ext();
    av1_s72as_0038ecc0_ext();
    return prev;
}

/* 0x0036c018 (148 B) */
s32 av1_s72as_0036c018(void) {
    s16 *p = (s16 *)av1_s72as_0036bcd8_ext();
#if !defined(__mips__)
    if (p == NULL) {
        return 0;
    }
    if (av1_s72as_rd_s32_sdk(p, 8) == 0) {
        av1_s72as_0038b8f0_ext();
        if (av1_s72as_rd_s16_sdk(p, 0) == 1) {
            return (s32)((AV1_S72AS_REG64_NV(0x12001000U) >> 13) & 1ULL);
        }
    } else {
        s64 reg = av1_s72as_0038b980_ext();
        s64 field = (reg >> 13) & 1;
        if (av1_s72as_rd_s16_sdk(p, 0) == 1) {
            return (s32)field;
        }
    }
#else
    if (*(s32 *)(p + 4) == 0) {
        av1_s72as_0038b8f0_ext();
        if (p[0] == 1) {
            return (s32)((AV1_S72AS_REG64_NV(0x12001000U) >> 13) & 1ULL);
        }
    } else {
        s64 reg = av1_s72as_0038b980_ext();
        s64 field = (reg >> 13) & 1;
        if (p[0] == 1) {
            return (s32)field;
        }
    }
#endif
    return 1;
}

/* 0x0036cf40 (156 B) */
s32 av1_s72as_0036cf40(void) {
    s32 i;
    u32 *pkt;
    s32 ret;
    for (i = 0; i < 4; i++) {
        av1_s72as_00456b90[0][i].active = 0;
        av1_s72as_00456b90[0][i].tail[1] = 0U;
        av1_s72as_00456b90[0][i].tail[0] = 0U;
        av1_s72as_00456b90[1][i].active = 0;
        av1_s72as_00456b90[1][i].tail[1] = 0U;
        av1_s72as_00456b90[1][i].tail[0] = 0U;
    }
    pkt = av1_s72as_00456d80;
    pkt[0] = 0x10U;
    pkt[4] = 0U;
    ret = av1_s72as_0038e098_ext(av1_s72as_00456b40, 1, 0, pkt, 0x80, pkt, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return (s32)pkt[3];
}

/* 0x00376670 (156 B) */
s8 *av1_s72as_00376670(void) {
    s8 *p = av1_s72as_003e99c8;
    if (p[0] == 0) {
        s32 fd = av1_s72as_0038f020_ext(av1_s72as_str_0041dc60, 1);
        if (fd == -1) {
            av1_s72as_00381fe8_ext(av1_s72as_str_0041dc70, p);
        }
        if (av1_s72as_0038f428_ext(fd, av1_s72as_003e99c8, 14) == -1) {
            av1_s72as_00381fe8_ext(av1_s72as_str_0041dc88);
        }
        av1_s72as_0038f2a8_ext(fd);
    }
    return av1_s72as_003e99c8;
}

/* 0x0036d838 (192 B) */
s32 av1_s72as_0036d838(s32 port, s32 slot, const u8 *src) {
    u8 *p = av1_s72as_0036d300(port, slot);
    u8 *pkt;
    u8 *dst;
    s32 i;
    s32 res;
#if !defined(__mips__)
    if (p == NULL || src == NULL) {
        return 0;
    }
#endif
    if (p[0x72] != 1U) {
        return 0;
    }
    pkt = av1_s72as_00456b90[port][slot].pkt_buf;
#if !defined(__mips__)
    if (pkt == NULL) {
        return 0;
    }
#endif
    dst = pkt + 0x0c;
    for (i = 0; i < 6; i++) {
        dst[i] = src[i];
    }
    res = 1;
#if !defined(__mips__)
    av1_s72as_wr_s32_sdk(pkt, 4, 1);
    av1_s72as_wr_s32_sdk(pkt, 8, 6);
#else
    *(s32 *)(pkt + 4) = 1;
    *(s32 *)(pkt + 8) = 6;
#endif
    if (av1_s72as_0036cce8_ext(port, slot) != 1U) {
        res = 0;
    }
    return res;
}

/* 0x00374190 (196 B) */
void av1_s72as_00374190(u8 *self) {
    s32 tag;
    s32 pic;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    tag = av1_s72as_00373e48_ext(self, 10);
    av1_s72as_wr_s32_sdk(self, 0x150, av1_s72as_00373e48_ext(self, 3));
    av1_s72as_00373e48_ext(self, 0x10);
    pic = av1_s72as_rd_s32_sdk(self, 0x150);
    if (pic == 2 || pic == 3) {
        av1_s72as_wr_s32_sdk(self, 0x154, av1_s72as_00373e48_ext(self, 1));
        av1_s72as_wr_s32_sdk(self, 0x158, av1_s72as_00373e48_ext(self, 3));
        pic = av1_s72as_rd_s32_sdk(self, 0x150);
    }
    if (pic == 3) {
        av1_s72as_wr_s32_sdk(self, 0x15c, av1_s72as_00373e48_ext(self, 1));
        av1_s72as_wr_s32_sdk(self, 0x160, av1_s72as_00373e48_ext(self, 3));
    }
#else
    tag = av1_s72as_00373e48_ext(self, 10);
    *(s32 *)(self + 0x150) = av1_s72as_00373e48_ext(self, 3);
    av1_s72as_00373e48_ext(self, 0x10);
    pic = *(s32 *)(self + 0x150);
    if (pic == 2 || pic == 3) {
        *(s32 *)(self + 0x154) = av1_s72as_00373e48_ext(self, 1);
        *(s32 *)(self + 0x158) = av1_s72as_00373e48_ext(self, 3);
        pic = *(s32 *)(self + 0x150);
    }
    if (pic == 3) {
        *(s32 *)(self + 0x15c) = av1_s72as_00373e48_ext(self, 1);
        *(s32 *)(self + 0x160) = av1_s72as_00373e48_ext(self, 3);
    }
#endif
    av1_s72as_00374570_ext(self);
    av1_s72as_00374258_ext(self);
    av1_s72as_003745b8_ext(self, tag);
}

/* 0x0036d248 (184 B) */
s32 av1_s72as_0036d248(s32 port, s32 slot) {
    u32 *pkt;
    s32 ret;
#if !defined(__mips__)
    if (port < 0 || port >= 2 || slot < 0 || slot >= 4) {
        return 0;
    }
#endif
    if (av1_s72as_00456b90[port][slot].active == 0) {
        return 0;
    }
    pkt = av1_s72as_00456d80;
    pkt[0] = 0x0eU;
    pkt[1] = (u32)port;
    pkt[2] = (u32)slot;
    pkt[4] = 1U;
    ret = av1_s72as_0038e098_ext(av1_s72as_00456b40, 1, 0, pkt, 0x80, pkt, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    av1_s72as_00456b90[port][slot].active = 0;
    return (s32)pkt[3];
}

/* 0x0036dfa0 (180 B) */
s32 av1_s72as_0036dfa0(s32 a0) {
    s32 res;
    Av1S72AsSifClient *c;
    if (av1_s72as_0038b4b0_ext(av1_s72as_003e972c[0]) < 0) {
        return -200;
    }
    c = &av1_s72as_00456e00;
    if (c->active == 0) {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
        return -100;
    }
    av1_s72as_00456e80[0] = (u32)a0;
    res = av1_s72as_0038e098_ext(c, 3, 1, av1_s72as_00456e80, 0x30,
                                 av1_s72as_004583c0, 4, 0, 0);
    if (res == 0) {
        av1_s72as_003e9728[0] = 3;
    } else {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
    }
    return res;
}

/* 0x0036e968 (180 B) */
s32 av1_s72as_0036e968(s32 a0) {
    s32 res;
    Av1S72AsSifClient *c;
    if (av1_s72as_0038b4b0_ext(av1_s72as_003e972c[0]) < 0) {
        return -200;
    }
    c = &av1_s72as_00456e00;
    if (c->active == 0) {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
        return -100;
    }
    av1_s72as_00456e80[0] = (u32)a0;
    res = av1_s72as_0038e098_ext(c, 10, 1, av1_s72as_00456e80, 0x30,
                                 av1_s72as_004583c0, 4, 0, 0);
    if (res == 0) {
        av1_s72as_003e9728[0] = 10;
    } else {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
    }
    return res;
}

/* 0x0036e8a0 (200 B) */
s32 av1_s72as_0036e8a0(s32 a0, s32 a1) {
    s32 res;
    Av1S72AsSifClient *c;
    u32 *pkt;
    if (av1_s72as_0038b4b0_ext(av1_s72as_003e972c[0]) < 0) {
        return -200;
    }
    c = &av1_s72as_00456e00;
    if (c->active == 0) {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
        return -100;
    }
    pkt = av1_s72as_00456e80;
    pkt[2] = (u32)a1;
    pkt[1] = (u32)a0;
    res = av1_s72as_0038e098_ext(c, 0x10, 1, pkt, 0x30,
                                 av1_s72as_004583c0, 4, 0, 0);
    if (res == 0) {
        av1_s72as_003e9728[0] = 0x10;
    } else {
        av1_s72as_0038b480_ext(av1_s72as_003e972c[0]);
    }
    return res;
}
