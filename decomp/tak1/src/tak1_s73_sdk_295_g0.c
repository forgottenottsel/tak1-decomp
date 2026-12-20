#include "ps2_types.h"

#if !defined(__mips__)
#include <math.h>
#include <stdint.h>
#include <string.h>

extern u8 av1_s73as_mmio_dummy[4096];
extern u8 av1_s73as_scratch_dummy[16384];
void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);
const void *av1_s73as_cptr_read(const void *base, s32 off);

#define AV1_S73AS_OFF(b, o) (((b) != NULL) ? ((u8 *)(b) + (o)) : NULL)

static inline u8 av1_s73as_rd_u8_s295g0(const void *b, s32 o) {
    u8 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_rd_u32_s295g0(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_s295g0(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline f32 av1_s73as_rd_f32_s295g0(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u8_s295g0(void *b, s32 o, u8 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_u32_s295g0(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_s295g0(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_f32_s295g0(void *b, s32 o, f32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 SDK Unit (ee-gcc-2.95.3-136 -O2 -G0):
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common
 */

extern const u8 av1_s73as_ctype_0041e8a9[256];
extern u8 av1_s73as_00469860[64];
extern u8 av1_s73as_004698a0[96];
extern u8 av1_s73as_00469900[64];
extern void av1_s73as_003778e8(void *p);

extern const char av1_s73as_str_0041d060[];
extern u8 av1_s73as_003e5700[256];
extern u8 av1_s73as_00456840[64];
extern u8 av1_s73as_0044e7c0[256];
extern u8 av1_s73as_00440f30[256];
extern u8 av1_s73as_0041e178[64];
extern u8 av1_s73as_0041e1c0[64];
extern u8 av1_s73as_0041e1d8[64];
extern u32 av1_s73as_0042cff0_val;

extern void *av1_s73as_0021ca78(s32 sz, s32 align, s32 flag);
extern void *av1_s73as_00380c84(void *dst, const void *src, s32 len);
extern void av1_s73as_0021d098(void *p);
extern void *av1_s73as_0021d158(s32 sz);
extern void av1_s73as_0021d2b8(void *p);
extern void av1_s73as_0037c040(u32 x);
extern void av1_s73as_002174f0(const char *fmt, ...);
extern void av1_s73as_00368d30(void *p);
extern void av1_s73as_00368b60(void *p);
extern void av1_s73as_0024dd30(void);
extern void av1_s73as_0036c018(s32 x);
extern void av1_s73as_0024da40(void);
extern void av1_s73as_003696e0(void *p, s32 a1);
extern void av1_s73as_00377ce8(void *p, u32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s73as_0038b6e0(s32 x);
extern s32 av1_s73as_0038b820(void *pkt, s32 ch);
extern s32 av1_s73as_0038b800(s32 id);
extern void av1_s73as_0035c078(s32 x);
extern void av1_s73as_0035e2e0(s32 x);
extern void av1_s73as_00361ae0(void *p);
extern void av1_s73as_0035da78(s32 x);
extern void av1_s73as_0037c640(void *p, void *a1, u32 a2);
extern void av1_s73as_00257de8(void *p);
extern void av1_s73as_0037c260(void *p, void *a1);
extern void av1_s73as_00396fe8(u32 a0, s32 a1, s32 a2, void *a3, s32 t0);
extern s32 av1_s73as_003688a8(const char *s);
extern void av1_s73as_0038131c(void *dst, const void *src);
extern void av1_s73as_003689f8(void *a0, void *a1, void *a2, void *a3, void *t0);
extern void av1_s73as_003685f0(void);
extern void av1_s73as_00368720(void);
extern void av1_s73as_00369d90(void *a0, void *a1, void *a2, void *a3, void *t0);
extern void av1_s73as_00369e40(void *a0, u32 a1);
extern void *av1_s73as_00378210(void *a0, void *a1);
extern void *av1_s73as_0037c660(void *a0, void *a1);
extern void *av1_s73as_0037c4b8(u8 *head, const u32 *key);
extern void av1_s73as_0037c388(void *a0, void *a1);
extern void av1_s73as_00396578(u32 a0, s32 a1, void *a2);

/* 0x0037a7b0 (56 B): flush/reset three kernel list heads */
void av1_s73as_0037a7b0(void)
{
    av1_s73as_003778e8(av1_s73as_00469860);
    av1_s73as_003778e8(av1_s73as_004698a0);
    av1_s73as_003778e8(av1_s73as_00469900);
}

/* 0x00385348 (72 B): strlwr in-place */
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

/* 0x00385540 (72 B): strupr in-place */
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

/* 0x00377db8 (68 B): free linked list via offset 0x28 */
void av1_s73as_00377db8(void *unused, u8 *p)
{
#if !defined(__mips__)
    u32 steps = 0U;
    (void)unused;
    while (p != NULL && steps < 4096U) {
        u8 *next = (u8 *)av1_s73as_ptr_read(p, 0x28);
        av1_s73as_0021d2b8(p);
        p = next;
        steps++;
    }
#else
    (void)unused;
    while (p != NULL) {
        u8 *next = *(u8 **)(p + 0x28);
        av1_s73as_0021d2b8(p);
        p = next;
    }
#endif
}

/* 0x00378160 (68 B): free linked list via offset 0x00 */
void av1_s73as_00378160(void *unused, u8 *p)
{
#if !defined(__mips__)
    u32 steps = 0U;
    (void)unused;
    while (p != NULL && steps < 4096U) {
        u8 *next = (u8 *)av1_s73as_ptr_read(p, 0);
        av1_s73as_0021d2b8(p);
        p = next;
        steps++;
    }
#else
    (void)unused;
    while (p != NULL) {
        u8 *next = *(u8 **)p;
        av1_s73as_0021d2b8(p);
        p = next;
    }
#endif
}

/* 0x00368b10 (80 B): alloc 16KB buffer and copy from scratchpad */
void *av1_s73as_00368b10(u8 *self)
{
#if !defined(__mips__)
    void *p;
    if (self == NULL) {
        return NULL;
    }
    p = av1_s73as_0021ca78(0x4000, 64, 0);
    av1_s73as_ptr32_write(self, 4, p);
    if (p == NULL) {
        return NULL;
    }
    return av1_s73as_00380c84(p, av1_s73as_scratch_dummy, 0x4000);
#else
    void *p = av1_s73as_0021ca78(0x4000, 64, 0);
    *(void **)(self + 4) = p;
    if (p != NULL) {
        return av1_s73as_00380c84(p, (void *)0x70000000U, 0x4000);
    }
    return NULL;
#endif
}

/* 0x00396578 (200 B): chunked DMA/VRAM transfer with pmaxw */
void av1_s73as_00396578(u32 a0, s32 a1, void *a2)
{
#if !defined(__mips__)
    s32 rem = a1;
    u8 *p = (u8 *)av1_s73as_ptr_read(av1_s73as_00440f30, 0x34);
    (void)a0;
    (void)a2;
    if (rem > 0) {
        s32 chunk = (rem > 2048) ? 2048 : rem;
        av1_s73as_00396fe8(a0, 64, chunk, a2, 2);
    }
    if (p != NULL) {
        av1_s73as_wr_s32_s295g0(p, 0x940, av1_s73as_rd_s32_s295g0(p, 0x940) + 1);
        av1_s73as_wr_s32_s295g0(p, 0x944, av1_s73as_rd_s32_s295g0(p, 0x944) + (a1 << 7));
    }
#else
    s32 rem = a1;
    u32 cur = a0;
    u8 *src = (u8 *)a2;
    if (rem > 0) {
        do {
            s32 n = (rem > 2048) ? 2048 : rem;
            av1_s73as_00396fe8(cur, 64, n, src, 2);
            rem -= n;
            src += (n << 7);
            cur += (u32)(n << 7) >> 8;
        } while (rem > 0);
    }
    if (*(u8 **)(av1_s73as_00440f30 + 0x34) != NULL) {
        u8 *p = *(u8 **)(av1_s73as_00440f30 + 0x34);
        *(s32 *)(p + 0x940) += 1;
        if (*(u8 **)(av1_s73as_00440f30 + 0x34) != NULL) {
            *(s32 *)(*(u8 **)(av1_s73as_00440f30 + 0x34) + 0x944) += (a1 << 7);
        }
    }
#endif
}

/* 0x00368ab8 (84 B): upload and free saved GS buffer */
void av1_s73as_00368ab8(u8 *self)
{
#if !defined(__mips__)
    void *p;
    if (self == NULL) {
        return;
    }
    p = av1_s73as_ptr_read(self, 8);
    if (p != NULL) {
        u32 base = av1_s73as_rd_u32_s295g0(av1_s73as_003e5700, 0x60) - 0x80U;
        s32 end = av1_s73as_rd_s32_s295g0(av1_s73as_003e5700, 0x68);
        av1_s73as_00396578(base, (end - (s32)base) << 1, p);
        av1_s73as_0021d098(av1_s73as_ptr_read(self, 8));
        av1_s73as_ptr32_write(self, 8, NULL);
    }
#else
    void *p = *(void **)(self + 8);
    if (p != NULL) {
        u32 base = *(u32 *)(av1_s73as_003e5700 + 0x60) - 0x80U;
        s32 end = *(s32 *)(av1_s73as_003e5700 + 0x68);
        av1_s73as_00396578(base, (end - (s32)base) << 1, p);
        av1_s73as_0021d098(*(void **)(self + 8));
        *(void **)(self + 8) = NULL;
    }
#endif
}

/* 0x00377808 (92 B): call handler over array of u32 entries */
void av1_s73as_00377808(u32 *arr, u32 cnt)
{
#if !defined(__mips__)
    u32 i;
    if (arr == NULL) {
        return;
    }
    for (i = 0U; i < cnt && i < 4096U; i++) {
        av1_s73as_0037c040(av1_s73as_rd_u32_s295g0(arr, (s32)(i * 4U)));
    }
#else
    u32 i;
    for (i = 0U; i < cnt; i++) {
        av1_s73as_0037c040(*arr++);
    }
#endif
}

/* 0x00377a48 (104 B): cross product of 2 vec3 */
void av1_s73as_00377a48(f32 *dst, const f32 *a, const f32 *b)
{
#if !defined(__mips__)
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    if (dst == NULL || a == NULL || b == NULL) {
        return;
    }
    ax = av1_s73as_rd_f32_s295g0(a, 0);
    ay = av1_s73as_rd_f32_s295g0(a, 4);
    az = av1_s73as_rd_f32_s295g0(a, 8);
    bx = av1_s73as_rd_f32_s295g0(b, 0);
    by = av1_s73as_rd_f32_s295g0(b, 4);
    bz = av1_s73as_rd_f32_s295g0(b, 8);
    av1_s73as_wr_f32_s295g0(dst, 0, ay * bz - by * az);
    av1_s73as_wr_f32_s295g0(dst, 4, bx * az - ax * bz);
    av1_s73as_wr_u32_s295g0(dst, 12, 0U);
    av1_s73as_wr_f32_s295g0(dst, 8, ax * by - bx * ay);
#else
    dst[0] = a[1] * b[2] - a[2] * b[1];
    dst[1] = a[2] * b[0] - a[0] * b[2];
    dst[2] = a[0] * b[1] - a[1] * b[0];
    ((u32 *)dst)[3] = 0U;
#endif
}

/* 0x00368988 (108 B): release graphics/display session */
void av1_s73as_00368988(u8 *self)
{
#if !defined(__mips__)
    void *p;
    if (self == NULL) {
        return;
    }
    av1_s73as_002174f0(av1_s73as_str_0041d060);
    p = av1_s73as_ptr_read(self, 0);
    if (p != NULL) {
        av1_s73as_00368d30(p);
        av1_s73as_ptr32_write(self, 0, NULL);
    }
    av1_s73as_00368b60(self);
    av1_s73as_0024dd30();
    av1_s73as_0036c018(0);
    av1_s73as_00368ab8(self);
    av1_s73as_0024da40();
#else
    av1_s73as_002174f0(av1_s73as_str_0041d060);
    if (*(void **)self != NULL) {
        av1_s73as_00368d30(*(void **)self);
        *(void **)self = NULL;
    }
    av1_s73as_00368b60(self);
    av1_s73as_0024dd30();
    av1_s73as_0036c018(0);
    av1_s73as_00368ab8(self);
    av1_s73as_0024da40();
#endif
}

/* 0x0037bd38 (112 B): reset buffer stream object */
void av1_s73as_0037bd38(u8 *self, void *a1)
{
#if !defined(__mips__)
    void *cur;
    void *lim;
    if (self == NULL) {
        return;
    }
    av1_s73as_ptr32_write(self, 0x24, av1_s73as_0041e178);
    cur = av1_s73as_ptr_read(self, 0x38);
    lim = av1_s73as_ptr_read(self, 0x3c);
    if ((uintptr_t)cur < (uintptr_t)lim) {
        av1_s73as_00257de8(cur);
    } else {
        av1_s73as_00257de8(NULL);
    }
    av1_s73as_wr_u32_s295g0(self, 0x2c, 0U);
    av1_s73as_0037c260(self, a1);
#else
    void *cur;
    void *lim;
    *(void **)(self + 0x24) = av1_s73as_0041e178;
    cur = *(void **)(self + 0x38);
    lim = *(void **)(self + 0x3c);
    av1_s73as_00257de8(((u32)cur < (u32)lim) ? cur : NULL);
    *(u32 *)(self + 0x2c) = 0U;
    av1_s73as_0037c260(self, a1);
#endif
}

/* 0x00369640 (120 B): wait timer tick while pumping idle callback */
s32 av1_s73as_00369640(void *self)
{
#if !defined(__mips__)
    (void)self;
    return 1;
#else
    u32 target = *(volatile u32 *)0x10000000U + av1_s73as_0042cff0_val;
    if (*(volatile u32 *)0x10000000U < target) {
        do {
            av1_s73as_003696e0(self, 0);
        } while (*(volatile u32 *)0x10000000U < target);
    }
    return 1;
#endif
}

/* 0x00377b80 (120 B): process chunks of size `step` across total 0x0c */
void av1_s73as_00377b80(u8 *self, u32 step)
{
#if !defined(__mips__)
    u32 cnt;
    u32 i;
    if (self == NULL || step == 0U) {
        return;
    }
    cnt = av1_s73as_rd_u32_s295g0(self, 0x0c) / step;
    for (i = 0U; i < cnt && i < 4096U; i++) {
        av1_s73as_00377ce8(self, step, 0, 0, 0);
    }
#else
    u32 cnt = *(u32 *)(self + 0x0c) / step;
    u32 i = 0U;
    if (cnt != 0U) {
        do {
            i++;
            av1_s73as_00377ce8(self, step, 0, 0, 0);
        } while (i < cnt);
    }
#endif
}

/* 0x00377bf8 (120 B): process `cnt` equal slices across total 0x0c */
void av1_s73as_00377bf8(u8 *self, u32 cnt)
{
#if !defined(__mips__)
    u32 step;
    u32 i;
    if (self == NULL || cnt == 0U) {
        return;
    }
    step = av1_s73as_rd_u32_s295g0(self, 0x0c) / cnt;
    for (i = 0U; i < cnt && i < 4096U; i++) {
        av1_s73as_00377ce8(self, step, 0, 0, 0);
    }
#else
    u32 step = *(u32 *)(self + 0x0c) / cnt;
    u32 i = 0U;
    if (cnt != 0U) {
        do {
            i++;
            av1_s73as_00377ce8(self, step, 0, 0, 0);
        } while (i < cnt);
    }
#endif
}

/* 0x00394920 (124 B): upload texture slot and invalidate cache entries */
void av1_s73as_00394920(u8 *self, s32 idx)
{
#if !defined(__mips__)
    u8 *tbl;
    u8 *e;
    void *data;
    if (self == NULL || idx < 0) {
        return;
    }
    tbl = (u8 *)av1_s73as_ptr_read(self, 0x48);
    if (tbl == NULL) {
        return;
    }
    e = tbl + idx * 36;
    data = av1_s73as_ptr_read(e, 0x0c);
    if (data != NULL) {
        u8 *p;
        u32 steps = 0U;
        av1_s73as_00396578(av1_s73as_rd_u32_s295g0(e, 0),
                           av1_s73as_rd_s32_s295g0(e, 4),
                           data);
        tbl = (u8 *)av1_s73as_ptr_read(self, 0x48);
        p = (tbl != NULL) ? (u8 *)av1_s73as_ptr_read(tbl, 0x18) : NULL;
        while (p != NULL && steps < 4096U) {
            u8 *sub = (u8 *)av1_s73as_ptr_read(p, 0x10);
            if (sub != NULL) {
                av1_s73as_wr_u32_s295g0(sub, 8, 0xffffU);
            }
            p = (u8 *)av1_s73as_ptr_read(p, 4);
            steps++;
        }
    }
#else
    u8 *tbl = *(u8 **)(self + 0x48);
    u8 *e = tbl + idx * 36;
    if (*(void **)(e + 0x0c) != NULL) {
        u8 *p;
        av1_s73as_00396578(*(u32 *)e, *(s32 *)(e + 4), *(void **)(e + 0x0c));
        p = *(u8 **)(*(u8 **)(self + 0x48) + 0x18);
        if (p != NULL) {
            do {
                *(u32 *)(*(u8 **)(p + 0x10) + 8) = 0xffffU;
                p = *(u8 **)(p + 4);
            } while (p != NULL);
        }
    }
#endif
}

/* 0x0036a260 (128 B): synchronous SIF DMA transfer */
s32 av1_s73as_0036a260(void *dst, void *src, s32 len)
{
#if !defined(__mips__)
    if (len <= 0) {
        return 0;
    }
    (void)dst;
    (void)src;
    av1_s73as_0038b6e0(0);
    return len;
#else
    u32 pkt[4];
    s32 id;
    if (len <= 0) {
        return 0;
    }
    pkt[0] = (u32)src;
    pkt[1] = (u32)dst;
    pkt[2] = (u32)len;
    pkt[3] = 0U;
    av1_s73as_0038b6e0(0);
    id = av1_s73as_0038b820(pkt, 1);
    do {
    } while (av1_s73as_0038b800(id) >= 0);
    return len;
#endif
}

/* 0x00369a00 (136 B): shutdown audio/IOP handles */
s32 av1_s73as_00369a00(void)
{
#if !defined(__mips__)
    s32 h1 = av1_s73as_rd_s32_s295g0(av1_s73as_00456840, 4);
    s32 h0;
    void *p;
    if (h1 >= 0) {
        av1_s73as_0035c078(h1);
        av1_s73as_wr_s32_s295g0(av1_s73as_00456840, 4, -1);
    }
    h0 = av1_s73as_rd_s32_s295g0(av1_s73as_00456840, 0);
    if (h0 >= 0) {
        av1_s73as_0035e2e0(h0);
        av1_s73as_wr_s32_s295g0(av1_s73as_00456840, 0, -1);
    }
    p = av1_s73as_ptr_read(av1_s73as_00456840, 8);
    if (p != NULL) {
        av1_s73as_00361ae0(p);
        av1_s73as_ptr32_write(av1_s73as_00456840, 8, NULL);
    }
    av1_s73as_0035da78(0);
    return 1;
#else
    s32 *arr = (s32 *)av1_s73as_00456840;
    s32 h = arr[1];
    if (h >= 0) {
        av1_s73as_0035c078(h);
        arr[1] = -1;
    }
    h = arr[0];
    if (h >= 0) {
        av1_s73as_0035e2e0(h);
        arr[0] = -1;
    }
    if (*(void **)(arr + 2) != NULL) {
        av1_s73as_00361ae0(*(void **)(arr + 2));
        *(void **)(arr + 2) = NULL;
    }
    av1_s73as_0035da78(0);
    return 1;
#endif
}

/* 0x0037c680 (164 B): construct chunk stream adapter */
void *av1_s73as_0037c680(void *a0, u32 sz)
{
#if !defined(__mips__)
    u8 *obj;
    if (sz <= 256U) {
        obj = (u8 *)av1_s73as_0021d158(16);
        av1_s73as_0037c640(obj, a0, sz);
        if (obj != NULL) {
            av1_s73as_ptr32_write(obj, 8, av1_s73as_0041e1d8);
            av1_s73as_wr_u32_s295g0(obj, 0x0c, (sz + 1U) >> 1);
        }
        return obj;
    } else {
        obj = (u8 *)av1_s73as_0021d158(12);
        av1_s73as_0037c640(obj, a0, sz);
        if (obj != NULL) {
            av1_s73as_ptr32_write(obj, 8, av1_s73as_0041e1c0);
        }
        return obj;
    }
#else
    u8 *obj;
    if (sz >= 257U) {
        obj = (u8 *)av1_s73as_0021d158(12);
        av1_s73as_0037c640(obj, a0, sz);
        *(void **)(obj + 8) = av1_s73as_0041e1c0;
        return obj;
    } else {
        obj = (u8 *)av1_s73as_0021d158(16);
        av1_s73as_0037c640(obj, a0, sz);
        *(void **)(obj + 8) = av1_s73as_0041e1d8;
        *(u32 *)(obj + 0x0c) = (sz + 1U) >> 1;
        return obj;
    }
#endif
}

/* 0x00378008 (184 B): add observer entry to nested list */
void av1_s73as_00378008(u8 *head, void *a1, void *a2, s32 a3)
{
#if !defined(__mips__)
    u8 *node;
    u8 *item;
    if (head == NULL) {
        return;
    }
    node = (u8 *)av1_s73as_00378210(head, a2);
    if (node == NULL) {
        node = (u8 *)av1_s73as_0021d158(12);
        if (node != NULL) {
            av1_s73as_wr_s32_s295g0(node, 0, a3);
            av1_s73as_ptr32_write(node, 4, a2);
            av1_s73as_ptr32_write(node, 8, NULL);
        }
        item = (u8 *)av1_s73as_0021d158(8);
        if (item != NULL) {
            av1_s73as_ptr32_write(item, 0, av1_s73as_ptr_read(head, 4));
            av1_s73as_ptr32_write(head, 4, item);
            av1_s73as_ptr32_write(item, 4, node);
        }
    } else if (a3 != 0) {
        av1_s73as_wr_s32_s295g0(node, 0, 1);
    }
    item = (u8 *)av1_s73as_0021d158(8);
    if (item != NULL && node != NULL) {
        av1_s73as_ptr32_write(item, 4, a1);
        av1_s73as_ptr32_write(item, 0, av1_s73as_ptr_read(node, 8));
        av1_s73as_ptr32_write(node, 8, item);
    }
#else
    u8 *node = (u8 *)av1_s73as_00378210(head, a2);
    u8 *item;
    if (node == NULL) {
        node = (u8 *)av1_s73as_0021d158(12);
        *(s32 *)node = a3;
        *(void **)(node + 4) = a2;
        *(void **)(node + 8) = NULL;
        item = (u8 *)av1_s73as_0021d158(8);
        *(void **)item = *(void **)(head + 4);
        *(void **)(head + 4) = item;
        *(void **)(item + 4) = node;
    } else if (a3 != 0) {
        *(s32 *)node = 1;
    }
    item = (u8 *)av1_s73as_0021d158(8);
    *(void **)(item + 4) = a1;
    *(void **)item = *(void **)(node + 8);
    *(void **)(node + 8) = item;
#endif
}

/* 0x0037c2d0 (184 B): allocate and register resource record */
u8 *av1_s73as_0037c2d0(u8 *head, void *k0, void *k1)
{
#if !defined(__mips__)
    u8 *rec;
    u8 *found;
    if (head == NULL) {
        return NULL;
    }
    rec = (u8 *)av1_s73as_0021d158(24);
    if (rec != NULL) {
        av1_s73as_ptr32_write(rec, 0, k0);
        av1_s73as_ptr32_write(rec, 4, k1);
        av1_s73as_wr_u32_s295g0(rec, 0x0c, 0U);
        av1_s73as_ptr32_write(rec, 0x10, rec);
        av1_s73as_wr_u32_s295g0(rec, 0x14, 0U);
        av1_s73as_ptr32_write(rec, 8, av1_s73as_0037c660(k0, k1));
    }
    found = (u8 *)av1_s73as_0037c4b8(head, (const u32 *)rec);
    if (found != NULL) {
        if (rec != NULL) {
            av1_s73as_0021d2b8(av1_s73as_ptr_read(rec, 8));
            av1_s73as_0021d2b8(rec);
        }
        rec = found;
    } else {
        av1_s73as_0037c388(head, rec);
    }
    return rec;
#else
    u8 *rec = (u8 *)av1_s73as_0021d158(24);
    u8 *found;
    *(void **)rec = k0;
    *(void **)(rec + 4) = k1;
    *(u32 *)(rec + 0x0c) = 0U;
    *(void **)(rec + 0x10) = rec;
    *(u32 *)(rec + 0x14) = 0U;
    *(void **)(rec + 8) = av1_s73as_0037c660(k0, k1);
    found = (u8 *)av1_s73as_0037c4b8(head, (const u32 *)rec);
    if (found != NULL) {
        if (rec != NULL) {
            av1_s73as_0021d2b8(*(void **)(rec + 8));
            av1_s73as_0021d2b8(rec);
        }
        rec = found;
    } else {
        av1_s73as_0037c388(head, rec);
    }
    return rec;
#endif
}

/* 0x003682b8 (192 B): enqueue named item to doubly-linked list */
s32 av1_s73as_003682b8(u8 *self, const char *name, s32 flag)
{
#if !defined(__mips__)
    u8 *node;
    u8 *tail;
    if (self == NULL || name == NULL || !av1_s73as_003688a8(name)) {
        return 0;
    }
    node = (u8 *)av1_s73as_0021d158(140);
    if (node == NULL) {
        return 0;
    }
    av1_s73as_0038131c(node, name);
    av1_s73as_wr_u8_s295g0(node, 0x80, (u8)flag);
    tail = (u8 *)av1_s73as_ptr_read(self, 4);
    if (tail == NULL) {
        av1_s73as_ptr32_write(self, 8, node);
        av1_s73as_ptr32_write(self, 4, node);
        av1_s73as_ptr32_write(node, 0x84, NULL);
        av1_s73as_ptr32_write(node, 0x88, NULL);
    } else {
        u8 *prev = (u8 *)av1_s73as_ptr_read(self, 8);
        av1_s73as_ptr32_write(node, 0x88, NULL);
        av1_s73as_ptr32_write(node, 0x84, prev);
        if (prev != NULL) {
            av1_s73as_ptr32_write(prev, 0x88, node);
        }
        av1_s73as_ptr32_write(self, 8, node);
    }
    av1_s73as_wr_s32_s295g0(self, 0x10, av1_s73as_rd_s32_s295g0(self, 0x10) + 1);
    return 1;
#else
    u8 *node;
    u8 *list;
    if (!av1_s73as_003688a8(name)) {
        return 0;
    }
    node = (u8 *)av1_s73as_0021d158(140);
    if (node == NULL) {
        return 0;
    }
    av1_s73as_0038131c(node, name);
    list = self + 4;
    *(u8 *)(node + 0x80) = flag;
    if (*(void **)(self + 4) == NULL) {
        *(void **)(list + 4) = node;
        *(void **)(self + 4) = node;
        *(void **)(node + 0x84) = NULL;
        *(void **)(node + 0x88) = NULL;
    } else {
        *(void **)(node + 0x88) = NULL;
        *(void **)(node + 0x84) = *(void **)(list + 4);
        *(void **)(*(u8 **)(list + 4) + 0x88) = node;
        *(void **)(list + 4) = node;
    }
    *(s32 *)(list + 0x0c) += 1;
    return 1;
#endif
}

/* 0x00369448 (212 B): read block from ring FIFO */
s32 av1_s73as_00369448(void *unused, u8 *fifo)
{
#if !defined(__mips__)
    u8 *p0 = NULL;
    s32 l0 = 0;
    u8 *p1 = NULL;
    s32 l1 = 0;
    s32 sz;
    s32 rd;
    s32 nsz;
    s32 rem;
    (void)unused;
    if (fifo == NULL) {
        return 0;
    }
    av1_s73as_00369d90(av1_s73as_0044e7c0, &p0, &l0, &p1, &l1);
    sz = av1_s73as_rd_s32_s295g0(fifo, 0x0c);
    rd = av1_s73as_rd_s32_s295g0(fifo, 8);
    nsz = sz - 4;
    av1_s73as_wr_s32_s295g0(fifo, 0x0c, nsz);
    av1_s73as_wr_s32_s295g0(fifo, 8, rd + 4);
    if ((u32)(l0 + l1) < (u32)nsz) {
        return 0;
    }
    rem = nsz - l0;
    if (rem > 0) {
        if (p0 != NULL) { memcpy(p0, fifo + rd + 4, (size_t)(nsz - rem)); }
        if (p1 != NULL) { memcpy(p1, fifo + rd + 4 + nsz - rem, (size_t)rem); }
    } else if (p0 != NULL) {
        memcpy(p0, fifo + rd + 4, (size_t)nsz);
    }
    av1_s73as_00369e40(av1_s73as_0044e7c0, (u32)av1_s73as_rd_s32_s295g0(fifo, 0x0c));
    return 1;
#else
    void *p0;
    u32 l0;
    void *p1;
    u32 l1;
    u32 nsz;
    s32 rem;
    (void)unused;
    av1_s73as_00369d90(av1_s73as_0044e7c0, &p0, &l0, &p1, &l1);
    nsz = *(u32 *)(fifo + 0x0c) - 4U;
    *(u32 *)(fifo + 0x0c) = nsz;
    *(u32 *)(fifo + 8) += 4U;
    if (l0 + l1 < nsz) {
        return 0;
    }
    rem = (s32)(nsz - l0);
    if (rem > 0) {
        av1_s73as_00380c84(p0, NULL, (s32)(nsz - (u32)rem));
        av1_s73as_00380c84(p1, (void *)(*(u32 *)(fifo + 8) + *(u32 *)(fifo + 0x0c) - (u32)rem), rem);
    } else {
        av1_s73as_00380c84(p0, NULL, (s32)nsz);
    }
    av1_s73as_00369e40(av1_s73as_0044e7c0, *(u32 *)(fifo + 0x0c));
    return 1;
#endif
}

/* 0x00368378 (216 B): dequeue front item and invoke callback variant A */
s32 av1_s73as_00368378(u8 *self, void *ctx)
{
#if !defined(__mips__)
    u8 *node;
    u8 *next;
    u8 *prev;
    if (self == NULL || av1_s73as_ptr_read(self, 0) == NULL) {
        return 0;
    }
    node = (u8 *)av1_s73as_ptr_read(self, 4);
    if (node == NULL) {
        return 0;
    }
    next = (u8 *)av1_s73as_ptr_read(node, 0x88);
    av1_s73as_ptr32_write(self, 4, next);
    if (av1_s73as_ptr_read(self, 8) == node) {
        av1_s73as_ptr32_write(self, 8, av1_s73as_ptr_read(node, 0x84));
    } else if (next != NULL) {
        av1_s73as_ptr32_write(next, 0x84, av1_s73as_ptr_read(node, 0x84));
    }
    prev = NULL;
    av1_s73as_ptr32_write(node, 0x84, prev);
    av1_s73as_ptr32_write(node, 0x88, prev);
    av1_s73as_wr_s32_s295g0(self, 0x10, av1_s73as_rd_s32_s295g0(self, 0x10) - 1);
    if (av1_s73as_rd_u8_s295g0(node, 0x80) != 0U) {
        av1_s73as_003689f8(av1_s73as_ptr_read(self, 0), node, ctx, (void *)(uintptr_t)av1_s73as_003685f0, self);
    } else {
        av1_s73as_003689f8(av1_s73as_ptr_read(self, 0), node, ctx, NULL, NULL);
    }
    av1_s73as_0021d2b8(node);
    return av1_s73as_ptr_read(self, 4) != NULL;
#else
    u8 *list;
    u8 *node;
    if (*(void **)self == NULL) {
        return 0;
    }
    node = *(u8 **)(self + 4);
    if (node == NULL) {
        return 0;
    }
    list = self + 4;
    *(void **)(self + 4) = *(void **)(node + 0x88);
    if (*(u8 **)(list + 4) == node) {
        *(void **)(list + 4) = *(void **)(node + 0x84);
    } else {
        *(void **)(*(u8 **)(node + 0x88) + 0x84) = *(void **)(node + 0x84);
    }
    *(void **)(node + 0x84) = NULL;
    *(void **)(node + 0x88) = NULL;
    *(s32 *)(list + 0x0c) -= 1;
    if (*(u8 *)(node + 0x80) != 0U) {
        av1_s73as_003689f8(*(void **)self, node, ctx, (void *)av1_s73as_003685f0, self);
    } else {
        av1_s73as_003689f8(*(void **)self, node, ctx, NULL, NULL);
    }
    av1_s73as_0021d2b8(node);
    return *(void **)(self + 4) != NULL;
#endif
}

/* 0x00368450 (216 B): dequeue front item and invoke callback variant B */
s32 av1_s73as_00368450(u8 *self, void *ctx)
{
#if !defined(__mips__)
    u8 *node;
    u8 *next;
    if (self == NULL || av1_s73as_ptr_read(self, 0) == NULL) {
        return 0;
    }
    node = (u8 *)av1_s73as_ptr_read(self, 4);
    if (node == NULL) {
        return 0;
    }
    next = (u8 *)av1_s73as_ptr_read(node, 0x88);
    av1_s73as_ptr32_write(self, 4, next);
    if (av1_s73as_ptr_read(self, 8) == node) {
        av1_s73as_ptr32_write(self, 8, av1_s73as_ptr_read(node, 0x84));
    } else if (next != NULL) {
        av1_s73as_ptr32_write(next, 0x84, av1_s73as_ptr_read(node, 0x84));
    }
    av1_s73as_ptr32_write(node, 0x84, NULL);
    av1_s73as_ptr32_write(node, 0x88, NULL);
    av1_s73as_wr_s32_s295g0(self, 0x10, av1_s73as_rd_s32_s295g0(self, 0x10) - 1);
    if (av1_s73as_rd_u8_s295g0(node, 0x80) != 0U) {
        av1_s73as_003689f8(av1_s73as_ptr_read(self, 0), node, ctx, (void *)(uintptr_t)av1_s73as_00368720, self);
    } else {
        av1_s73as_003689f8(av1_s73as_ptr_read(self, 0), node, ctx, NULL, NULL);
    }
    av1_s73as_0021d2b8(node);
    return av1_s73as_ptr_read(self, 4) != NULL;
#else
    u8 *list;
    u8 *node;
    if (*(void **)self == NULL) {
        return 0;
    }
    node = *(u8 **)(self + 4);
    if (node == NULL) {
        return 0;
    }
    list = self + 4;
    *(void **)(self + 4) = *(void **)(node + 0x88);
    if (*(u8 **)(list + 4) == node) {
        *(void **)(list + 4) = *(void **)(node + 0x84);
    } else {
        *(void **)(*(u8 **)(node + 0x88) + 0x84) = *(void **)(node + 0x84);
    }
    *(void **)(node + 0x84) = NULL;
    *(void **)(node + 0x88) = NULL;
    *(s32 *)(list + 0x0c) -= 1;
    if (*(u8 *)(node + 0x80) != 0U) {
        av1_s73as_003689f8(*(void **)self, node, ctx, (void *)av1_s73as_00368720, self);
    } else {
        av1_s73as_003689f8(*(void **)self, node, ctx, NULL, NULL);
    }
    av1_s73as_0021d2b8(node);
    return *(void **)(self + 4) != NULL;
#endif
}
