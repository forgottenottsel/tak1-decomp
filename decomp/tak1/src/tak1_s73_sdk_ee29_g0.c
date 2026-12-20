#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

extern u8 av1_s73as_mmio_dummy[4096];
void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr_read(const void *base, s32 off);

static inline u32 av1_s73as_rd_u32_e29g0(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_e29g0(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u32_e29g0(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_e29g0(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
typedef uintptr_t av1_s73as_uptr_e29g0;
#else
typedef u32 av1_s73as_uptr_e29g0;
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 SDK Unit (ee29 -G0):
 * ee-gcc -O2 -G0 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections
 */

extern const char av1_s73as_str_0041d1e8[];
extern const char av1_s73as_str_0041d1f8[];
extern u8 av1_s73as_003e7c00[256];
extern u8 av1_s73as_003e8d50[256];
extern u8 av1_s73as_003e8d80[256];
extern u8 av1_s73as_003e95c8[256];
extern u8 av1_s73as_0045c180[256];
extern s32 av1_s73as_003e7ba0;
extern s32 av1_s73as_003e7ba4;
extern s32 av1_s73as_003e7ba8;
extern s32 av1_s73as_003e7bac;
extern s32 av1_s73as_003e7bb0;
extern s32 av1_s73as_003e7bbc;
extern s32 av1_s73as_003e7b90;

extern void av1_s73as_0036afa8(s32 a0);
extern s32 av1_s73as_0036b2c0(s32 a0);
extern void av1_s73as_0036a920(u16 intr);
extern void av1_s73as_00376438(void);
extern void av1_s73as_0036ac00(void);
extern void av1_s73as_0036a8f8(void);
extern void av1_s73as_0038b1e0(u32 a0, void (*fn)(void), void *a2);
extern s32 av1_s73as_0038b460(void *param);
extern void av1_s73as_0038b470(s32 sid);
extern s32 av1_s73as_0038b480(s32 sid);
extern void av1_s73as_0038b4a0(s32 sid);
extern void av1_s73as_0038d258(const char *fmt);
extern void av1_s73as_0038d5c8(u32 a0, void (*fn)(void), s32 a2);
extern s32 av1_s73as_0038e098(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg);
extern s32 av1_s73as_0038e288(const u8 *p);
extern s32 av1_s73as_00390218(void);
extern void av1_s73as_00390260(void);

/* 0x0036ac40 (100 B): register SIF DMA interrupt handler and mark ready */
#if defined(__mips__) /* host build: defined once in another unit */
s32 av1_s73as_0036ac40(void)
{
    av1_s73as_003e7ba4 = 1;
    av1_s73as_00390218();
    av1_s73as_0038d5c8(0x80000012U, av1_s73as_0036ac00, 0);
    av1_s73as_00390260();
    av1_s73as_003e7ba4 = 0;
    av1_s73as_003e7bbc = 1;
    return 1;
}
#endif


/* 0x0036a920 (104 B): create semaphore and signal via INTC interrupt */
void av1_s73as_0036a920(u16 intr)
{
    s32 param[8];
    s32 sid;
    param[1] = 1;
    param[2] = 0;
    param[5] = 0;
    sid = av1_s73as_0038b460(param);
    av1_s73as_0038b1e0((u32)intr, av1_s73as_0036a8f8, (void *)(av1_s73as_uptr_e29g0)sid);
    av1_s73as_0038b4a0(sid);
    av1_s73as_0038b470(sid);
}

/* 0x0036b250 (108 B): check/wait SIF command status */
#if defined(__mips__) /* host build: defined once in another unit */
s32 av1_s73as_0036b250(s32 nowait)
{
    if (nowait == 0) {
        if (av1_s73as_003e7b90 > 0) {
            av1_s73as_0038d258(av1_s73as_str_0041d1f8);
        }
        while (av1_s73as_0038e288(av1_s73as_003e95c8) != 0) {
            av1_s73as_0036a920(60);
        }
        return 0;
    }
    return av1_s73as_0038e288(av1_s73as_003e95c8);
}
#endif


/* 0x0036aae0 (148 B): initialize SIF command semaphores */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0036aae0(void)
{
    s32 param[8];
    if (av1_s73as_003e7ba8 == -1 || av1_s73as_003e7bac == -1) {
        param[5] = 0;
        param[2] = 1;
        param[1] = 1;
        av1_s73as_003e7ba8 = av1_s73as_0038b460(param);
        av1_s73as_003e7bac = av1_s73as_0038b460(param);
        param[2] = 0;
        av1_s73as_003e7ba0 = av1_s73as_0038b460(param);
        av1_s73as_003e7bb0 = 0;
    }
}
#endif


/* 0x0036b118 (152 B): send SIF get reg/status command and wait */
#if defined(__mips__) /* host build: defined once in another unit */
s32 av1_s73as_0036b118(void)
{
    av1_s73as_0036afa8(2);
    if (av1_s73as_0038e098(av1_s73as_003e8d50, 14, 0, 0, 0, av1_s73as_003e7c00, 4, 0, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7ba8);
        return 0;
    }
#if !defined(__mips__)
    av1_s73as_0038b480(av1_s73as_003e7ba8);
    return av1_s73as_rd_s32_e29g0(av1_s73as_003e7c00, 0);
#else
    {
        s32 val = *(s32 *)((u32)av1_s73as_003e7c00 | 0x20000000U);
        av1_s73as_0038b480(av1_s73as_003e7ba8);
        return val;
    }
#endif
}
#endif


/* 0x0036b9b8 (152 B): send SIF get reg 3 command */
s32 av1_s73as_0036b9b8(void)
{
    if (av1_s73as_0036b2c0(3) == 0) {
        return -1;
    }
    if (av1_s73as_0038e098(av1_s73as_003e95c8, 4, 0, 0, 0, av1_s73as_003e8d80, 4, 0, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return -1;
    }
#if !defined(__mips__)
    av1_s73as_0038b480(av1_s73as_003e7bac);
    return av1_s73as_rd_s32_e29g0(av1_s73as_003e8d80, 0);
#else
    {
        s32 val = *(s32 *)((u32)av1_s73as_003e8d80 | 0x20000000U);
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return val;
    }
#endif
}

/* 0x0038e2c8 (148 B): append packet to global queue */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0038e2c8(u8 *pkt, s32 tag)
{
#if !defined(__mips__)
    u8 *cur;
    if (pkt == NULL) {
        return;
    }
    av1_s73as_00390218();
    av1_s73as_wr_s32_e29g0(pkt, 0x00, tag);
    av1_s73as_wr_u32_e29g0(pkt, 0x04, 0U);
    av1_s73as_wr_u32_e29g0(pkt, 0x08, 0U);
    av1_s73as_wr_u32_e29g0(pkt, 0x0c, 0U);
    av1_s73as_wr_u32_e29g0(pkt, 0x10, 0U);
    av1_s73as_wr_u32_e29g0(pkt, 0x14, 0U);
    cur = (u8 *)av1_s73as_ptr_read(av1_s73as_0045c180, 0x28);
    if (cur == NULL) {
        av1_s73as_ptr32_write(av1_s73as_0045c180, 0x28, pkt);
    } else {
        u32 steps = 0U;
        while (av1_s73as_ptr_read(cur, 0x14) != NULL && steps < 4096U) {
            cur = (u8 *)av1_s73as_ptr_read(cur, 0x14);
            steps++;
        }
        av1_s73as_ptr32_write(cur, 0x14, pkt);
    }
    av1_s73as_00390260();
#else
    u8 *head;
    av1_s73as_00390218();
    *(s32 *)(pkt + 0x00) = tag;
    *(u32 *)(pkt + 0x04) = 0U;
    *(u32 *)(pkt + 0x08) = 0U;
    *(u32 *)(pkt + 0x0c) = 0U;
    *(u32 *)(pkt + 0x10) = 0U;
    *(u32 *)(pkt + 0x14) = 0U;
    head = *(u8 **)(av1_s73as_0045c180 + 0x28);
    if (head == NULL) {
        *(u8 **)(av1_s73as_0045c180 + 0x28) = pkt;
    } else {
        while (*(u8 **)(head + 0x14) != NULL) {
            head = *(u8 **)(head + 0x14);
        }
        *(u8 **)(head + 0x14) = pkt;
    }
    av1_s73as_00390260();
#endif
}
#endif


/* 0x0036f630 (156 B): reset IPU and GIF/VIF0/VIF1 DMA channels */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0036f630(void)
{
    av1_s73as_00390218();
#if !defined(__mips__)
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x590,
                           av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 0x520) | 0x10000U);
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x000,
                           av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 0x000) & 0xfffffeffU);
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x400,
                           av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 0x400) & 0xfffffeffU);
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x590,
                           av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 0x520) & 0xfffeffffU);
    av1_s73as_00390260();
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x020, 0U);
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0x420, 0U);
#else
    *(volatile u32 *)0x1000f590U = *(volatile u32 *)0x1000f520U | 0x10000U;
    *(volatile u32 *)0x1000b000U &= 0xfffffeffU;
    *(volatile u32 *)0x1000b400U &= 0xfffffeffU;
    *(volatile u32 *)0x1000f590U = *(volatile u32 *)0x1000f520U & 0xfffeffffU;
    av1_s73as_00390260();
    *(volatile u32 *)0x1000b020U = 0U;
    *(volatile u32 *)0x1000b420U = 0U;
