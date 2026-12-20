#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);

static __attribute__((unused)) inline f32 av1_s73as_fmax_g8(f32 a, f32 b) { return (a > b) ? a : b; }
static __attribute__((unused)) inline f32 av1_s73as_fmin_g8(f32 a, f32 b) { return (a < b) ? a : b; }
static inline u32 av1_s73as_rd_u32_g8(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_g8(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u8_g8(void *b, s32 o, u8 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_g8(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_u32_g8(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s73as_wr_f32_g8(void *b, s32 o, f32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#else
static __inline__ f32 av1_s73as_fmax_g8(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_fmin_g8(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Audio Unit (-G8):
 * ee-gcc-2.95.3-136 -O2 -G8 -fno-common
 */

#if defined(__mips__)
static __inline__ u32 av1_s73as_bswap32_g8(u32 v)
{
    return (v << 24) | ((v & 0xff00U) << 8) | ((v >> 8) & 0xff00U) | (v >> 24);
}
#endif

extern s32 av1_s73as_0042b9c4;
extern s32 av1_s73as_0042b9bc;
extern s32 av1_s73as_0042b9b4;
extern s32 av1_s73as_0042b9b8;
extern const char av1_s73as_str_0042b9d0[];
extern void *av1_s73as_0042bb54;
extern void *av1_s73as_0042bfac;
extern s32 av1_s73as_0042bfb8;
extern s32 av1_s73as_0042cfdc;
extern s32 av1_s73as_0042cfe0;
extern void *av1_s73as_0042b9b0;

extern s32 av1_s73as_00355f48(void *p, s32 flag);
extern void *av1_s73as_0021d158(s32 sz);
extern void av1_s73as_0021d2b8(void *p);
extern void av1_s73as_0021d348(void *p);
extern u32 av1_s73as_00358620(void *p);
extern void *av1_s73as_0034f9e0(void *dst, void *a1, u32 a2);
extern void av1_s73as_00358758(void *p, u32 a1);
extern void av1_s73as_00357fe0(void *p, void *a1);
extern s32 av1_s73as_00381740(const char *a, const char *b, u32 n);
extern void av1_s73as_00355f58(void *p, s32 flag, s32 val);

/* 0x0034fca8 (80 B): init audio buffer descriptor */
void *av1_s73as_0034fca8(u8 *self, s32 a1, s32 a2, s32 a3, const u32 *t0)
{
#if !defined(__mips__)
    u8 *lst;
    if (self == NULL) {
        return NULL;
    }
    lst = self + 0x14;
    av1_s73as_wr_s32_g8(self, 0x00, a1);
    av1_s73as_wr_s32_g8(self, 0x08, av1_s73as_0042b9c4);
    av1_s73as_wr_s32_g8(self + 8, 4, 22050);
    av1_s73as_wr_u32_g8(lst, 4, 0U);
    av1_s73as_wr_u32_g8(self, 0x14, 0U);
    av1_s73as_wr_u8_g8(lst, 8, 1U);
    av1_s73as_wr_u32_g8(lst, 0x0c, 0U);
    av1_s73as_wr_s32_g8(self, 0x04, a2);
    av1_s73as_wr_s32_g8(self, 0x10, a3);
    if (t0 != NULL) {
        av1_s73as_wr_u32_g8(self, 0x08, av1_s73as_rd_u32_g8(t0, 0));
        av1_s73as_wr_u32_g8(self + 8, 4, av1_s73as_rd_u32_g8(t0, 4));
    }
    return self;
#else
    s32 g = av1_s73as_0042b9c4;
    s32 def_rate = 22050;
    u8 *p8;
    u8 *lst;
    *(s32 *)(self + 0x00) = a1;
    *(s32 *)(self + 0x08) = g;
    p8 = self + 8;
    *(s32 *)(p8 + 4) = def_rate;
    lst = self + 0x14;
    *(u32 *)(lst + 4) = 0U;
    *(u32 *)(self + 0x14) = 0U;
    lst[8] = 1U;
    *(u32 *)(lst + 0x0c) = 0U;
    *(s32 *)(self + 0x04) = a2;
    *(s32 *)(self + 0x10) = a3;
    *(u32 *)(self + 0x08) = t0[0];
    *(u32 *)(p8 + 4) = t0[1];
    return self;
#endif
}

/* 0x0034c050 (152 B): compute duration in ms from byte size and flags */
u32 av1_s73as_0034c050(u8 *self, u32 bytes, u32 rate)
{
    u32 samples;
#if !defined(__mips__)
    if (self == NULL || rate == 0U) {
        return 0U;
    }
#endif
    samples = bytes;
    if ((av1_s73as_00355f48(self, av1_s73as_0042b9bc) & 0xff) != 0) {
        samples = (samples << 1) + samples + (samples >> 1);
    }
    if ((av1_s73as_00355f48(self, av1_s73as_0042b9b4) & 0xff) != 0) {
        samples >>= 1;
    }
    if ((av1_s73as_00355f48(self, av1_s73as_0042b9b8) & 0xff) != 0) {
        samples >>= 1;
    }
    return (samples * 1000U) / rate;
}

/* 0x0034c0e8 (164 B): parse VAGp header rate and flags */
void av1_s73as_0034c0e8(u8 *self, const u8 *hdr)
{
#if !defined(__mips__)
    u32 rate;
    if (self == NULL || hdr == NULL) {
        return;
    }
    rate = av1_s73as_rd_u32_g8(hdr, 0x10);
    if (av1_s73as_00381740((const char *)hdr, av1_s73as_str_0042b9d0, 4U) == 0) {
        rate = (rate << 24) | ((rate & 0xff00U) << 8) | ((rate >> 8) & 0xff00U) | (rate >> 24);
    }
    av1_s73as_wr_u32_g8(self, 4, rate);
    av1_s73as_00355f58(self, av1_s73as_0042b9b8, 0);
    av1_s73as_00355f58(self, av1_s73as_0042b9b4, 1);
    av1_s73as_00355f58(self, av1_s73as_0042b9bc, 1);
#else
    u32 rate = *(const u32 *)(hdr + 0x10);
    if (av1_s73as_00381740((const char *)hdr, av1_s73as_str_0042b9d0, 4U) == 0) {
        rate = av1_s73as_bswap32_g8(rate);
    }
    *(u32 *)(self + 4) = rate;
    av1_s73as_00355f58(self, av1_s73as_0042b9b8, 0);
    av1_s73as_00355f58(self, av1_s73as_0042b9b4, 1);
    av1_s73as_00355f58(self, av1_s73as_0042b9bc, 1);
#endif
}

/* 0x003555a8 (180 B): release global sound bank table */
void av1_s73as_003555a8(void)
{
#if !defined(__mips__)
    u8 *mgr = (u8 *)av1_s73as_0042bb54;
    if (mgr == NULL) {
        return;
    }
    av1_s73as_0021d2b8(mgr);
    av1_s73as_0042bb54 = NULL;
#else
    u8 *mgr = (u8 *)av1_s73as_0042bb54;
    if (mgr != NULL) {
        u8 *tbl = *(u8 **)(mgr + 8);
        if (tbl != NULL) {
            s32 n = *(s32 *)(tbl + 4);
            s32 i = 0;
            if (n > 0) {
                do {
                    void *item = (*(void ***)tbl)[i];
                    if (item != NULL) {
                        av1_s73as_0021d348(item);
                    }
                    i++;
                } while (i < n);
            }
            tbl = *(u8 **)(mgr + 8);
            if (tbl != NULL) {
                if (*(void **)tbl != NULL) {
                    av1_s73as_0021d2b8(*(void **)tbl);
                }
                av1_s73as_0021d2b8(tbl);
                *(void **)(mgr + 8) = NULL;
            }
        }
        av1_s73as_0021d2b8(mgr);
        av1_s73as_0042bb54 = NULL;
    }
#endif
}

/* 0x00363700 (200 B): release arena-tracked or heap allocation */
void av1_s73as_00363700(u8 *ptr)
{
#if !defined(__mips__)
    u8 *blk = (u8 *)av1_s73as_0042bfac;
    u32 steps = 0U;
    if (ptr == NULL) {
        return;
    }
    while (blk != NULL && steps < 4096U) {
        if (ptr >= blk && ptr < blk + av1_s73as_rd_u32_g8(blk, 0)) {
            s32 ref = av1_s73as_rd_s32_g8(blk, 8) - 1;
            av1_s73as_wr_s32_g8(blk, 8, ref);
            av1_s73as_0042cfdc--;
            if (ref == 0) {
                u8 *prev = (u8 *)av1_s73as_ptr_read(blk, 0x10);
                u8 *next = (u8 *)av1_s73as_ptr_read(blk, 0x0c);
                if (prev != NULL) {
                    av1_s73as_ptr32_write(prev, 0x0c, next);
                } else {
                    av1_s73as_0042bfac = next;
                }
                if (next != NULL) {
                    av1_s73as_ptr32_write(next, 0x10, prev);
                }
                av1_s73as_0042cfe0--;
                av1_s73as_0021d2b8(blk);
            }
            return;
        }
        blk = (u8 *)av1_s73as_ptr_read(blk, 0x0c);
        steps++;
    }
    av1_s73as_0021d2b8(ptr);
    av1_s73as_0042bfb8--;
#else
    if (ptr != NULL) {
        u8 *blk = (u8 *)av1_s73as_0042bfac;
        while (blk != NULL) {
            if ((u32)blk < (u32)ptr && (u32)ptr < (u32)(blk + *(u32 *)blk)) {
                av1_s73as_0042cfdc--;
                if (--(*(s32 *)(blk + 8)) == 0) {
                    if (*(u8 **)(blk + 0x10) != NULL) {
                        *(void **)(*(u8 **)(blk + 0x10) + 0x0c) = *(void **)(blk + 0x0c);
                    } else {
                        av1_s73as_0042bfac = *(void **)(blk + 0x0c);
                    }
                    if (*(u8 **)(blk + 0x0c) != NULL) {
                        *(void **)(*(u8 **)(blk + 0x0c) + 0x10) = *(void **)(blk + 0x10);
                    }
                    av1_s73as_0042cfe0--;
                    av1_s73as_0021d2b8(blk);
                }
                return;
            }
            blk = *(u8 **)(blk + 0x0c);
        }
        av1_s73as_0042bfb8--;
        av1_s73as_0021d2b8(ptr);
    }
#endif
}

/* 0x0034fa90 (232 B): allocate and enqueue voice node */
void *av1_s73as_0034fa90(u8 *mgr)
{
#if !defined(__mips__)
    u32 slot;
    u8 *v;
    if (mgr == NULL) {
        return NULL;
    }
    slot = av1_s73as_00358620(av1_s73as_ptr_read(mgr, 0));
    if (slot == 0xffffU) {
        return NULL;
    }
    v = (u8 *)av1_s73as_0034f9e0(av1_s73as_0021d158(0x2c), mgr, slot);
    if (v == NULL) {
        av1_s73as_00358758(av1_s73as_ptr_read(mgr, 0), slot);
        return NULL;
    }
    if ((av1_s73as_00355f48(mgr + 8, (s32)(uintptr_t)av1_s73as_0042b9b0) & 0xff) != 0) {
        av1_s73as_00357fe0(av1_s73as_ptr_read(mgr, 0), v);
        return v;
    }
    return v;
#else
    u32 slot = av1_s73as_00358620(*(void **)mgr);
    u8 *v;
    if (slot == 0xffffU) {
        return NULL;
    }
    v = (u8 *)av1_s73as_0034f9e0(av1_s73as_0021d158(0x2c), mgr, slot);
    if (v == NULL) {
        av1_s73as_00358758(*(void **)mgr, slot);
        return NULL;
    }
    if ((av1_s73as_00355f48(mgr + 8, (s32)av1_s73as_0042b9b0) & 0xff) != 0) {
        av1_s73as_00357fe0(*(void **)mgr, v);
        return v;
    }
    {
        u8 *list = mgr + 0x14;
        u8 *head = *(u8 **)list;
        if (head == NULL) {
            *(void **)(list + 4) = v;
            *(void **)list = v;
            *(void **)(v + 0x28) = NULL;
            *(void **)(v + 0x24) = NULL;
        } else {
            *(void **)(v + 0x28) = head;
            *(void **)(v + 0x24) = NULL;
            *(void **)(*(u8 **)list + 0x24) = v;
            *(void **)list = v;
        }
        *(s32 *)(list + 0x0c) += 1;
        return v;
    }
#endif
}
