#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

extern u8 av1_s73as_mmio_dummy[4096];
extern u8 av1_s73as_scratch_dummy[16384];
void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);
const void *av1_s73as_cptr_read(const void *base, s32 off);

typedef uintptr_t av1_s73as_uptr_ee29;

#define AV1_S73AS_OFF(b, o) (((b) != NULL) ? ((u8 *)(b) + (o)) : NULL)

static inline u8 av1_s73as_rd_u8_ee29(const void *b, s32 o) {
    u8 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s16 av1_s73as_rd_s16_ee29(const void *b, s32 o) {
    s16 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_rd_u32_ee29(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_ee29(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u64 av1_s73as_rd_u64_ee29(const void *b, s32 o) {
    u64 v = 0ULL;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u32_ee29(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_ee29(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_u64_ee29(void *b, s32 o, u64 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#else
typedef u32 av1_s73as_uptr_ee29;
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 SDK Unit (ee29):
 * ee-gcc -O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections
 */

extern const char av1_s73as_str_0041d1e8[];
extern const char av1_s73as_str_0041d1f8[];
extern const char av1_s73as_str_0041d838[];
extern const u8 av1_s73as_ctype_0041e8a9[256];
extern u8 av1_s73as_003e7bd4[256];
extern u8 av1_s73as_003e7c00[256];
extern u8 av1_s73as_003e8d50[256];
extern u8 av1_s73as_003e8d80[256];
extern u8 av1_s73as_003e95c8[256];
extern u8 av1_s73as_003e9730[256];
extern u8 av1_s73as_003f99c0[64];
extern u8 av1_s73as_00456b90[4096];
extern u8 av1_s73as_0045c180[256];
extern u8 av1_s73as_00469860[64];
extern u8 av1_s73as_004698a0[96];
extern u8 av1_s73as_00469900[64];
extern s32 av1_s73as_003e7ba0;
extern s32 av1_s73as_003e7ba4;
extern s32 av1_s73as_003e7ba8;
extern s32 av1_s73as_003e7bac;
extern s32 av1_s73as_003e7bb0;
extern s32 av1_s73as_003e7bbc;
extern s32 av1_s73as_003e7b90;

extern void av1_s73as_0036afa8(s32 a0);
extern s32 av1_s73as_0036b2c0(s32 a0);
extern void av1_s73as_0036d300(s32 a0);
extern void av1_s73as_0036fa70(void *p);
extern void av1_s73as_00370208(void *p, const char *s, s32 v);
extern void av1_s73as_00375200(void *p, s32 a1, s32 a2, s32 a3);
extern void av1_s73as_00375310(void *p, s32 a1, s32 a2);
extern void av1_s73as_00375ea8(void *obj, s32 arg1);
extern void av1_s73as_00376438(void);
extern s32 av1_s73as_00376710(void);
extern void av1_s73as_003778e8(void *p);
extern void av1_s73as_0037a808(void *p);
extern void av1_s73as_0037a8f8(void);
extern void av1_s73as_0037ac00(void);
extern void av1_s73as_0037b258(void *p);
extern void av1_s73as_0037b488(void *p);
extern void av1_s73as_0038b1e0(u32 a0, void (*fn)(void), void *a2);
extern s32 av1_s73as_0038b460(void *param);
extern void av1_s73as_0038b470(s32 sid);
extern s32 av1_s73as_0038b480(s32 sid);
extern void av1_s73as_0038b4a0(s32 sid);
extern s32 av1_s73as_0038b510(void *buf);
extern s32 av1_s73as_0038b770(void *buf, s32 a1, s32 a2);
extern void av1_s73as_0038d258(const char *fmt);
extern void av1_s73as_0038d5c8(u32 a0, void (*fn)(void), s32 a2);
extern void av1_s73as_0038d798(u32 a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void *av1_s73as_0038dc40(void *a0);
extern void *av1_s73as_0038ddc8(void *a0, void *a1);
extern s32 av1_s73as_0038e098(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2, s32 t3);
extern s32 av1_s73as_0038e288(const u8 *p);
s32 av1_s73as_00390218(void);
extern void av1_s73as_00390260(void);

/* 0x00375e50 (52 B): mpeg stream buffer setup + tail call */
void av1_s73as_00375e50(u8 *obj, void *a1, u32 a2, u32 a3)
{
#if !defined(__mips__)
    if (obj == NULL) {
        return;
    }
    av1_s73as_ptr32_write(obj, 0x0c, a1);
    av1_s73as_wr_u32_ee29(obj, 0x24, a2 + a3);
    av1_s73as_wr_u32_ee29(obj, 0x28, a3);
    av1_s73as_ptr32_write(obj, 0x08, a1);
    av1_s73as_wr_u64_ee29(obj, 0x00, 0ULL);
    av1_s73as_wr_u32_ee29(obj, 0x10, 0U);
    av1_s73as_wr_u64_ee29(obj, 0x18, 0ULL);
    av1_s73as_wr_u32_ee29(obj, 0x20, a2);
    av1_s73as_00375ea8(obj, 0);
#else
    *(void **)(obj + 0x0c) = a1;
    *(u32 *)(obj + 0x24) = a2 + a3;
    *(u32 *)(obj + 0x28) = a3;
    *(void **)(obj + 0x08) = a1;
    *(u64 *)(obj + 0x00) = 0ULL;
    *(u32 *)(obj + 0x10) = 0U;
    *(u64 *)(obj + 0x18) = 0ULL;
    *(u32 *)(obj + 0x20) = a2;
    av1_s73as_00375ea8(obj, 0);
#endif
}

/* 0x00375fd8 (84 B): seek bitreader offset + tail call */
void av1_s73as_00375fd8(u8 *obj, u32 delta)
{
#if !defined(__mips__)
    u64 pos;
    u32 byte_pos;
    if (obj == NULL) {
        return;
    }
    pos = av1_s73as_rd_u64_ee29(obj, 0x18) + ((u64)delta << 3);
    byte_pos = av1_s73as_rd_u32_ee29(obj, 0x08) + (u32)(pos >> 3);
    av1_s73as_wr_u64_ee29(obj, 0x00, 0ULL);
    av1_s73as_wr_u32_ee29(obj, 0x10, 0U);
    av1_s73as_wr_u64_ee29(obj, 0x18, pos);
    if (byte_pos >= av1_s73as_rd_u32_ee29(obj, 0x24)) {
        byte_pos -= av1_s73as_rd_u32_ee29(obj, 0x28);
    }
    av1_s73as_wr_u32_ee29(obj, 0x0c, byte_pos);
    av1_s73as_00375ea8(obj, 0);
#else
    u64 pos = *(u64 *)(obj + 0x18) + (delta << 3);
    u32 byte_pos = *(u32 *)(obj + 0x08) + (s32)(pos >> 3);
    *(u64 *)(obj + 0x00) = 0ULL;
    *(u32 *)(obj + 0x10) = 0U;
    *(u64 *)(obj + 0x18) = pos;
    if (byte_pos >= *(u32 *)(obj + 0x24)) {
        byte_pos -= *(u32 *)(obj + 0x28);
    }
    *(u32 *)(obj + 0x0c) = byte_pos;
    av1_s73as_00375ea8(obj, 0);
#endif
}

/* 0x0037a768 (72 B): init three thread/sema tables if enabled */
void av1_s73as_0037a768(s32 flag, u32 mask)
{
    if ((u16)mask == 0xffffU && flag != 0) {
        av1_s73as_0037b488(av1_s73as_00469860);
        av1_s73as_0037a808(av1_s73as_004698a0);
        av1_s73as_0037b258(av1_s73as_00469900);
    }
}

/* 0x0037a7b0 (56 B): flush/reset three kernel list heads */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0037a7b0(void)
{
    av1_s73as_003778e8(av1_s73as_00469860);
    av1_s73as_003778e8(av1_s73as_004698a0);
    av1_s73as_003778e8(av1_s73as_00469900);
}
#endif


/* 0x00385348 (72 B): strlwr in-place */
#if defined(__mips__) /* host build: defined once in another unit */
char *av1_s73as_00385348(char *s)
{
#if !defined(__mips__)
    char *p = s;
    if (s == NULL) {
        return NULL;
    }
    while (*p != '\0') {
        if ((av1_s73as_ctype_0041e8a9[(u8)*p] & 1U) != 0U) {
            *p = (char)(*p + 32);
        }
        p++;
    }
    return s;
#else
    char *p = s;
    while (*p != '\0') {
        s8 c = *p;
        if ((av1_s73as_ctype_0041e8a9[c] & 1U) != 0U) {
            *p = (char)(c + 32);
        }
        p++;
    }
    return s;
#endif
}
#endif


/* 0x00385540 (72 B): strupr in-place */
#if defined(__mips__) /* host build: defined once in another unit */
char *av1_s73as_00385540(char *s)
{
#if !defined(__mips__)
    char *p = s;
    if (s == NULL) {
        return NULL;
    }
    while (*p != '\0') {
        if ((av1_s73as_ctype_0041e8a9[(u8)*p] & 2U) != 0U) {
            *p = (char)(*p - 32);
        }
        p++;
    }
    return s;
#else
    char *p = s;
    while (*p != '\0') {
        s8 c = *p;
        if ((av1_s73as_ctype_0041e8a9[c] & 2U) != 0U) {
            *p = (char)(c - 32);
        }
        p++;
    }
    return s;
#endif
}
#endif


/* 0x00385460 (76 B): strchr */
char *av1_s73as_00385460(const char *s, s32 ch)
{
    char target = (char)ch;
#if !defined(__mips__)
    if (s == NULL) {
        return NULL;
    }
#endif
    while (*s != '\0' && *s != target) {
        s++;
    }
    if (*s == target) {
        return (char *)(av1_s73as_uptr_ee29)s;
    }
    return NULL;
}

/* 0x0036cc28 (72 B): decode VU0 FBRST/VPU-STAT priority code */
s32 av1_s73as_0036cc28(void)
{
#if !defined(__mips__)
    return 0;
#else
    u32 v;
    __asm__ __volatile__("cfc2 %0, $29" : "=r"(v));
    if ((v & 0x200U) != 0U) {
        return 1;
    }
    if ((v & 0x400U) != 0U) {
        return 2;
    }
    if ((v & 0x800U) != 0U) {
        return 3;
    }
    if ((v & 0x100U) != 0U) {
        return 4;
    }
    return 0;
#endif
}

/* 0x00390218 (72 B): DIntr (disable interrupts, return prior enable state) */
s32 av1_s73as_00390218(void)
{
#if !defined(__mips__)
    return 0;
#else
    u32 sr;
    s32 ret;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(sr));
    sr &= 0x10000U;
    ret = (sr != 0U);
    if (sr != 0U) {
        do {
            __asm__ __volatile__("di\n\tsync.p");
            __asm__ __volatile__("mfc0 %0, $12" : "=r"(sr));
        } while ((sr & 0x10000U) != 0U);
    }
    return ret;
#endif
}

/* 0x00376760 (76 B): query SCF language/year setting */
s32 av1_s73as_00376760(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_rd_s16_ee29(av1_s73as_003f99c0, 0);
    }
    av1_s73as_0038b510(buf);
    {
        u32 v = av1_s73as_rd_u32_ee29(buf, 0);
        if (((v >> 13) & 7U) == 0U) {
            return 540;
        }
        return (s32)v >> 21;
    }
#else
    u32 buf[4];
    if (av1_s73as_00376710() != 0) {
        return *(s16 *)(av1_s73as_003f99c0 + 0);
    }
    av1_s73as_0038b510(buf);
    if (((buf[0] >> 13) & 7U) == 0U) {
        return 540;
    }
    return (s32)buf[0] >> 21;
#endif
}

/* 0x003767b0 (100 B): query SCF config field bitfield >> 6 */
u32 av1_s73as_003767b0(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_rd_u8_ee29(av1_s73as_003f99c0, 3);
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_ee29(buf, 0) >> 13) & 7U) == 0U) {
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

/* 0x00376818 (104 B): query SCF config bit 4 */
u32 av1_s73as_00376818(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_rd_u8_ee29(av1_s73as_003f99c0, 6);
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_ee29(buf, 0) >> 13) & 7U) == 0U) {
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

/* 0x00376880 (104 B): query SCF config bit 5 */
u32 av1_s73as_00376880(void)
{
#if !defined(__mips__)
    u8 buf[16];
    memset(buf, 0, sizeof(buf));
    if (av1_s73as_00376710() != 0) {
        return av1_s73as_rd_u8_ee29(av1_s73as_003f99c0, 7);
    }
    av1_s73as_0038b510(buf);
    if (((av1_s73as_rd_u32_ee29(buf, 0) >> 13) & 7U) == 0U) {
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

/* 0x0036a658 (80 B): GS DISPLAY/DISPFB 128-bit struct pack */
void av1_s73as_0036a658(u32 *dst, u64 val, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3)
{
#if !defined(__mips__)
    if (dst == NULL) {
        return;
    }
    av1_s73as_wr_u32_ee29(dst, 0, (t2 << 15) | t3);
    av1_s73as_wr_u32_ee29(dst, 4, (t1 << 14) | (t0 << 15) | (a3 << 26) | (a2 << 28));
    av1_s73as_wr_u32_ee29(dst, 8, (u32)(val & 0xffffffffULL));
    av1_s73as_wr_u32_ee29(dst, 12, (u32)(val >> 32));
#else
    u64 m = ((u64)(s64)-1) >> 32;
    dst[0] = (t2 << 15) | t3;
    dst[3] = (u32)(val >> 32);
    dst[1] = (t1 << 14) | (t0 << 15) | (a3 << 26) | (a2 << 28);
    dst[2] = (u32)(val & m);
#endif
}

/* 0x0036fa20 (80 B): invoke registered MPEG handler callback */
s32 av1_s73as_0036fa20(u8 *obj, s32 *msg)
{
#if !defined(__mips__)
    u8 *tbl;
    u8 *slot;
    s32 (*fn)(u8 *, s32 *, void *);
    if (obj == NULL || msg == NULL) {
        return 0;
    }
    tbl = (u8 *)av1_s73as_ptr_read(obj, 0x40);
    if (tbl == NULL) {
        return 0;
    }
    slot = tbl + av1_s73as_rd_s32_ee29(msg, 0) * 8;
    fn = (s32 (*)(u8 *, s32 *, void *))(uintptr_t)av1_s73as_ptr_read(slot, 0x0c);
    if (fn != NULL) {
        return fn(obj, msg, av1_s73as_ptr_read(slot, 0x10));
    }
    return 0;
#else
    s32 ret = 0;
    if (obj != NULL) {
        u8 *tbl = *(u8 **)(obj + 0x40);
        if (tbl != NULL) {
            s32 *slot = (s32 *)(tbl + msg[0] * 8);
            s32 (*fn)(u8 *, s32 *, void *) = *(s32 (**)(u8 *, s32 *, void *))(slot + 3);
            if (fn != NULL) {
                ret = fn(obj, msg, *(void **)(slot + 4));
            }
        }
    }
    return ret;
#endif
}

/* 0x0036ac40 (100 B): register SIF DMA interrupt handler and mark ready */
s32 av1_s73as_0036ac40(void)
{
    av1_s73as_003e7ba4 = 1;
    av1_s73as_00390218();
    av1_s73as_0038d5c8(0x80000012U, av1_s73as_0037ac00, 0);
    av1_s73as_00390260();
    av1_s73as_003e7ba4 = 0;
    av1_s73as_003e7bbc = 1;
    return 1;
}

/* 0x0036a920 (104 B): create semaphore and signal via INTC interrupt */
#if defined(__mips__) /* host build: defined once in another unit */
void av1_s73as_0036a920(u16 intr)
{
    s32 param[8];
    s32 sid;
    param[1] = 1;
    param[2] = 0;
    param[5] = 0;
    sid = av1_s73as_0038b460(param);
    av1_s73as_0038b1e0((u32)intr, av1_s73as_0037a8f8, (void *)(av1_s73as_uptr_ee29)sid);
    av1_s73as_0038b4a0(sid);
    av1_s73as_0038b470(sid);
}
#else
void av1_s73as_0036a920(u16 intr);
#endif


/* 0x0038a8d8 (104 B): compare two multi-precision integer structs */
s32 av1_s73as_0038a8d8(const u8 *a, const u8 *b)
{
#if !defined(__mips__)
    s32 la;
    s32 lb;
    s32 i;
    if (a == NULL || b == NULL) {
        return 0;
    }
    la = av1_s73as_rd_s32_ee29(a, 0x10);
    lb = av1_s73as_rd_s32_ee29(b, 0x10);
    if (la != lb) {
        return la - lb;
    }
    for (i = lb - 1; i >= 0; i--) {
        u32 wa = av1_s73as_rd_u32_ee29(a, 0x14 + i * 4);
        u32 wb = av1_s73as_rd_u32_ee29(b, 0x14 + i * 4);
        if (wa != wb) {
            return (wa < wb) ? -1 : 1;
        }
    }
    return 0;
#else
    s32 la = *(const s32 *)(a + 0x10);
    s32 lb = *(const s32 *)(b + 0x10);
    s32 diff = la - lb;
    if (diff == 0) {
        const u32 *base_a = (const u32 *)(a + 0x14);
        const u32 *pa = (const u32 *)(a + 0x14 + lb * 4) - 1;
        const u32 *pb = (const u32 *)(b + 0x14 + lb * 4) - 1;
        while (1) {
            u32 va = *pa;
            u32 vb = *pb;
            if (va != vb) {
                return (va < vb) ? -1 : 1;
            }
            if (pa <= base_a) {
                return 0;
            }
            pa--;
            pb--;
        }
    }
    return diff;
#endif
}

/* 0x0036b250 (108 B): check/wait SIF command status */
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

/* 0x00387758 (112 B): round ASCII decimal mantissa string up */
s32 av1_s73as_00387758(char *buf, s32 len)
{
    s32 i = len - 1;
#if !defined(__mips__)
    if (buf == NULL) {
        return 0;
    }
#endif
    if (i <= 0 || buf[i] < '5') {
        return 0;
    }
    buf[i] = '0';
    for (i--; i > 0 && buf[i] == '9'; i--) {
        buf[i] = '0';
    }
    if (buf[i] == '9') {
        return 0;
    }
    buf[i]++;
    return 1;
}

/* 0x003877c8 (120 B): strrev in-place */
char *av1_s73as_003877c8(char *s)
{
    s32 len = 0;
    s32 i = 0;
#if !defined(__mips__)
    if (s == NULL) {
        return NULL;
    }
#endif
    while (s[len] != '\0') {
        len++;
    }
    len--;
    while (i < len) {
        char tmp = s[len];
        s[len] = s[i];
        s[i] = tmp;
        i++;
        len--;
    }
    return s;
}

/* 0x00370020 (124 B): MPEG frame callback dispatcher */
void av1_s73as_00370020(u8 *obj)
{
#if !defined(__mips__)
    s32 arg2;
    if (obj == NULL) {
        return;
    }
    arg2 = av1_s73as_rd_s32_ee29(obj, 0x118);
    if (av1_s73as_rd_s32_ee29(obj, 0x120) != 0) {
        av1_s73as_00370208(obj, av1_s73as_str_0041d838, arg2);
    } else if (av1_s73as_rd_s32_ee29(obj, 0x174) == 3) {
        av1_s73as_00375200(obj, av1_s73as_rd_s32_ee29(obj, 0x1bc), arg2 - 1, arg2 - 1);
    } else {
        av1_s73as_00375310(obj, av1_s73as_rd_s32_ee29(obj, 0x1cc),
                           av1_s73as_rd_s32_ee29(obj, 0x1dc));
    }
    av1_s73as_wr_s32_ee29(obj, 0x120, 0);
#else
    s32 arg2 = *(s32 *)(obj + 0x118);
    if (*(s32 *)(obj + 0x120) != 0) {
        av1_s73as_00370208(obj, av1_s73as_str_0041d838, arg2);
    } else {
        s32 a3 = arg2 - 1;
        if (*(s32 *)(obj + 0x174) != 3) {
            av1_s73as_00375310(obj, *(s32 *)(obj + 0x1cc), *(s32 *)(obj + 0x1dc));
        } else {
            av1_s73as_00375200(obj, *(s32 *)(obj + 0x1bc), arg2 - 1, a3);
        }
    }
    *(s32 *)(obj + 0x120) = 0;
#endif
}

/* 0x0036ea20 (136 B): build MPEG bitstream header value */
u64 av1_s73as_0036ea20(u32 idx, u32 val)
{
    if (idx < 10U) {
#if !defined(__mips__)
        u64 entry = av1_s73as_rd_u64_ee29(av1_s73as_003e9730, (s32)(idx * 16U + 8U));
        u64 base = av1_s73as_rd_u64_ee29(av1_s73as_003e9730, (s32)(idx * 16U));
        u32 sh = 0U;
        if (entry <= 0x00ffff000000ULL) {
            sh = (entry == 0x00ff00000000ULL) ? 24U : 32U;
        }
        return base | ((u64)val << sh);
#else
        u64 entry = *(u64 *)(av1_s73as_003e9730 + idx * 16U + 8U);
        u32 sh;
        if (entry == 0x0000ffff000000ULL) {
            sh = 24U;
        } else if (entry > 0x0000ffff000000ULL) {
            sh = 0U;
        } else if (entry == 0x0000ff00000000ULL) {
            sh = 32U;
        } else {
            sh = 0U;
        }
        return *(u64 *)(av1_s73as_003e9730 + idx * 16U) | ((u64)val << sh);
#endif
    }
    return 0ULL;
}

/* 0x0036aae0 (148 B): initialize SIF command semaphores */
void av1_s73as_0036aae0(void)
{
    s32 param[8];
    if (av1_s73as_003e7ba8 == -1 || av1_s73as_003e7bac == -1) {
        param[5] = 0;
        param[1] = 1;
        param[2] = 1;
        av1_s73as_003e7ba8 = av1_s73as_0038b460(param);
        av1_s73as_003e7bac = av1_s73as_0038b460(param);
        param[2] = 0;
        av1_s73as_003e7ba0 = av1_s73as_0038b460(param);
        av1_s73as_003e7bb0 = 0;
    }
}

/* 0x0038e2c8 (148 B): append packet to global queue */
void av1_s73as_0038e2c8(u8 *pkt, s32 tag)
{
#if !defined(__mips__)
    u8 *cur;
    if (pkt == NULL) {
        return;
    }
    av1_s73as_00390218();
    av1_s73as_wr_s32_ee29(pkt, 0x00, tag);
    av1_s73as_wr_u32_ee29(pkt, 0x04, 0U);
    av1_s73as_wr_u32_ee29(pkt, 0x08, 0U);
    av1_s73as_wr_u32_ee29(pkt, 0x0c, 0U);
    av1_s73as_wr_u32_ee29(pkt, 0x10, 0U);
    av1_s73as_wr_u32_ee29(pkt, 0x14, 0U);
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

/* 0x0036b118 (152 B): send SIF get reg/status command and wait */
s32 av1_s73as_0036b118(void)
{
    s32 dummy;
    av1_s73as_0036afa8(2);
    if (av1_s73as_0038e098(av1_s73as_003e8d50, 14, 0, 0, 0, av1_s73as_003e7c00, 4, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7ba8);
        return 0;
    }
    (void)dummy;
#if !defined(__mips__)
    av1_s73as_0038b480(av1_s73as_003e7ba8);
    return av1_s73as_rd_s32_ee29(av1_s73as_003e7c00, 0);
#else
    {
        s32 val = *(volatile s32 *)((u32)av1_s73as_003e7c00 | 0x20000000U);
        av1_s73as_0038b480(av1_s73as_003e7ba8);
        return val;
    }
#endif
}

/* 0x0036b9b8 (152 B): send SIF get reg 3 command */
#if defined(__mips__) /* host build: defined once in another unit */
s32 av1_s73as_0036b9b8(void)
{
    if (av1_s73as_0036b2c0(3) == 0) {
        return -1;
    }
    if (av1_s73as_0038e098(av1_s73as_003e95c8, 4, 0, 0, 0, av1_s73as_003e8d80, 4, 0) < 0) {
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return -1;
    }
#if !defined(__mips__)
    av1_s73as_0038b480(av1_s73as_003e7bac);
    return av1_s73as_rd_s32_ee29(av1_s73as_003e8d80, 0);
#else
    {
        s32 val = *(volatile s32 *)((u32)av1_s73as_003e8d80 | 0x20000000U);
        av1_s73as_0038b480(av1_s73as_003e7bac);
        return val;
    }
#endif
}
#endif


/* 0x0036f630 (156 B): reset IPU and GIF/VIF0/VIF1 DMA channels */
void av1_s73as_0036f630(void)
{
    av1_s73as_00390218();
#if !defined(__mips__)
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x590,
                          av1_s73as_rd_u32_ee29(av1_s73as_mmio_dummy, 0x520) | 0x10000U);
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x000,
                          av1_s73as_rd_u32_ee29(av1_s73as_mmio_dummy, 0x000) & 0xfffffeffU);
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x400,
                          av1_s73as_rd_u32_ee29(av1_s73as_mmio_dummy, 0x400) & 0xfffffeffU);
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x590,
                          av1_s73as_rd_u32_ee29(av1_s73as_mmio_dummy, 0x520) & 0xfffeffffU);
    av1_s73as_00390260();
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x020, 0U);
    av1_s73as_wr_u32_ee29(av1_s73as_mmio_dummy, 0x420, 0U);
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

/* 0x0038d900 (172 B): SyncDCache across address range */
void av1_s73as_0038d900(const void *addr, s32 size)
{
#if defined(__mips__)
    u32 start;
    u32 end;
    u32 count;
    u32 rem;
    u32 blocks;
    if (size <= 0) {
        return;
    }
    start = (u32)addr & 0xffffffc0U;
    end = ((u32)addr + (u32)size - 1U) & 0xffffffc0U;
    count = ((end - start) >> 6) + 1U;
    rem = count & 7U;
    blocks = count >> 3;
    while (rem-- != 0U) {
        __asm__ __volatile__("sync.l\n\tcache 0x18, 0(%0)\n\tsync.l" : : "r"(start));
        start += 64U;
    }
    while (blocks-- != 0U) {
        __asm__ __volatile__(
            "sync.l\n\tcache 0x18, 0x0(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x40(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x80(%0)\n\tsync.l\n\t"
            "cache 0x18, 0xc0(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x100(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x140(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x180(%0)\n\tsync.l\n\t"
            "cache 0x18, 0x1c0(%0)\n\tsync.l"
            : : "r"(start));
        start += 512U;
    }
#else
    (void)addr;
    (void)size;
#endif
}

/* 0x0039aa00 (172 B): configure GS/VIF packet flags */
void av1_s73as_0039aa00(s32 a0, s32 a1, u32 *pkt)
{
#if !defined(__mips__)
    u32 v;
    (void)a0;
    (void)a1;
    if (pkt == NULL) {
        return;
    }
    v = av1_s73as_rd_u32_ee29(pkt, 0);
    if ((v & 0x02000000U) != 0U && (v & 0x00060000U) != 0U) {
        v |= 0x00060000U;
        av1_s73as_wr_u32_ee29(pkt, 0, v);
        v = av1_s73as_rd_u32_ee29(pkt, 0);
    }
    if ((v & 0x00010000U) != 0U) {
        v = (v & 0xfffeffffU) | 0x00020000U;
        av1_s73as_wr_u32_ee29(pkt, 0, v);
        if ((v & 0x00010000U) != 0U) {
            av1_s73as_wr_u32_ee29(pkt, 8, 48U);
            av1_s73as_wr_u32_ee29(pkt, 12, 32U);
            goto done;
        }
    }
    if ((av1_s73as_rd_u32_ee29(pkt, 0) & 0x00020000U) != 0U) {
        av1_s73as_wr_u32_ee29(pkt, 8, 32U);
        av1_s73as_wr_u32_ee29(pkt, 12, 1024U);
    } else {
        av1_s73as_wr_u32_ee29(pkt, 8, 64U);
    }
done:
    av1_s73as_wr_u32_ee29(pkt, 8, av1_s73as_rd_u32_ee29(pkt, 8) | 0x00037000U);
    av1_s73as_wr_u32_ee29(pkt, 16, 14U);
#else
    u32 v;
    (void)a0;
    (void)a1;
    if ((pkt[0] & 0x02000000U) != 0U && (pkt[0] & 0x00060000U) != 0U) {
        pkt[0] |= 0x00060000U;
    }
    v = pkt[0];
    if ((v & 0x00010000U) != 0U) {
        v = (v & 0xfffeffffU) | 0x00020000U;
        pkt[0] = v;
        if ((v & 0x00010000U) != 0U) {
            pkt[2] = 48U;
            pkt[3] = 32U;
            goto done;
        }
    }
    if ((pkt[0] & 0x00020000U) != 0U) {
        pkt[2] = 32U;
        pkt[3] = 1024U;
    } else {
        pkt[2] = 64U;
    }
done:
    pkt[2] |= 0x00037000U;
    pkt[4] = 14U;
#endif
}

/* 0x00373a28 (176 B): wait for IPU tag idle / poll count 5000 */
s64 av1_s73as_00373a28(u8 *obj)
{
#if !defined(__mips__)
    (void)obj;
    return 0LL;
#else
    s32 cnt = 0;
    s64 v = *(volatile s64 *)0x10002000U;
    if (v >= 0LL) {
        return v;
    }
    if ((*(volatile u32 *)0x10002010U & 0x4000U) != 0U) {
        return v;
    }
    do {
        if (cnt > 5000) {
            av1_s73as_0036fa70(*(void **)(obj + 0x858));
            cnt = 0;
        } else {
            cnt++;
        }
        v = *(volatile s64 *)0x10002000U;
        if (v >= 0LL) {
            return v;
        }
    } while ((*(volatile u32 *)0x10002010U & 0x4000U) == 0U);
    return v;
#endif
}