#endif
    av1_s73as_00376438();
}
#endif


/* Additional externs for expanded ee29 -G0 batch */
extern const char av1_s73as_str_0041db00[];
extern const char av1_s73as_str_0041dbd8[];
extern const char av1_s73as_str_0041dbf8[];
extern u8 av1_s73as_003f99c0[64];
extern u8 av1_s73as_003e91c0[64];
extern u8 av1_s73as_0045a3d0[64];
extern u8 av1_s73as_0045a400[320];
extern u8 av1_s73as_0045a540[320];
extern void *av1_s73as_0045a3e8;
extern s32 av1_s73as_0045a3d0_val;
extern u8 av1_s73as_00469860[64];
extern u8 av1_s73as_004698a0[96];
extern u8 av1_s73as_00469900[64];
extern s32 av1_s73as_003e7b94;
extern s32 av1_s73as_003e7bd4_val;

extern void av1_s73as_00393cf0(s32 mode);
extern void av1_s73as_0037b488(void *p);
extern void av1_s73as_0037a808(void *p);
extern void av1_s73as_0037b258(void *p);
extern s32 av1_s73as_0036fe48(void *obj);
extern s32 av1_s73as_0036fce8(void *obj);
extern s32 av1_s73as_00376710(void);
extern s32 av1_s73as_0038b510(void *buf);
extern s32 av1_s73as_0038b770(void *buf, s32 a1, s32 a2);
extern void *av1_s73as_0036bcd8(void *a0);
extern void av1_s73as_0038c4c8(void);
extern s32 av1_s73as_003905a0(s32 a0, void *a1, void (*a2)(void));
extern void *av1_s73as_0038c420(s32 a0, s32 a1, s32 a2);
extern void av1_s73as_0038c488(void *p);
extern void av1_s73as_0038b6e0(s32 x);
extern void av1_s73as_0038d5f8(u32 a0);
extern void av1_s73as_0038d900(void *a0, s32 a1);
extern void av1_s73as_00376368(s32 a0, s32 a1);
extern void av1_s73as_00373980(void *p);
extern void av1_s73as_00373950(void *p, void *a1);
extern s32 av1_s73as_00372c48(void *p);
extern void av1_s73as_00370208(void *p, const char *s, s32 v);
extern s32 av1_s73as_0036fa20(u8 *obj, s32 *msg);

