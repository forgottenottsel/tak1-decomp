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

static inline u8 av1_s73as_rd_u8_s295(const void *b, s32 o) {
    u8 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_rd_u32_s295(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_s295(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline f32 av1_s73as_rd_f32_s295(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u32_s295(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_s295(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 SDK Unit (ee-gcc-2.95.3-136 -O2 -G8):
 * ee-gcc-2.95.3-136 -O2 -G8 -fno-common
 */

extern u8 av1_s73as_003e9a10[256];
extern u8 av1_s73as_0045e3c0[1024];
extern s32 av1_s73as_0042c2bc;
extern void *av1_s73as_0042c2c0;
extern void *av1_s73as_0042c2c4;
extern u8 av1_s73as_0042c1f4;
extern void *av1_s73as_0042b988;
extern void *av1_s73as_0042cff8;

extern void av1_s73as_00392b28(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
extern void av1_s73as_0036a6a8(u32 *dst, u32 reg, u64 val);
extern void *av1_s73as_0021d158(s32 sz);
extern void av1_s73as_0021d2b8(void *p);
extern void av1_s73as_003780c0(void *p, s32 a1);
extern void av1_s73as_00377b00(void *p, s32 a1);
extern void av1_s73as_0034b4c0(void *p);
extern void av1_s73as_0034b4f8(void *p);
extern void *av1_s73as_00368800(void *p);
extern void av1_s73as_00368818(void *p, s32 a1);
extern f32 av1_s73as_00349948(void *p);
extern s32 av1_s73as_003688d0(void *p, s32 a1, f32 f);
extern void av1_s73as_0036c018(s32 x);
extern void av1_s73as_0036a358(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s73as_0036a790(void *p);
extern void av1_s73as_0036a870(s32 a0, s32 a1);
extern void av1_s73as_00368988(u8 *self);
extern void av1_s73as_00257f38(void *p);
extern void av1_s73as_0024ce68(void);

/* 0x0036cbb0 (20 B): VU0 cfc2/ctc2 status bit 0x200 set */
void av1_s73as_0036cbb0(void)
{
#if defined(__mips__)
    u32 v;
    __asm__ __volatile__("cfc2 %0, $28" : "=r"(v));
    v |= 0x200U;
    __asm__ __volatile__("ctc2 %0, $28" : : "r"(v));
#endif
}

/* 0x0037cb20 (28 B): bit-level fabsf */
f32 av1_s73as_0037cb20(f32 x)
{
#if !defined(__mips__)
    u32 bits = 0U;
    f32 out = 0.0f;
    memcpy(&bits, &x, sizeof(bits));
    bits &= 0x7fffffffU;
    memcpy(&out, &bits, sizeof(out));
    return out;
#else
    union { f32 f; u32 u; } v;
    v.f = x;
    v.u &= 0x7fffffffU;
    return v.f;
#endif
}

/* 0x00376918 (32 B): BCD byte to decimal digit-packed nibble? (v - (v>>4)*6) */
u32 av1_s73as_00376918(u32 v)
{
    u8 b = (u8)v;
    return (u8)(b - (b >> 4) * 6);
}

/* 0x00393bd0 (32 B): forwarder with table 0x003e9a10 */
void av1_s73as_00393bd0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    av1_s73as_00392b28(a0, a1, a2, a3, a4, av1_s73as_003e9a10);
}

/* 0x00393c60 (32 B): forwarder with table 0x003e9a10 */
void av1_s73as_00393c60(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    av1_s73as_00392b28(a0, a1, a2, a3, a4, av1_s73as_003e9a10);
}

/* 0x0036a768 (36 B): sceGsSetTexflush */
void av1_s73as_0036a768(u32 *dst, u32 val)
{
    av1_s73as_0036a6a8(dst, 0x53U, (u64)val);
}

/* 0x0036ccb0 (36 B): trigger GIF/VIF stop-and-reset registers */
void av1_s73as_0036ccb0(void)
{
#if !defined(__mips__)
    av1_s73as_wr_u32_s295(av1_s73as_mmio_dummy, 0, 1U);
    av1_s73as_wr_u32_s295(av1_s73as_mmio_dummy, 4, 6U);
#else
    *(volatile u32 *)0x10003c10U = 1U;
    *(volatile u32 *)0x10003c20U = 6U;
#endif
}

/* 0x0036f9f8 (36 B): set slot word pair and return previous +0x0c */
u32 av1_s73as_0036f9f8(u8 *self, s32 idx, u32 val0, u32 val1)
{
#if !defined(__mips__)
    u8 *base;
    u32 old;
    if (self == NULL) {
        return 0U;
    }
    base = (u8 *)av1_s73as_ptr_read(self, 0x40);
    if (base == NULL) {
        return 0U;
    }
    av1_s73as_wr_u32_s295(base, idx * 8 + 0x10, val1);
    old = av1_s73as_rd_u32_s295(base, idx * 8 + 0x0c);
    av1_s73as_wr_u32_s295(base, idx * 8 + 0x0c, val0);
    return old;
#else
    u8 *base = *(u8 **)(self + 0x40);
    u32 *p = (u32 *)(base + idx * 8 + 0x0c);
    u32 old;
    *(u32 *)(base + idx * 8 + 0x10) = val1;
    old = *p;
    *p = val0;
    return old;
#endif
}

/* 0x00380918 (36 B): __isnanf bit check */
s32 av1_s73as_00380918(f32 x)
{
#if !defined(__mips__)
    u32 bits = 0U;
    memcpy(&bits, &x, sizeof(bits));
    bits = (bits & 0x7fffffffU) + 0x80800000U;
    return (s32)(bits >> 31);
#else
    union { f32 f; u32 u; } v;
    u32 b;
    v.f = x;
    b = (v.u & 0x7fffffffU) + 0x80800000U;
    return (s32)(b >> 31);
#endif
}

/* 0x00380a28 (36 B): __finitef bit check */
s32 av1_s73as_00380a28(f32 x)
{
#if !defined(__mips__)
    u32 bits = 0U;
    memcpy(&bits, &x, sizeof(bits));
    bits = 0x7f800000U - (bits & 0x7fffffffU);
    return (s32)(bits >> 31);
#else
    union { f32 f; u32 u; } v;
    u32 b;
    v.f = x;
    b = 0x7f800000U - (v.u & 0x7fffffffU);
    return (s32)(b >> 31);
#endif
}

/* 0x0036a738 (44 B): sceGsSetColclamp */
void av1_s73as_0036a738(u32 *dst, u32 lo, u32 hi)
{
    av1_s73as_0036a6a8(dst, 0x52U, ((u64)hi << 32) | (u64)lo);
}

/* 0x00377948 (44 B): lookup node by key in global linked list */
void *av1_s73as_00377948(u32 key)
{
#if !defined(__mips__)
    u8 *cur = (u8 *)av1_s73as_0042c2c4;
    u32 steps = 0U;
    while (cur != NULL && steps < 4096U) {
        u8 *d = (u8 *)av1_s73as_ptr_read(cur, 4);
        if (d != NULL && av1_s73as_rd_u32_s295(d, 0) == key) {
            return cur;
        }
        cur = (u8 *)av1_s73as_ptr_read(cur, 0);
        steps++;
    }
    return NULL;
#else
    u8 *cur = (u8 *)av1_s73as_0042c2c4;
    if (cur != NULL) {
        do {
            if (**(u32 **)(cur + 4) == key) {
                return cur;
            }
            cur = *(u8 **)cur;
        } while (cur != NULL);
    }
    return NULL;
#endif
}

/* 0x003781a8 (44 B): find max u32 value across linked list */
u32 av1_s73as_003781a8(s32 unused, u8 *cur)
{
#if !defined(__mips__)
    u32 best = 0U;
    u32 steps = 0U;
    (void)unused;
    while (cur != NULL && steps < 4096U) {
        u8 *a = (u8 *)av1_s73as_ptr_read(cur, 4);
        u8 *b = (a != NULL) ? (u8 *)av1_s73as_ptr_read(a, 8) : NULL;
        u32 val = (b != NULL) ? av1_s73as_rd_u32_s295(b, 4) : 0U;
        if (best < val) {
            best = val;
        }
        cur = (u8 *)av1_s73as_ptr_read(cur, 0);
        steps++;
    }
    return best;
#else
    u32 best = 0U;
    (void)unused;
    while (cur != NULL) {
        u8 *a = *(u8 **)(cur + 4);
        u8 *b = *(u8 **)(a + 8);
        u32 val = *(u32 *)(b + 4);
        if (best < val) {
            best = val;
        }
        cur = *(u8 **)cur;
    }
    return best;
#endif
}

/* 0x0036a6d8 (48 B): sceGsSetBitbltbuf helper */
void av1_s73as_0036a6d8(u32 *dst, u32 a1, u32 a2, u32 a3)
{
    av1_s73as_0036a6a8(dst, 0x50U, ((u64)a3 << 56) | ((u64)a2 << 48) | ((u64)a1 << 32));
}

/* 0x0036a708 (48 B): sceGsSetTrxpos helper */
void av1_s73as_0036a708(u32 *dst, u32 a1, u32 a2, u32 a3)
{
    av1_s73as_0036a6a8(dst, 0x51U, ((u64)a1 << 59) | ((u64)a3 << 48) | ((u64)a2 << 32));
}

/* 0x00380bb0 (48 B): copysignf */
f32 av1_s73as_00380bb0(f32 x, f32 y)
{
#if !defined(__mips__)
    u32 bx = 0U;
    u32 by = 0U;
    f32 out = 0.0f;
    memcpy(&bx, &x, sizeof(bx));
    memcpy(&by, &y, sizeof(by));
    bx = (bx & 0x7fffffffU) | (by & 0x80000000U);
    memcpy(&out, &bx, sizeof(out));
    return out;
#else
    union { f32 f; u32 u; } ux, uy;
    ux.f = x;
    uy.f = y;
    ux.u = (ux.u & 0x7fffffffU) | (uy.u & 0x80000000U);
    return ux.f;
#endif
}

/* 0x00381d20 (52 B): raw byte copy */
void av1_s73as_00381d20(u8 *dst, const u8 *src, u32 n)
{
#if !defined(__mips__)
    if (dst == NULL || src == NULL) {
        return;
    }
#endif
    while (n-- != 0U) {
        *dst++ = *src++;
    }
}

/* 0x0038a068 (52 B): push block onto pool free list */
void av1_s73as_0038a068(u8 *pool, u8 *blk)
{
#if !defined(__mips__)
    u32 idx;
    u8 *lists;
    void *next;
    if (pool == NULL || blk == NULL) {
        return;
    }
    idx = av1_s73as_rd_u32_s295(blk, 4);
    lists = (u8 *)av1_s73as_ptr_read(pool, 0x4c);
    if (lists == NULL) {
        return;
    }
    next = av1_s73as_ptr_read(lists, (s32)(idx * 4U));
    av1_s73as_ptr32_write(blk, 0, next);
    av1_s73as_ptr32_write(lists, (s32)(idx * 4U), blk);
#else
    if (blk != NULL) {
        u32 idx = *(u32 *)(blk + 4);
        *(void **)blk = (*(void ***)(pool + 0x4c))[idx];
        (*(void ***)(pool + 0x4c))[idx] = blk;
    }
#endif
}

/* 0x0037c4b8 (88 B): find node whose data matches 2-word key */
void *av1_s73as_0037c4b8(u8 *head, const u32 *key)
{
#if !defined(__mips__)
    u8 *cur;
    u32 k0;
    u32 k1;
    u32 steps = 0U;
    if (head == NULL || key == NULL) {
        return NULL;
    }
    k0 = av1_s73as_rd_u32_s295(key, 0);
    k1 = av1_s73as_rd_u32_s295(key, 4);
    cur = (u8 *)av1_s73as_ptr_read(head, 0);
    while (cur != NULL && steps < 4096U) {
        u8 *d = (u8 *)av1_s73as_ptr_read(cur, 4);
        if (d != NULL &&
            av1_s73as_rd_u32_s295(d, 0) == k0 &&
            av1_s73as_rd_u32_s295(d, 4) == k1) {
            return d;
        }
        cur = (u8 *)av1_s73as_ptr_read(cur, 0);
        steps++;
    }
    return NULL;
#else
    u8 *cur = *(u8 **)head;
    if (cur != NULL) {
        u32 k0 = key[0];
        do {
            u32 *d = *(u32 **)(cur + 4);
            s32 ok = (d[0] == k0 && d[1] == key[1]);
            if (ok) {
                return d;
            }
            cur = *(u8 **)cur;
        } while (cur != NULL);
    }
    return NULL;
#endif
}

/* 0x003778e8 (96 B): register global node and invoke init vtable hook */
void av1_s73as_003778e8(void *p)
{
#if !defined(__mips__)
    u8 *obj = (u8 *)p;
    u8 *node;
    void (*fn)(void *);
    (void)fn;
    if (obj == NULL) {
        return;
    }
    node = (u8 *)av1_s73as_0021d158(8);
    if (node != NULL) {
        av1_s73as_ptr32_write(node, 4, obj);
        av1_s73as_ptr32_write(node, 0, av1_s73as_0042c2c4);
        av1_s73as_0042c2c4 = node;
    }
#else
    u8 *obj = (u8 *)p;
    u8 *node = (u8 *)av1_s73as_0021d158(8);
    *(void **)(node + 4) = obj;
    *(void **)node = NULL;
    {
        u8 *vt = *(u8 **)(obj + 0x20);
        s16 adj = *(s16 *)(vt + 8);
        void (*fn)(void *, s32) = *(void (**)(void *, s32))(vt + 0x0c);
        fn(obj + adj, av1_s73as_0042c2bc);
    }
    *(void **)node = av1_s73as_0042c2c4;
    av1_s73as_0042c2c4 = node;
#endif
}

/* 0x00377798 (100 B): shutdown global list and clear active items */
void av1_s73as_00377798(void)
{
#if !defined(__mips__)
    u8 *cur = (u8 *)av1_s73as_0042c2c4;
    u32 steps = 0U;
    if (av1_s73as_0042c2c0 != NULL) {
        av1_s73as_003780c0(av1_s73as_0042c2c0, 3);
    }
    if ((void *)(uintptr_t)av1_s73as_0042c2bc != NULL) {
        av1_s73as_00377b00((void *)(uintptr_t)av1_s73as_0042c2bc, 3);
    }
    while (cur != NULL && steps < 4096U) {
        u8 *next = (u8 *)av1_s73as_ptr_read(cur, 0);
        av1_s73as_0042c2c4 = next;
        av1_s73as_0021d2b8(cur);
        cur = next;
        steps++;
    }
    av1_s73as_0042c2bc = 0;
#else
    if (av1_s73as_0042c2c0 != NULL) {
        av1_s73as_003780c0(av1_s73as_0042c2c0, 3);
    }
    if (av1_s73as_0042c2bc != 0) {
        av1_s73as_00377b00((void *)av1_s73as_0042c2bc, 3);
    }
    {
        void *cur = av1_s73as_0042c2c4;
        while (cur != NULL) {
            av1_s73as_0042c2c4 = *(void **)cur;
            av1_s73as_0021d2b8(cur);
            cur = av1_s73as_0042c2c4;
        }
    }
    av1_s73as_0042c2bc = 0;
#endif
}

/* 0x00368230 (132 B): create and activate video/display object */
s32 av1_s73as_00368230(u8 *self)
{
#if !defined(__mips__)
    u8 *obj;
    f32 aspect;
    if (self == NULL) {
        return 0;
    }
    av1_s73as_0034b4c0(av1_s73as_0042b988);
    obj = (u8 *)av1_s73as_00368800(av1_s73as_0021d158(12));
    av1_s73as_ptr32_write(self, 0, obj);
    if (obj == NULL) {
        return 0;
    }
    aspect = av1_s73as_00349948(av1_s73as_0042b988);
    if (av1_s73as_003688d0(obj, (s32)av1_s73as_0042c1f4, aspect) != 0) {
        return 1;
    }
    av1_s73as_00368818(obj, 3);
    av1_s73as_ptr32_write(self, 0, NULL);
    return 0;
#else
    void *obj;
    f32 aspect;
    av1_s73as_0034b4c0(av1_s73as_0042b988);
    obj = av1_s73as_00368800(av1_s73as_0021d158(12));
    *(void **)self = obj;
    if (obj != NULL) {
        aspect = av1_s73as_00349948(av1_s73as_0042b988);
        if (av1_s73as_003688d0(*(void **)self, (s32)av1_s73as_0042c1f4, aspect) != 0) {
            return 1;
        }
        if (*(void **)self != NULL) {
            av1_s73as_00368818(*(void **)self, 3);
        }
        *(void **)self = NULL;
    }
    return 0;
#endif
}

/* 0x00369798 (160 B): fill uncached display buffer and start video mode */
void av1_s73as_00369798(s32 color)
{
#if !defined(__mips__)
    (void)color;
    av1_s73as_0036c018(0);
    av1_s73as_0036a358(av1_s73as_0042cff8, av1_s73as_0045e3c0, 0, 0, 720, 960);
    av1_s73as_0036a790(av1_s73as_0042cff8);
    av1_s73as_0036a870(0, 0);
#else
    volatile u32 *p = (volatile u32 *)(((u32)av1_s73as_0045e3c0 & 0x0fffffffU) | 0x20000000U);
    s32 i = 255;
    p += 255;
    do {
        *p-- = (u32)color;
        i--;
    } while (i >= 0);
    av1_s73as_0036c018(0);
    av1_s73as_0036a358(av1_s73as_0042cff8, av1_s73as_0045e3c0, 0, 0, 720, 960);
    av1_s73as_0036a790(av1_s73as_0042cff8);
    av1_s73as_0036a870(0, 0);
#endif
}

/* 0x00368528 (200 B): flush display request queue and destroy session */
void av1_s73as_00368528(u8 *self)
{
#if !defined(__mips__)
    u8 *node;
    if (self == NULL) {
        return;
    }
    while ((node = (u8 *)av1_s73as_ptr_read(self, 4)) != NULL) {
        u8 *next = (u8 *)av1_s73as_ptr_read(node, 0x88);
        av1_s73as_ptr32_write(self, 4, next);
        if (av1_s73as_ptr_read(self, 8) == node) {
            av1_s73as_ptr32_write(self, 8, av1_s73as_ptr_read(node, 0x84));
        } else if (next != NULL) {
            av1_s73as_ptr32_write(next, 0x84, av1_s73as_ptr_read(node, 0x84));
        }
        if (av1_s73as_rd_u8_s295(self, 0x0c) != 0U) {
            av1_s73as_0021d2b8(node);
        } else {
            av1_s73as_ptr32_write(node, 0x88, NULL);
            av1_s73as_ptr32_write(node, 0x84, NULL);
        }
        av1_s73as_wr_s32_s295(self, 0x10, av1_s73as_rd_s32_s295(self, 0x10) - 1);
    }
    if (av1_s73as_ptr_read(self, 0) != NULL) {
        av1_s73as_00368988(av1_s73as_ptr_read(self, 0));
        av1_s73as_00368818(av1_s73as_ptr_read(self, 0), 3);
        av1_s73as_ptr32_write(self, 0, NULL);
    }
    av1_s73as_0034b4f8(av1_s73as_0042b988);
#else
    u8 *list = self + 4;
    if (*(void **)(self + 4) != NULL) {
        do {
            u8 *node = *(u8 **)list;
            *(void **)list = *(void **)(node + 0x88);
            if (*(u8 **)(list + 4) == node) {
                *(void **)(list + 4) = *(void **)(node + 0x84);
            } else {
                *(void **)(*(u8 **)(node + 0x88) + 0x84) = *(void **)(node + 0x84);
            }
            if (*(u8 *)(list + 8) != 0U) {
                av1_s73as_0021d2b8(node);
            } else {
                *(void **)(node + 0x84) = NULL;
                *(void **)(node + 0x88) = NULL;
            }
            *(s32 *)(list + 0x0c) -= 1;
        } while (*(void **)list != NULL);
    }
    if (*(void **)self != NULL) {
        av1_s73as_00368988(*(void **)self);
        if (*(void **)self != NULL) {
            av1_s73as_00368818(*(void **)self, 3);
        }
        *(void **)self = NULL;
    }
    av1_s73as_0034b4f8(av1_s73as_0042b988);
#endif
}

/* 0x00368150 (212 B): display manager destructor */
void av1_s73as_00368150(u8 *self, s32 flags)
{
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    av1_s73as_00257f38(self + 4);
    av1_s73as_0024ce68();
    if (av1_s73as_rd_u8_s295(self, 0x0c) != 0U) {
        u8 *node;
        while ((node = (u8 *)av1_s73as_ptr_read(self, 4)) != NULL) {
            u8 *next = (u8 *)av1_s73as_ptr_read(node, 0x88);
            av1_s73as_ptr32_write(self, 4, next);
            if (av1_s73as_ptr_read(self, 8) == node) {
                av1_s73as_ptr32_write(self, 8, av1_s73as_ptr_read(node, 0x84));
            } else if (next != NULL) {
                av1_s73as_ptr32_write(next, 0x84, av1_s73as_ptr_read(node, 0x84));
            }
            if (av1_s73as_rd_u8_s295(self, 0x0c) != 0U) {
                av1_s73as_0021d2b8(node);
            } else {
                av1_s73as_ptr32_write(node, 0x88, NULL);
                av1_s73as_ptr32_write(node, 0x84, NULL);
            }
            av1_s73as_wr_s32_s295(self, 0x10, av1_s73as_rd_s32_s295(self, 0x10) - 1);
        }
    }
    if ((flags & 1) != 0) {
        av1_s73as_0021d2b8(self);
    }
#else
    u8 *list = self + 4;
    av1_s73as_00257f38(list);
    av1_s73as_0024ce68();
    if (*(u8 *)(list + 8) != 0U && *(void **)(self + 4) != NULL) {
        do {
            u8 *node = *(u8 **)list;
            *(void **)list = *(void **)(node + 0x88);
            if (*(u8 **)(list + 4) == node) {
                *(void **)(list + 4) = *(void **)(node + 0x84);
            } else {
                *(void **)(*(u8 **)(node + 0x88) + 0x84) = *(void **)(node + 0x84);
            }
            if (*(u8 *)(list + 8) != 0U) {
                av1_s73as_0021d2b8(node);
            } else {
                *(void **)(node + 0x84) = NULL;
                *(void **)(node + 0x88) = NULL;
            }
            *(s32 *)(list + 0x0c) -= 1;
        } while (*(void **)list != NULL);
    }
    if ((flags & 1) != 0) {
        av1_s73as_0021d2b8(self);
    }
#endif
}