/* 0x00376918 (32 B): BCD nibble adjust (b - (b>>4)*6) */
#if defined(__mips__) /* host build: defined once in another unit */
u32 av1_s73as_00376918(u32 v)
{
    u8 b = (u8)v;
    return (u8)(b - (b >> 4) * 6);
}
#endif


/* 0x0036ccb0 (36 B): trigger GIF/VIF stop-and-reset registers */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0036ccb0(void)
{
#if !defined(__mips__)
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 0, 1U);
    av1_s73as_wr_u32_e29g0(av1_s73as_mmio_dummy, 4, 6U);
#else
    *(volatile u32 *)0x10003c10U = 1U;
    *(volatile u32 *)0x10003c20U = 6U;
#endif
}
#endif


/* 0x0036a6a8 (44 B): GS AD register pack */
void av1_s73as_0036a6a8(u32 *dst, u32 reg, u64 val)
{
#if !defined(__mips__)
    if (dst == NULL) {
        return;
    }
    av1_s73as_wr_u32_e29g0(dst, 8, reg);
    av1_s73as_wr_u32_e29g0(dst, 12, 0U);
    av1_s73as_wr_u32_e29g0(dst, 0, (u32)(val & 0xffffffffULL));
    av1_s73as_wr_u32_e29g0(dst, 4, (u32)(val >> 32));
#else
    u64 m = ((u64)(s64)-1) >> 32;
    dst[2] = reg;
    dst[3] = 0U;
    dst[0] = (u32)(val & m);
    dst[1] = (u32)(val >> 32);
#endif
}

/* 0x00394168 (52 B): flush GIF/VU packet if scratchpad pointers differ */
void av1_s73as_00394168(void)
{
#if !defined(__mips__)
    if (av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 8) !=
        av1_s73as_rd_u32_e29g0(av1_s73as_mmio_dummy, 4)) {
        av1_s73as_00393cf0(0);
    }
#else
    if (*(volatile u32 *)0x70000008U != *(volatile u32 *)0x70000004U) {
        av1_s73as_00393cf0(0);
    }
#endif
}

/* 0x0036fe00 (68 B): mpeg stream dispatch */
s32 av1_s73as_0036fe00(u8 *obj)
{
#if !defined(__mips__)
    const u8 *sub;
    if (obj == NULL) {
        return 0;
    }
    sub = (const u8 *)av1_s73as_ptr_read(obj, 0x40);
    if (sub != NULL && av1_s73as_rd_s32_e29g0(sub, 0x174) != 3) {
        return av1_s73as_0036fe48(obj);
    }
    return av1_s73as_0036fce8(obj);
#else
    if (*(const s32 *)(*(const u8 **)(obj + 0x40) + 0x174) != 3) {
        return av1_s73as_0036fe48(obj);
    }
    return av1_s73as_0036fce8(obj);
#endif
}

/* 0x0037a768 (72 B): init three thread/sema tables if enabled */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0037a768(s32 flag, u32 mask)
{
    if (mask == 0xffffU && flag != 0) {
        av1_s73as_0037b488(av1_s73as_00469860);
        av1_s73as_0037a808(av1_s73as_004698a0);
        av1_s73as_0037b258(av1_s73as_00469900);
    }
}
#endif


/* 0x00376760 (76 B): query SCF language/year setting */
#if defined(__mips__) /* host build: defined once in another unit */
s32 av1_s73as_00376760(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        s16 v = 0;
        memcpy(&v, av1_s73as_003f99c0, sizeof(v));
        return v;
    }
    av1_s73as_0038b510(buf);
    {
        u32 v = av1_s73as_rd_u32_e29g0(buf, 0);
        return (((v >> 13) & 7U) == 0U) ? 540 : ((s32)v >> 21);
    }
#else
    u32 buf[4];
    if (av1_s73as_00376710() != 0) {
        return *(s16 *)(av1_s73as_003f99c0 + 0);
    }
    av1_s73as_0038b510(buf);
    return (((buf[0] >> 13) & 7U) == 0U) ? 540 : ((s32)buf[0] >> 21);
#endif
}
#endif


/* 0x003767b0 (100 B): query SCF config field bitfield >> 6 */
#if defined(__mips__) /* host build: defined once in another unit */
u32 av1_s73as_003767b0(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[3];
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_e29g0(buf, 0) >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770(buf + 4, 1, 1);
    return (u32)(buf[4] >> 6);
#else
    u32 buf[4];
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[3];
    }
    av1_s73as_0038b510(buf);
    if (((buf[0] >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770((u8 *)buf + 4, 1, 1);
    return (u32)(*((u8 *)buf + 4)) >> 6;
#endif
}
#endif


/* 0x00376818 (104 B): query SCF config bit 4 */
#if defined(__mips__) /* host build: defined once in another unit */
u32 av1_s73as_00376818(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[6];
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_e29g0(buf, 0) >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770(buf + 4, 1, 1);
    return (u32)((buf[4] >> 4) & 1U);
#else
    u32 buf[4];
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[6];
    }
    av1_s73as_0038b510(buf);
    if (((buf[0] >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770((u8 *)buf + 4, 1, 1);
    return (u32)((*((u8 *)buf + 4) >> 4) & 1U);
#endif
}
#endif


/* 0x00376880 (104 B): query SCF config bit 5 */
#if defined(__mips__) /* host build: defined once in another unit */
u32 av1_s73as_00376880(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[7];
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_e29g0(buf, 0) >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770(buf + 4, 1, 1);
    return (u32)((buf[4] >> 5) & 1U);
#else
    u32 buf[4];
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_003f99c0[7];
    }
    av1_s73as_0038b510(buf);
    if (((buf[0] >> 13) & 7U) == 0U) {
        return 0U;
    }
    av1_s73as_0038b770((u8 *)buf + 4, 1, 1);
    return (u32)((*((u8 *)buf + 4) >> 5) & 1U);
#endif
}
#endif


/* 0x0036bf58 (188 B): write GS display/dispfb register bundle */
void av1_s73as_0036bf58(u8 *pkt)
{
#if !defined(__mips__)
    (void)pkt;
    av1_s73as_0036bcd8(pkt);
#else
    u64 *p = (u64 *)pkt;
    u8 *mode = (u8 *)av1_s73as_0036bcd8(pkt);
    if (*(s16 *)(mode + 6) == 1) {
        *(volatile u64 *)0x12000000U = p[0];
        *(volatile u64 *)0x12000070U = p[2];
        *(volatile u64 *)0x12000080U = p[3];
        *(volatile u64 *)0x120000c0U = p[4];
    } else {
        *(volatile u64 *)0x12000000U = p[0];
        *(volatile u64 *)0x12000020U = p[1];
        *(volatile u64 *)0x12000090U = p[2];
        *(volatile u64 *)0x120000a0U = p[3];
        *(volatile u64 *)0x120000e0U = p[4];
    }
#endif
}

/* 0x00370100 (188 B): reset MPEG/IPU/DMA channels and notify stream */
void av1_s73as_00370100(u8 *obj)
{
#if !defined(__mips__)
    if (obj == NULL) {
        return;
    }
    av1_s73as_wr_s32_e29g0(obj, 0x818, 1);
    av1_s73as_wr_s32_e29g0(obj, 0x1b0, 0);
    av1_s73as_00390218();
    av1_s73as_00390260();
    av1_s73as_00376368(0, 0);
#else
    *(s32 *)(obj + 0x818) = 1;
    *(s32 *)(obj + 0x1b0) = 0;
    av1_s73as_00390218();
    *(volatile u32 *)0x1000f590U = *(volatile u32 *)0x1000f520U | 0x10000U;
    *(volatile u32 *)0x1000b000U = 0U;
    *(volatile u32 *)0x1000b400U = 0U;
    *(volatile u32 *)0x1000d400U = 0U;
    *(volatile u32 *)0x1000f590U = *(volatile u32 *)0x1000f520U & 0xfffeffffU;
    av1_s73as_00390260();
    *(volatile u32 *)0x1000b020U = 0U;
    *(volatile u32 *)0x1000b420U = 0U;
    *(volatile u32 *)0x1000d420U = 0U;
    *(volatile u32 *)0x10002010U = 0x40000000U;
    av1_s73as_00376368(0, 0);
#endif
}

/* 0x00373070 (188 B): decode skipped macroblock in MPEG state */
s32 av1_s73as_00373070(u8 *obj, u32 *a1, s32 *a2, s32 *a3, u32 *s0_arg)
{
#if !defined(__mips__)
    s32 ret = 1;
    s32 pic;
    s32 st;
    if (obj == NULL) {
        return 0;
    }
    pic = av1_s73as_rd_s32_e29g0(obj, 0x150);
    st = av1_s73as_rd_s32_e29g0(obj, 0x174);
    av1_s73as_wr_s32_e29g0(obj, av1_s73as_rd_s32_e29g0(obj, 0x810) * 320 + 0x6cc, 1);
    av1_s73as_wr_s32_e29g0(obj, 0x1b0, 1);
    if (pic == 2 && a1 != NULL) {
        av1_s73as_wr_u32_e29g0(a1, 0, 0U);
        av1_s73as_wr_u32_e29g0(a1, 0x14, 0U);
        av1_s73as_wr_u32_e29g0(a1, 0x10, 0U);
        av1_s73as_wr_u32_e29g0(a1, 4, 0U);
    }
    if (a2 != NULL) {
        av1_s73as_wr_s32_e29g0(a2, 0, (st == 3) ? 2 : 1);
    }
    if (st != 3 && a3 != NULL) {
        s32 v = (st == 2) ? 1 : 0;
        av1_s73as_wr_s32_e29g0(a3, 0, v);
        av1_s73as_wr_s32_e29g0(a3, 4, v);
    }
    if (pic == 1) {
        av1_s73as_00370208(obj, av1_s73as_str_0041db00, 0);
        ret = 0;
    }
    if (s0_arg != NULL) {
        av1_s73as_wr_u32_e29g0(s0_arg, 0, av1_s73as_rd_u32_e29g0(s0_arg, 0) & 0xfffffffeU);
    }
    return ret;
#else
    s32 ret = 1;
    *(s32 *)(*(s32 *)(obj + 0x810) * 320 + obj + 0x6cc) = 1;
    *(s32 *)(obj + 0x1b0) = 1;
    if (*(s32 *)(obj + 0x150) == 2) {
        a1[0] = 0U;
        a1[5] = 0U;
        a1[4] = 0U;
        a1[1] = 0U;
    }
    if (*(s32 *)(obj + 0x174) == 3) {
        *a2 = 2;
    } else {
        s32 v = (*(s32 *)(obj + 0x174) == 2);
        *a2 = 1;
        a3[0] = v;
        a3[1] = v;
    }
    if (*(s32 *)(obj + 0x150) == 1) {
        av1_s73as_00370208(obj, av1_s73as_str_0041db00, 0);
        ret = 0;
    }
    *s0_arg &= ~2U;
    return ret;
#endif
}

/* 0x0038c880 (188 B): initialize tty/stdio SIF channel */
s32 av1_s73as_0038c880(void)
{
#if !defined(__mips__)
    av1_s73as_0038b6e0(0);
    av1_s73as_0045a3d0_val = av1_s73as_003905a0(0x210, av1_s73as_0045a3d0, av1_s73as_0038c4c8);
    if (av1_s73as_0045a3d0_val < 0) {
        return 0;
    }
    av1_s73as_ptr32_write(av1_s73as_0045a3d0, 0x18, av1_s73as_0038c420(256, 69, 528));
    return 1;
#else
    u8 *s = av1_s73as_0045a3d0;
    u8 *p;
    av1_s73as_0038b6e0(0);
    av1_s73as_0045a3d0_val = av1_s73as_003905a0(0x210, s, av1_s73as_0038c4c8);
    if (av1_s73as_0045a3d0_val < 0) {
        return 0;
    }
    p = (u8 *)((u32)av1_s73as_0045a400 | 0x20000000U);
    *(u32 *)(s + 0x0c) = 0U;
    *(u32 *)(s + 0x04) = 0U;
    *(u32 *)(s + 0x08) = 0U;
    *(u32 *)(s + 0x14) = (u32)av1_s73as_0045a540 | 0x20000000U;
    *(void **)(s + 0x10) = p;
    *(u16 *)(p + 4) = 0x210U;
    *(u8 *)(p + 6) = 0x45U;
    *(u8 *)(p + 7) = 0x48U;
    *(u32 *)(p + 8) = 0U;
    *(u16 *)(p + 2) = 0U;
    *(void **)(s + 0x18) = av1_s73as_0038c420(256, 69, 528);
    return 1;
#endif
}

/* 0x0036ab78 (196 B): shutdown SIF RPC system */
void av1_s73as_0036ab78(void)
{
    if (av1_s73as_003e7b94 != 0) {
        av1_s73as_003e7bd4_val = -1;
        av1_s73as_0038b480(av1_s73as_003e7ba0);
    }
    av1_s73as_0038b470(av1_s73as_003e7ba8);
    av1_s73as_0038b470(av1_s73as_003e7bac);
    av1_s73as_0038b470(av1_s73as_003e7ba0);
    av1_s73as_00390218();
    av1_s73as_0038d5f8(0x80000012U);
    av1_s73as_00390260();
}

/* 0x0036b710 (196 B): SIF RPC client initialization call */
s32 av1_s73as_0036b710(s32 arg)
{
    if (av1_s73as_0036b2c0(0x22) == 0) {
        return 0;
    }
#if !defined(__mips__)
    av1_s73as_wr_s32_e29g0(av1_s73as_003e91c0, 0, arg);
    av1_s73as_0038d900(av1_s73as_003e91c0, 4);
    if (av1_s73as_0038e098(av1_s73as_003e95c8, 0x22, 0, (s32)(av1_s73as_uptr_e29g0)av1_s73as_003e91c0,
                           4, av1_s73as_003e8d80, 4, 0, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return 0;
    }
    av1_s73as_0038b480(av1_s73as_003e7bac);
    return av1_s73as_rd_s32_e29g0(av1_s73as_003e8d80, 0);
#else
    *(s32 *)av1_s73as_003e91c0 = arg;
    av1_s73as_0038d900(av1_s73as_003e91c0, 4);
    if (av1_s73as_0038e098(av1_s73as_003e95c8, 0x22, 0, (s32)av1_s73as_003e91c0,
                           4, av1_s73as_003e8d80, 4, 0, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return 0;
    }
    {
        s32 r = *(s32 *)((u32)av1_s73as_003e8d80 | 0x20000000U);
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return r;
    }
#endif
}

/* 0x00374920 (204 B): begin MPEG picture decode and select reference buffer */
s32 av1_s73as_00374920(u8 *obj)
{
#if !defined(__mips__)
    s32 st;
    u8 *ref;
    s32 r;
    if (obj == NULL) {
        return 0;
    }
    st = av1_s73as_rd_s32_e29g0(obj, 0x174);
    if (st == 3 && av1_s73as_rd_s32_e29g0(obj, 0x120) != 0) {
        av1_s73as_00370208(obj, av1_s73as_str_0041dbd8, 0);
        av1_s73as_wr_s32_e29g0(obj, 0x120, 0);
        st = av1_s73as_rd_s32_e29g0(obj, 0x174);
    }
    if (st == 1) {
        ref = (u8 *)av1_s73as_ptr_read(obj, 0x1d0);
    } else if (st == 2) {
        ref = (u8 *)av1_s73as_ptr_read(obj, 0x1e0);
    } else {
        ref = (u8 *)av1_s73as_ptr_read(obj, 0x1c0);
        if (st != 3) {
            av1_s73as_00370208(obj, av1_s73as_str_0041dbf8, 0);
        }
    }
    r = av1_s73as_00372c48(obj);
    if (r != 0 && ref != NULL) {
        av1_s73as_wr_s32_e29g0(ref, 0x28, 1);
    }
    return r;
#else
    s32 st = *(s32 *)(obj + 0x174);
    u8 *ref;
    s32 r;
    if (st == 3 && *(s32 *)(obj + 0x120) != 0) {
        av1_s73as_00370208(obj, av1_s73as_str_0041dbd8, 0);
        *(s32 *)(obj + 0x120) = 0;
        st = *(s32 *)(obj + 0x174);
    }
    switch (st) {
    case 1:
        ref = *(u8 **)(obj + 0x1d0);
        break;
    case 2:
        ref = *(u8 **)(obj + 0x1e0);
        break;
    case 3:
        ref = *(u8 **)(obj + 0x1c0);
        break;
    default:
        ref = *(u8 **)(obj + 0x1c0);
        av1_s73as_00370208(obj, av1_s73as_str_0041dbf8, 0);
        break;
    }
    r = av1_s73as_00372c48(obj);
    if (r != 0) {
        *(s32 *)(ref + 0x28) = 1;
    }
    return r;
#endif
}

/* 0x0038c7b0 (208 B): read line from tty SIF ring buffer */
s32 av1_s73as_0038c7b0(s8 *dst, s32 max_len)
{
#if !defined(__mips__)
    if (dst == NULL || max_len <= 0) {
        return 0;
    }
    dst[0] = 0;
    return 0;
#else
    s32 i = 0;
    while (i < max_len) {
        volatile u32 *flag = (volatile u32 *)av1_s73as_0045a3e8;
        u8 *ring;
        s8 ch;
        while (flag[1] == 0U) {
        }
        ring = *(u8 **)(av1_s73as_0045a3d0 + 0x18);
        ch = (s8)**(u8 **)(ring + 8);
        dst[i] = ch;
        av1_s73as_0038c488(ring);
        i++;
        if (ch == '\n' || ch == '\r') {
            break;
        }
    }
    return i;
#endif
}

/* 0x0038e360 (208 B): create and append kernel timer/alarm node */
void av1_s73as_0038e360(u8 *node, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, u8 *head)
{
#if !defined(__mips__)
    u8 *cur;
    u32 steps = 0U;
    if (node == NULL || head == NULL) {
        return;
    }
    av1_s73as_00390218();
    av1_s73as_wr_s32_e29g0(node, 0x3c, 0);
    av1_s73as_wr_s32_e29g0(node, 0x38, 0);
    av1_s73as_wr_s32_e29g0(node, 0x00, a1);
    av1_s73as_wr_s32_e29g0(node, 0x04, a2);
    av1_s73as_wr_s32_e29g0(node, 0x08, a3);
    av1_s73as_wr_s32_e29g0(node, 0x10, t0);
    av1_s73as_wr_s32_e29g0(node, 0x14, t1);
    av1_s73as_ptr32_write(node, 0x40, head);
    cur = (u8 *)av1_s73as_ptr_read(head, 8);
    if (cur == NULL) {
        av1_s73as_ptr32_write(head, 8, node);
    } else {
        while (av1_s73as_ptr_read(cur, 0x38) != NULL && steps < 4096U) {
            cur = (u8 *)av1_s73as_ptr_read(cur, 0x38);
            steps++;
        }
        av1_s73as_ptr32_write(cur, 0x38, node);
    }
    av1_s73as_00390260();
#else
    u8 *cur;
    av1_s73as_00390218();
    *(u32 *)(node + 0x3c) = 0U;
    *(u32 *)(node + 0x38) = 0U;
    *(s32 *)(node + 0x00) = a1;
    cur = *(u8 **)(head + 8);
    *(s32 *)(node + 0x04) = a2;
    *(s32 *)(node + 0x08) = a3;
    *(s32 *)(node + 0x10) = t0;
    *(s32 *)(node + 0x14) = t1;
    *(u8 **)(node + 0x40) = head;
    if (cur == NULL) {
        *(u8 **)(head + 8) = node;
    } else {
        while (*(u8 **)(cur + 0x38) != NULL) {
            cur = *(u8 **)(cur + 0x38);
        }
        *(u8 **)(cur + 0x38) = node;
    }
    av1_s73as_00390260();
#endif
}

/* 0x00370730 (212 B): start IPU bitstream DMA transfer */
void av1_s73as_00370730(u8 *obj, void *a1, u32 addr)
{
#if !defined(__mips__)
    s32 msg[4];
    if (obj == NULL) {
        return;
    }
    msg[0] = 2;
    av1_s73as_0036fa20(obj, msg);
    av1_s73as_00373980(obj);
    av1_s73as_00390218();
    av1_s73as_00390260();
    av1_s73as_00373950(obj, a1);
    av1_s73as_00373980(obj);
    msg[0] = 3;
    av1_s73as_0036fa20(obj, msg);
    (void)addr;
#else
    s32 msg[16];
    msg[0] = 2;
    av1_s73as_0036fa20(*(u8 **)(obj + 0x858), msg);
    av1_s73as_00373980(obj);
    *(volatile u32 *)0x10002000U = 0U;
    av1_s73as_00373980(obj);
    av1_s73as_00390218();
    *(volatile u32 *)0x1000b410U = addr & 0x0fffffffU;
    *(volatile u32 *)0x1000b420U = 4U;
    *(volatile u32 *)0x1000b400U = 0x101U;
    av1_s73as_00390260();
    av1_s73as_00373950(obj, a1);
    av1_s73as_00373980(obj);
    msg[0] = 3;
    av1_s73as_0036fa20(*(u8 **)(obj + 0x858), msg);
#endif
}

