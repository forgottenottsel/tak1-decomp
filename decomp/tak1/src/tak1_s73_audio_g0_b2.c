#include "ps2_types.h"

#if !defined(__mips__)
#include <math.h>
#include <stdint.h>
#include <string.h>

void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);

#define AV1_S73AS_B2_OFF(b, o) (((b) != NULL) ? ((u8 *)(b) + (o)) : NULL)

typedef struct {
    u64 lo;
    u64 hi;
} Av1S73AsU128;

static inline f32 av1_s73as_b2_fmax(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s73as_b2_fmin(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 av1_s73as_b2_fabs(f32 a) { return (a < 0.0f) ? -a : a; }
static inline f32 av1_s73as_b2_sqrtf(f32 a) { return sqrtf(a); }
static inline s32 av1_s73as_b2_pmaxw(s32 a, s32 b) { return (a > b) ? a : b; }
static inline s32 av1_s73as_b2_pminw(s32 a, s32 b) { return (a < b) ? a : b; }

static inline u8 av1_s73as_b2_rd_u8(const void *b, s32 o) {
    u8 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline s16 av1_s73as_b2_rd_s16(const void *b, s32 o) {
    s16 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_b2_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_b2_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline f32 av1_s73as_b2_rd_f32(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_b2_wr_u8(void *b, s32 o, u8 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_b2_wr_s32(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_b2_wr_u32(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_b2_wr_f32(void *b, s32 o, f32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_b2_wr_u128_zero(void *b, s32 o) {
    Av1S73AsU128 z;
    z.lo = 0ULL;
    z.hi = 0ULL;
    if (b != NULL) { memcpy((u8 *)b + o, &z, sizeof(z)); }
}
#else
typedef unsigned int Av1S73AsU128 __attribute__((mode(TI)));

static __inline__ f32 av1_s73as_b2_fmax(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_b2_fmin(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_b2_fabs(f32 a) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(a));
    return res;
}
static __inline__ f32 av1_s73as_b2_sqrtf(f32 a) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(a));
    return res;
}
static __inline__ s32 av1_s73as_b2_pmaxw(s32 a, s32 b) {
    s32 res;
    __asm__("pmaxw %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}
static __inline__ s32 av1_s73as_b2_pminw(s32 a, s32 b) {
    s32 res;
    __asm__("pminw %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Audio Unit B2 (-G0):
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common -mno-check-zero-division -snas
 */

typedef struct Av1S73AsB2Vec {
    void **arr;
    s32 cnt;
    s32 cap;
    u8 owns;
} Av1S73AsB2Vec;

#if defined(__mips__)
static __inline__ void **av1_s73as_b2_vec_at(Av1S73AsB2Vec *v, s32 idx) {
    if (idx < 0) {
        idx = v->cnt - 1;
    } else if (idx >= v->cnt) {
        return NULL;
    }
    return &v->arr[idx];
}
#endif

extern const u8 av1_s73as_ro_00419e78[16];
extern const u8 av1_s73as_ro_00419eb8[16];
extern const u8 av1_s73as_ro_00419ef0[16];
extern const u8 av1_s73as_ro_0041a060[16];
extern const u8 av1_s73as_ro_0041a250[16];
extern const u8 av1_s73as_ro_0041c6b0[16];
extern const u8 av1_s73as_ro_0041c6d8[16];
extern const u8 av1_s73as_ro_0041ce20[16];
extern const u8 av1_s73as_ro_0041ce50[16];
extern const u8 av1_s73as_0040f118[16];
extern const u8 av1_s73as_00408e68[16];
extern const char av1_s73as_str_0042b9e8[];

extern void *av1_s73as_00350b38(void *self);
extern s32 av1_s73as_00353fc8(void *a0, void *a1);
extern f32 av1_s73as_00362d68(void *p);
extern s32 av1_s73as_003811d0(const void *a, const void *b);
extern s32 av1_s73as_0034c6d8(void *self, void *a1);
extern void *av1_s73as_0034c868(void *self, void *entry);
extern s32 av1_s73as_0034c7a0(void *self, void *a1);
extern void av1_s73as_00362ca0(void *a0, void *a1);
extern void av1_s73as_00362bd0(void *a0);
extern s32 av1_s73as_00362d08(void *a0, void *a1);
extern void *av1_s73as_00362b08(void *self);
extern void av1_s73as_00362738(void *self, f32 f);
extern f32 av1_s73as_00362d48(void *a0);
extern void av1_s73as_0022fd38(void *p);
extern void av1_s73as_0034fcf8(void *p, s32 mode);
extern void av1_s73as_0021d348(void *p);
extern void av1_s73as_0034ecc8(void *p);
extern void av1_s73as_0021d2b8(void *p);
extern void *av1_s73as_003543e0(void *a0, void *a1);
extern s32 av1_s73as_003536e0(void *p);
extern s32 av1_s73as_003535e0(void *p);
extern void *av1_s73as_00354400(void *a0, void *a1, void *a2);
extern s32 av1_s73as_00331600(void);
extern f32 av1_s73as_00353838(void *p);
extern u32 av1_s73as_00353770(void *p);
extern void *av1_s73as_0021d208(u32 size);
extern void *av1_s73as_0021d158(u32 size);
extern f32 av1_s73as_00362d60(void *p);
extern void av1_s73as_0034e2e0(void *p, s32 flag);
extern void av1_s73as_003541c8(void *p);
extern void av1_s73as_003534d8(void *p);
extern void *av1_s73as_003534d0(void *p);
extern void *av1_s73as_00350020(void *p);
extern f32 av1_s73as_0034fec0(void *p);
extern f32 av1_s73as_0034fec8(void *p);
extern s32 av1_s73as_003538e8(void *p);
extern void av1_s73as_003556f0(void *p);
extern void av1_s73as_00354520(void *a0, void *a1);
extern s32 av1_s73as_00353a88(void *p);
extern void av1_s73as_00353618(void *a0, s32 a1);
extern void av1_s73as_00358aa8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s73as_0033a8e8(void *a0, void *a1);
extern void av1_s73as_0034ffa0(void *p);
extern void av1_s73as_00362248(void *p);
extern void av1_s73as_003522c0(void *a0, void *a1);
extern void av1_s73as_00354210(void *p);
extern void av1_s73as_0034ca70(void *a0, void *a1, void *a2);
extern void *av1_s73as_0021ab18(void *a0, void *a1, void *a2);
extern void av1_s73as_002aceb0(void);
extern s32 av1_s73as_0021b170(void *a0, s32 a1, s32 a2, s32 a3, void *t0);
extern void av1_s73as_0021b238(void *a0, s32 a1);
extern s32 av1_s73as_0028c1f8(void *a0, u32 a1, u32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s73as_0028d5c0(s32 a0, const char *a1, s32 a2, s32 a3);
extern s32 av1_s73as_00381438(const char *s);
extern void *av1_s73as_0034c238(void *p, s32 idx);
extern void av1_s73as_0034fc18(void *p);
extern s32 av1_s73as_0034c228(void *p);
extern void av1_s73as_0034fc60(void *p);

void av1_s73as_00362918(void *self, void *a1, f32 f);
void av1_s73as_00354110(u8 *self, u8 *node);

#if !defined(__mips__)
typedef struct Av1S73AsB2Node {
    u8 pad[0x34];
} Av1S73AsB2Node;
#endif

/* 0x003508a0 (148 B) */
s32 av1_s73as_003508a0(u8 *self) {
    void *s2;
    if (self == NULL) {
        return 0;
    }
    s2 = av1_s73as_00350b38(self);
    if (s2 == NULL) {
        return 0;
    }
#if defined(__mips__)
    if (av1_s73as_00353fc8(*(void **)(self + 0x24), s2) == 0) {
        return 0;
    }
    {
        u8 *a1 = *(u8 **)(self + 0x20);
        u8 *vt = *(u8 **)(a1 + 0x20);
        u8 *s0 = *(u8 **)((u8 *)s2 + 0x50) + 0x28;
        u8 *s1 = (u8 *)s2 + *(s16 *)(*(u8 **)((u8 *)s2 + 0x50) + 0x28);
        typedef s32 (*Fn1)(void *);
        typedef void (*Fn2)(void *, s32);
        s32 res = ((Fn1)(*(void **)(vt + 0x4c)))(a1 + *(s16 *)(vt + 0x48));
        ((Fn2)(*(void **)(s0 + 0x04)))(s1, res);
    }
#else
    if (av1_s73as_00353fc8(av1_s73as_ptr32_read(self, 0x24), s2) == 0) {
        return 0;
    }
    (void)av1_s73as_ptr32_read(self, 0x20);
#endif
    return 1;
}

/* 0x00356130 (148 B) */
void av1_s73as_00356130(s32 *out_l, s32 *out_r, f32 vol, f32 pan) {
    f32 h = pan * 0.5f;
    f32 v = av1_s73as_b2_fmin(av1_s73as_b2_fmax(vol, 0.0f), 1.0f);
    f32 l = av1_s73as_b2_sqrtf(0.5f - h) * v * 16383.0f;
    f32 r = av1_s73as_b2_sqrtf(h + 0.5f) * v * 16383.0f;
    s32 li = av1_s73as_b2_pminw(av1_s73as_b2_pmaxw((s32)l, 0), 16383);
    s32 ri = av1_s73as_b2_pminw(av1_s73as_b2_pmaxw((s32)r, 0), 16383);
    if (out_l != NULL) {
        *out_l = li;
    }
    if (out_r != NULL) {
        *out_r = ri;
    }
}

/* 0x003629c8 (148 B) */
void av1_s73as_003629c8(u8 *self, u32 ms) {
    f32 sec;
    if (self == NULL) {
        return;
    }
    sec = (f32)ms * 0.001f;
#if defined(__mips__)
    {
        u8 *sub = self + 0x24;
        u8 *vt = *(u8 **)(sub + 0x08);
        typedef void (*Fn)(void *, f32);
        ((Fn)(*(void **)(vt + 0x14)))(sub + *(s16 *)(vt + 0x10), sec);
        *(f32 *)(self + 0x20) = av1_s73as_00362d68(self + 0x38);
        *(s32 *)(self + 0x0c) = 3;
    }
#else
    (void)sec;
    av1_s73as_b2_wr_f32(self, 0x20, av1_s73as_00362d68(self + 0x38));
    av1_s73as_b2_wr_s32(self, 0x0c, 3);
#endif
}

/* 0x00362c08 (148 B) */
s32 av1_s73as_00362c08(const u8 *a, const u8 *b) {
    if (a == NULL || b == NULL) {
        return (a != b) ? 1 : 0;
    }
    if (av1_s73as_003811d0(a, b) != 0) {
        return 1;
    }
#if defined(__mips__)
    if (*(const u8 *)(a + 0x20) != *(const u8 *)(b + 0x20)) {
        return 1;
    }
    if (*(const f32 *)(a + 0x24) != *(const f32 *)(b + 0x24)) {
        return 1;
    }
    if (*(const s32 *)(a + 0x28) != *(const s32 *)(b + 0x28)) {
        return 1;
    }
    if (*(const s32 *)(a + 0x2c) != *(const s32 *)(b + 0x2c)) {
        return 1;
    }
#else
    if (av1_s73as_b2_rd_u8(a, 0x20) != av1_s73as_b2_rd_u8(b, 0x20)) {
        return 1;
    }
    if (av1_s73as_b2_rd_f32(a, 0x24) != av1_s73as_b2_rd_f32(b, 0x24)) {
        return 1;
    }
    if (av1_s73as_b2_rd_s32(a, 0x28) != av1_s73as_b2_rd_s32(b, 0x28)) {
        return 1;
    }
    if (av1_s73as_b2_rd_s32(a, 0x2c) != av1_s73as_b2_rd_s32(b, 0x2c)) {
        return 1;
    }
#endif
    return 0;
}

/* 0x0034c9d0 (156 B) */
void *av1_s73as_0034c9d0(u8 *self, void *a1) {
    u8 *m08;
    s32 idx;
    if (self == NULL) {
        return NULL;
    }
#if defined(__mips__)
    m08 = *(u8 **)(self + 0x08);
    if (m08 == NULL) {
        return NULL;
    }
    idx = av1_s73as_0034c6d8(self, a1);
    if (idx >= 0) {
        return av1_s73as_0034c868(self, *(u8 **)(m08 + 0x1c) + idx * 20);
    }
    idx = av1_s73as_0034c7a0(self, a1);
    if (idx < 0) {
        return NULL;
    }
    return *(u8 **)(m08 + 0x18) + idx * 20;
#else
    m08 = (u8 *)av1_s73as_ptr32_read(self, 0x08);
    if (m08 == NULL) {
        return NULL;
    }
    idx = av1_s73as_0034c6d8(self, a1);
    if (idx >= 0) {
        return av1_s73as_0034c868(self, AV1_S73AS_B2_OFF(av1_s73as_ptr32_read(m08, 0x1c), idx * 20));
    }
    idx = av1_s73as_0034c7a0(self, a1);
    if (idx < 0) {
        return NULL;
    }
    return AV1_S73AS_B2_OFF(av1_s73as_ptr32_read(m08, 0x18), idx * 20);
#endif
}

/* 0x00362a60 (168 B) */
void av1_s73as_00362a60(u8 *self, void *a1) {
    u8 *s2;
    u8 *s0;
    if (self == NULL) {
        return;
    }
    s2 = self + 0x38;
    s0 = self + 0x70;
    av1_s73as_00362ca0(s2, s0);
    av1_s73as_00362bd0(s0);
    if (av1_s73as_00362d08(s2, a1) != 0) {
        void *r = av1_s73as_00362b08(self);
#if defined(__mips__)
        *(void **)(self + 0xa8) = r;
        *(s32 *)(self + 0x0c) = 2;
#else
        av1_s73as_ptr32_write(self, 0xa8, r);
        av1_s73as_b2_wr_s32(self, 0x0c, 2);
#endif
    } else {
        av1_s73as_00362738(self, 0.0f);
        av1_s73as_00362918(self, a1, av1_s73as_00362d48(s2));
#if defined(__mips__)
        *(void **)(self + 0xa8) = NULL;
#else
        av1_s73as_ptr32_write(self, 0xa8, NULL);
#endif
    }
}

/* 0x00364fb0 (168 B) */
void av1_s73as_00364fb0(u8 *a0, const f32 *a1) {
    OPENTAK_ALIGNED(8) u8 sp[96];
    if (a0 == NULL || a1 == NULL) {
        return;
    }
#if defined(__mips__)
    {
        f32 f0 = a1[0];
        f32 f1 = a1[1];
        f32 f2 = a1[2];
        f32 f3 = a1[3];
        *(s32 *)(sp + 0x00) = 3;
        *(f32 *)(sp + 0x04) = f0;
        *(f32 *)(sp + 0x08) = -10000.0f;
        *(f32 *)(sp + 0x0c) = f1;
        *(f32 *)(sp + 0x10) = f2;
        *(f32 *)(sp + 0x14) = 10000.0f;
        *(f32 *)(sp + 0x18) = f3;
        *(const void **)(sp + 0x30) = av1_s73as_0040f118;
        *(s32 *)(sp + 0x40) = 6;
        *(u8 **)(sp + 0x54) = a0 + 8;
        *(u32 *)(sp + 0x20) = 0U;
        *(u8 **)(sp + 0x50) = sp;
        *(u32 *)(sp + 0x58) = 0U;
        av1_s73as_0022fd38(sp + 0x20);
        *(const void **)(sp + 0x30) = av1_s73as_00408e68;
    }
#else
    av1_s73as_b2_wr_s32(sp, 0x00, 3);
    av1_s73as_b2_wr_f32(sp, 0x04, av1_s73as_b2_rd_f32(a1, 0x00));
    av1_s73as_b2_wr_f32(sp, 0x08, -10000.0f);
    av1_s73as_b2_wr_f32(sp, 0x0c, av1_s73as_b2_rd_f32(a1, 0x04));
    av1_s73as_b2_wr_f32(sp, 0x10, av1_s73as_b2_rd_f32(a1, 0x08));
    av1_s73as_b2_wr_f32(sp, 0x14, 10000.0f);
    av1_s73as_b2_wr_f32(sp, 0x18, av1_s73as_b2_rd_f32(a1, 0x0c));
    av1_s73as_ptr32_write(sp, 0x30, av1_s73as_0040f118);
    av1_s73as_b2_wr_s32(sp, 0x40, 6);
    av1_s73as_ptr32_write(sp, 0x54, a0 + 8);
    av1_s73as_b2_wr_u32(sp, 0x20, 0U);
    av1_s73as_ptr32_write(sp, 0x50, sp);
    av1_s73as_b2_wr_u32(sp, 0x58, 0U);
    av1_s73as_0022fd38(sp + 0x20);
    av1_s73as_ptr32_write(sp, 0x30, av1_s73as_00408e68);
#endif
}

/* 0x0034cb28 (172 B) */
void av1_s73as_0034cb28(u8 *self) {
    u8 *m08;
    s32 i;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    m08 = *(u8 **)(self + 0x08);
    if (m08 == NULL) {
        return;
    }
    for (i = 0; i < *(s32 *)(m08 + 0x08); i++) {
        u8 *arr = *(u8 **)(m08 + 0x14);
        void *p = *(void **)(arr + (i << 4) + 0x0c);
        if (p != NULL) {
            av1_s73as_0034fcf8(p, 3);
            arr = *(u8 **)(*(u8 **)(self + 0x08) + 0x14);
            *(void **)(arr + (i << 4) + 0x0c) = NULL;
        }
    }
    m08 = *(u8 **)(self + 0x08);
    if (m08 != NULL) {
        av1_s73as_0021d348(m08);
    }
    *(void **)(self + 0x08) = NULL;
#else
    m08 = (u8 *)av1_s73as_ptr32_read(self, 0x08);
    if (m08 == NULL) {
        return;
    }
    for (i = 0; i < av1_s73as_b2_rd_s32(m08, 0x08); i++) {
        u8 *arr = (u8 *)av1_s73as_ptr32_read(m08, 0x14);
        void *p = av1_s73as_ptr32_read(arr, (i << 4) + 0x0c);
        if (p != NULL) {
            av1_s73as_0034fcf8(p, 3);
            arr = (u8 *)av1_s73as_ptr32_read(av1_s73as_ptr32_read(self, 0x08), 0x14);
            av1_s73as_ptr32_write(arr, (i << 4) + 0x0c, NULL);
        }
        m08 = (u8 *)av1_s73as_ptr32_read(self, 0x08);
    }
    if (m08 != NULL) {
        av1_s73as_0021d348(m08);
    }
    av1_s73as_ptr32_write(self, 0x08, NULL);
#endif
}

/* 0x0034e128 (172 B) */
void av1_s73as_0034e128(u8 *self) {
    u8 *lst;
    if (self == NULL) {
        return;
    }
    av1_s73as_0034ecc8(self);
    lst = self + 0xa0;
#if defined(__mips__)
    while (*(u8 **)(lst + 0x00) != NULL) {
        u8 *n = *(u8 **)(lst + 0x00);
        u8 *nx = *(u8 **)(n + 0x70);
        *(u8 **)(lst + 0x00) = nx;
        if (*(u8 **)(lst + 0x04) == n) {
            *(u8 **)(lst + 0x04) = *(u8 **)(n + 0x6c);
        } else {
            *(u8 **)(nx + 0x6c) = *(u8 **)(n + 0x6c);
        }
        if (*(u8 *)(lst + 0x08) != 0) {
            *(u8 **)(n + 0x70) = NULL;
            av1_s73as_0021d2b8(n);
        } else {
            *(u8 **)(n + 0x70) = NULL;
            *(u8 **)(n + 0x6c) = NULL;
        }
        *(s32 *)(lst + 0x0c) = *(s32 *)(lst + 0x0c) - 1;
    }
    *(s32 *)(self + 0x8c) = 0;
    *(s32 *)(self + 0x50) = 2;
    *(u8 *)(self + 0x84) = 0;
#else
    while (av1_s73as_ptr32_read(lst, 0x00) != NULL) {
        u8 *n = (u8 *)av1_s73as_ptr32_read(lst, 0x00);
        u8 *nx = (u8 *)av1_s73as_ptr32_read(n, 0x70);
        av1_s73as_ptr32_write(lst, 0x00, nx);
        if (av1_s73as_ptr32_read(lst, 0x04) == n) {
            av1_s73as_ptr32_write(lst, 0x04, av1_s73as_ptr32_read(n, 0x6c));
        } else {
            av1_s73as_ptr32_write(nx, 0x6c, av1_s73as_ptr32_read(n, 0x6c));
        }
        if (av1_s73as_b2_rd_u8(lst, 0x08) != 0U) {
            av1_s73as_ptr32_write(n, 0x70, NULL);
            av1_s73as_0021d2b8(n);
        } else {
            av1_s73as_ptr32_write(n, 0x70, NULL);
            av1_s73as_ptr32_write(n, 0x6c, NULL);
        }
        av1_s73as_b2_wr_s32(lst, 0x0c, av1_s73as_b2_rd_s32(lst, 0x0c) - 1);
    }
    av1_s73as_b2_wr_s32(self, 0x8c, 0);
    av1_s73as_b2_wr_s32(self, 0x50, 2);
    av1_s73as_b2_wr_u8(self, 0x84, 0U);
#endif
}

/* 0x00350a88 (172 B) */
void av1_s73as_00350a88(u8 *self) {
    u8 ok = 1U;
    void *cur;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    if (*(s32 *)(self + 0x28) != 1) {
        return;
    }
    cur = av1_s73as_003543e0(*(void **)(self + 0x24), self);
    while (cur != NULL) {
        if (av1_s73as_003536e0(cur) == 0) {
            if (av1_s73as_003535e0(cur) == 0) {
                ok = 0U;
            }
        }
        cur = av1_s73as_00354400(*(void **)(self + 0x24), self, cur);
        if (!ok) {
            break;
        }
    }
    if (ok) {
        *(s32 *)(self + 0x28) = 2;
    }
#else
    if (av1_s73as_b2_rd_s32(self, 0x28) != 1) {
        return;
    }
    cur = av1_s73as_003543e0(av1_s73as_ptr32_read(self, 0x24), self);
    while (cur != NULL) {
        if (av1_s73as_003536e0(cur) == 0 && av1_s73as_003535e0(cur) == 0) {
            ok = 0U;
        }
        cur = av1_s73as_00354400(av1_s73as_ptr32_read(self, 0x24), self, cur);
        if (!ok) {
            break;
        }
    }
    if (ok) {
        av1_s73as_b2_wr_s32(self, 0x28, 2);
    }
#endif
}

/* 0x00350ef8 (172 B) */
s32 av1_s73as_00350ef8(u8 *self, u32 a1) {
    u8 ok = 0U;
    u32 base;
    u32 sz;
    if (self == NULL) {
        return 0;
    }
#if defined(__mips__)
    {
        u8 *sub = self + 0x30;
        u8 *vt = *(u8 **)(self + 0x34);
        typedef s32 (*Fn)(void *);
        if (((Fn)(*(void **)(vt + 0x2c)))(sub + *(s16 *)(vt + 0x28)) == 0) {
            return 0;
        }
    }
    if (*(u32 *)(self + 0x70) != 0U) {
        ok = (*(u32 *)(self + 0x74) != 0U) ? 1U : 0U;
    }
    base = *(u32 *)(self + 0x78);
    if (ok) {
        sz = *(u32 *)(self + 0x74);
        if (base + (sz << 1) < a1) {
            *(u32 *)(self + 0x78) = a1 + (u32)av1_s73as_00331600();
            return 0;
        }
    }
#else
    if (av1_s73as_b2_rd_u32(self, 0x70) != 0U) {
        ok = (av1_s73as_b2_rd_u32(self, 0x74) != 0U) ? 1U : 0U;
    }
    base = av1_s73as_b2_rd_u32(self, 0x78);
    if (ok) {
        sz = av1_s73as_b2_rd_u32(self, 0x74);
        if (base + (sz << 1) < a1) {
            av1_s73as_b2_wr_u32(self, 0x78, a1 + (u32)av1_s73as_00331600());
            return 0;
        }
    }
#endif
    return (a1 >= base) ? 1 : 0;
}

/* 0x003526d8 (172 B) */
s32 av1_s73as_003526d8(void *s, void *a1, void *a2) {
    f32 f20 = av1_s73as_00353838(a1);
    f32 f2 = av1_s73as_00353838(a2);
    (void)s;
    if (av1_s73as_b2_fabs(f20 - f2) < 1e-7f) {
        u32 u0 = av1_s73as_00353770(a1);
        u32 u1 = av1_s73as_00353770(a2);
        return (u0 < u1) ? 1 : 0;
    }
    return (f20 < f2) ? 1 : 0;
}

/* 0x00364310 (172 B) */
void *av1_s73as_00364310(u8 *self, void *a1, u32 cnt) {
    u8 *arr;
    u32 i;
    if (self == NULL) {
        return NULL;
    }
#if defined(__mips__)
    *(const void **)(self + 0x00) = av1_s73as_ro_0041ce20;
    *(void **)(self + 0x04) = a1;
    *(u32 *)(self + 0x10) = cnt;
    *(u32 *)(self + 0x0c) = cnt;
    *(u32 *)(self + 0x14) = cnt;
    arr = (u8 *)av1_s73as_0021d208(cnt * 92U);
    if (cnt != 0U) {
        u8 *p = arr;
        for (i = cnt; i != 0U; i--, p += 92) {
            *(const void **)(p + 0x00) = av1_s73as_ro_0041ce50;
            *(s32 *)(p + 0x04) = 2;
            *(void **)(p + 0x24) = p + 0x2c;
            *(void **)(p + 0x28) = p + 0x50;
        }
    }
    *(void **)(self + 0x08) = arr;
#else
    av1_s73as_ptr32_write(self, 0x00, av1_s73as_ro_0041ce20);
    av1_s73as_ptr32_write(self, 0x04, a1);
    av1_s73as_b2_wr_u32(self, 0x10, cnt);
    av1_s73as_b2_wr_u32(self, 0x0c, cnt);
    av1_s73as_b2_wr_u32(self, 0x14, cnt);
    arr = (u8 *)av1_s73as_0021d208(cnt * 92U);
    if (arr != NULL) {
        u8 *p = arr;
        for (i = cnt; i != 0U; i--, p += 92) {
            av1_s73as_ptr32_write(p, 0x00, av1_s73as_ro_0041ce50);
            av1_s73as_b2_wr_s32(p, 0x04, 2);
            av1_s73as_ptr32_write(p, 0x24, p + 0x2c);
            av1_s73as_ptr32_write(p, 0x28, p + 0x50);
        }
    }
    av1_s73as_ptr32_write(self, 0x08, arr);
#endif
    return self;
}

/* 0x00366208 (172 B) */
s32 av1_s73as_00366208(const f32 *a, const f32 *b) {
    f32 f7, f11, f9, f10;
    f32 f5, f8, f4, f6;
    f32 a_area, b_area;
    if (a == NULL || b == NULL) {
        return 0;
    }
#if defined(__mips__)
    f7 = a[0]; f11 = a[1]; f9 = a[2]; f10 = a[3];
    f5 = b[0]; f8 = b[1]; f4 = b[2]; f6 = b[3];
#else
    f7 = av1_s73as_b2_rd_f32(a, 0x00);
    f11 = av1_s73as_b2_rd_f32(a, 0x04);
    f9 = av1_s73as_b2_rd_f32(a, 0x08);
    f10 = av1_s73as_b2_rd_f32(a, 0x0c);
    f5 = av1_s73as_b2_rd_f32(b, 0x00);
    f8 = av1_s73as_b2_rd_f32(b, 0x04);
    f4 = av1_s73as_b2_rd_f32(b, 0x08);
    f6 = av1_s73as_b2_rd_f32(b, 0x0c);
#endif
    a_area = (f9 - f7) * (f10 - f11) * 0.5f;
    b_area = (f4 - f5) * (f6 - f8);
    if (a_area <= b_area) {
        return 0;
    }
    return (f7 <= f4 && f5 <= f9 && f8 <= f10 && f11 <= f6) ? 0 : 1;
}

/* 0x0034cbd8 (176 B) */
void *av1_s73as_0034cbd8(u8 *self) {
    u8 *vec;
    s32 i;
    if (self == NULL) {
        return NULL;
    }
#if defined(__mips__)
    *(const void **)(self + 0x20) = av1_s73as_ro_0041a250;
    vec = (u8 *)av1_s73as_0021d158(20U);
    *(void **)vec = av1_s73as_0021d208(32U);
    *(u8 *)(vec + 0x11) = 1;
    *(s32 *)(vec + 0x0c) = 8;
    *(s32 *)(vec + 0x04) = 0;
    *(s32 *)(vec + 0x08) = 8;
    *(u8 *)(vec + 0x10) = 0;
    *(void **)(self + 0x00) = vec;
    *(s32 *)(self + 0x08) = 1;
    *(s32 *)(self + 0x04) = 0;
    *(s32 *)(self + 0x0c) = 0;
    for (i = 3; i >= 0; i--) {
        ((u32 *)(self + 0x10))[i] = 0U;
    }
#else
    av1_s73as_ptr32_write(self, 0x20, av1_s73as_ro_0041a250);
    vec = (u8 *)av1_s73as_0021d158(20U);
    if (vec != NULL) {
        av1_s73as_ptr32_write(vec, 0x00, av1_s73as_0021d208(32U));
        av1_s73as_b2_wr_u8(vec, 0x11, 1U);
        av1_s73as_b2_wr_s32(vec, 0x0c, 8);
        av1_s73as_b2_wr_s32(vec, 0x04, 0);
        av1_s73as_b2_wr_s32(vec, 0x08, 8);
        av1_s73as_b2_wr_u8(vec, 0x10, 0U);
    }
    av1_s73as_ptr32_write(self, 0x00, vec);
    av1_s73as_b2_wr_s32(self, 0x08, 1);
    av1_s73as_b2_wr_s32(self, 0x04, 0);
    av1_s73as_b2_wr_s32(self, 0x0c, 0);
    for (i = 3; i >= 0; i--) {
        av1_s73as_b2_wr_u32(self, 0x10 + (i << 2), 0U);
    }
#endif
    return self;
}

/* 0x00362918 (176 B) */
void av1_s73as_00362918(void *self_v, void *a1, f32 f) {
    u8 *self = (u8 *)self_v;
    u32 ms;
    f32 sec;
    if (self == NULL) {
        return;
    }
    ms = (u32)(uintptr_t)a1;
    sec = (f32)ms * 0.001f;
#if defined(__mips__)
    {
        u8 *s0 = self + 0x10;
        u8 *vt = *(u8 **)(s0 + 0x08);
        typedef void (*Fn)(void *, f32);
        ((Fn)(*(void **)(vt + 0x14)))(s0 + *(s16 *)(vt + 0x10), sec);
        *(f32 *)(self + 0x10) = f;
        *(f32 *)(s0 + 0x10) = av1_s73as_00362d60(self + 0x38);
        *(s32 *)(self + 0x0c) = 1;
    }
#else
    (void)sec;
    av1_s73as_b2_wr_f32(self, 0x10, f);
    av1_s73as_b2_wr_f32(self, 0x20, av1_s73as_00362d60(self + 0x38));
    av1_s73as_b2_wr_s32(self, 0x0c, 1);
#endif
}

/* 0x003492e8 (180 B) */
void av1_s73as_003492e8(u8 *self, s32 flag) {
    s32 i;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    *(u8 *)(self + 0x180) = 1;
    if (flag != 0) {
        av1_s73as_0034e2e0(self, 1);
    }
    av1_s73as_0034e2e0(self + 0xc8, 1);
    for (i = 0; i < (*(Av1S73AsB2Vec **)(self + 0x184))->cnt; i++) {
        av1_s73as_003541c8(*av1_s73as_b2_vec_at(*(Av1S73AsB2Vec **)(self + 0x184), i));
    }
#else
    av1_s73as_b2_wr_u8(self, 0x180, 1U);
    if (flag != 0) {
        av1_s73as_0034e2e0(self, 1);
    }
    av1_s73as_0034e2e0(self + 0xc8, 1);
    {
        u8 *v = (u8 *)av1_s73as_ptr32_read(self, 0x184);
        if (v != NULL) {
            s32 cnt = av1_s73as_b2_rd_s32(v, 0x04);
            u8 *arr = (u8 *)av1_s73as_ptr32_read(v, 0x00);
            for (i = 0; i < cnt; i++) {
                av1_s73as_003541c8(av1_s73as_ptr32_read(arr, i << 2));
            }
        }
    }
#endif
}

/* 0x003529f8 (184 B) */
void *av1_s73as_003529f8(u8 *self) {
    if (self == NULL) {
        return NULL;
    }
    av1_s73as_003534d8(self);
#if defined(__mips__)
    *(u32 *)(self + 0x80) = 0U;
    *(u32 *)(self + 0x84) = 0U;
    *(u32 *)(self + 0xb8) = 0U;
    *(u32 *)(self + 0xbc) = 0U;
    *(u32 *)(self + 0xc0) = 0U;
    *(u32 *)(self + 0xc4) = 0U;
    *(const void **)(self + 0x50) = av1_s73as_ro_0041a060;
    *(s32 *)(self + 0xd0) = 1;
    *(f32 *)(self + 0xcc) = 1.0f;
    *(f32 *)(self + 0xc8) = 1.0f;
    *(Av1S73AsU128 *)(self + 0xa0) = 0;
    *(Av1S73AsU128 *)(self + 0x60) = 0;
    *(Av1S73AsU128 *)(self + 0x70) = 0;
    *(Av1S73AsU128 *)(self + 0x90) = 0;
    *(f32 *)(self + 0x34) = av1_s73as_0034fec0(av1_s73as_00350020(av1_s73as_003534d0(self)));
    *(f32 *)(self + 0x38) = av1_s73as_0034fec8(av1_s73as_00350020(av1_s73as_003534d0(self)));
    *(u32 *)(self + 0xb0) = 0U;
    *(u32 *)(self + 0xb4) = 0U;
#else
    av1_s73as_b2_wr_u32(self, 0x80, 0U);
    av1_s73as_b2_wr_u32(self, 0x84, 0U);
    av1_s73as_b2_wr_u32(self, 0xb8, 0U);
    av1_s73as_b2_wr_u32(self, 0xbc, 0U);
    av1_s73as_b2_wr_u32(self, 0xc0, 0U);
    av1_s73as_b2_wr_u32(self, 0xc4, 0U);
    av1_s73as_ptr32_write(self, 0x50, av1_s73as_ro_0041a060);
    av1_s73as_b2_wr_s32(self, 0xd0, 1);
    av1_s73as_b2_wr_f32(self, 0xcc, 1.0f);
    av1_s73as_b2_wr_f32(self, 0xc8, 1.0f);
    av1_s73as_b2_wr_u128_zero(self, 0xa0);
    av1_s73as_b2_wr_u128_zero(self, 0x60);
    av1_s73as_b2_wr_u128_zero(self, 0x70);
    av1_s73as_b2_wr_u128_zero(self, 0x90);
    av1_s73as_b2_wr_f32(self, 0x34, av1_s73as_0034fec0(av1_s73as_00350020(av1_s73as_003534d0(self))));
    av1_s73as_b2_wr_f32(self, 0x38, av1_s73as_0034fec8(av1_s73as_00350020(av1_s73as_003534d0(self))));
    av1_s73as_b2_wr_u32(self, 0xb0, 0U);
    av1_s73as_b2_wr_u32(self, 0xb4, 0U);
#endif
    return self;
}

/* 0x00354110 (184 B) */
void av1_s73as_00354110(u8 *self, u8 *node) {
    u8 *lst;
    if (self == NULL || node == NULL) {
        return;
    }
    if (av1_s73as_003538e8(node) != 0) {
        av1_s73as_003556f0((void *)(uintptr_t)av1_s73as_003538e8(node));
    }
    lst = self + 0x48;
#if defined(__mips__)
    if (*(u8 **)(self + 0x48) == node) {
        *(u8 **)(self + 0x48) = *(u8 **)(node + 0x4c);
    } else {
        *(u8 **)(*(u8 **)(node + 0x48) + 0x4c) = *(u8 **)(node + 0x4c);
    }
    if (*(u8 **)(lst + 0x04) == node) {
        *(u8 **)(lst + 0x04) = *(u8 **)(node + 0x48);
    } else {
        *(u8 **)(*(u8 **)(node + 0x4c) + 0x48) = *(u8 **)(node + 0x48);
    }
    *(u8 **)(node + 0x48) = NULL;
    *(u8 **)(node + 0x4c) = NULL;
    *(s32 *)(lst + 0x0c) = *(s32 *)(lst + 0x0c) - 1;
    {
        u8 *vt = *(u8 **)(self + 0x64);
        typedef void (*Fn)(void *, void *);
        ((Fn)(*(void **)(vt + 0x1c)))(self + *(s16 *)(vt + 0x18), node);
    }
#else
    if (av1_s73as_ptr32_read(self, 0x48) == node) {
        av1_s73as_ptr32_write(self, 0x48, av1_s73as_ptr32_read(node, 0x4c));
    } else {
        av1_s73as_ptr32_write(av1_s73as_ptr32_read(node, 0x48), 0x4c, av1_s73as_ptr32_read(node, 0x4c));
    }
    if (av1_s73as_ptr32_read(lst, 0x04) == node) {
        av1_s73as_ptr32_write(lst, 0x04, av1_s73as_ptr32_read(node, 0x48));
    } else {
        av1_s73as_ptr32_write(av1_s73as_ptr32_read(node, 0x4c), 0x48, av1_s73as_ptr32_read(node, 0x48));
    }
    av1_s73as_ptr32_write(node, 0x48, NULL);
    av1_s73as_ptr32_write(node, 0x4c, NULL);
    av1_s73as_b2_wr_s32(lst, 0x0c, av1_s73as_b2_rd_s32(lst, 0x0c) - 1);
#endif
}

/* 0x00354468 (184 B) */
s32 av1_s73as_00354468(u8 *self, void *a1) {
    u8 *t0;
    u8 *s0;
    (void)a1;
    if (self == NULL) {
        return 0;
    }
#if defined(__mips__)
    if (*(void **)(self + 0x48) == NULL) {
        return 0;
    }
    t0 = *(u8 **)(self + 0x44);
    {
        u8 *vt = *(u8 **)(t0 + 0x00);
        typedef u8 *(*Fn)(void *, void *);
        s0 = ((Fn)(*(void **)(vt + 0x0c)))(t0 + *(s16 *)(vt + 0x08), *(void **)(self + 0x00));
    }
    av1_s73as_00354520(self, s0);
    if (s0 == NULL) {
        return 0;
    }
    if (av1_s73as_00353a88(s0) != 0) {
        av1_s73as_00354110(self, s0);
        return 1;
    }
    {
        u8 *a1_obj = *(u8 **)(self + 0x00);
        u8 *vt = *(u8 **)(a1_obj + 0x20);
        typedef s32 (*Fn)(void *);
        s32 v = ((Fn)(*(void **)(vt + 0x4c)))(a1_obj + *(s16 *)(vt + 0x48));
        av1_s73as_00353618(s0, v);
    }
#else
    if (av1_s73as_ptr32_read(self, 0x48) == NULL) {
        return 0;
    }
    t0 = (u8 *)av1_s73as_ptr32_read(self, 0x44);
    s0 = t0;
    av1_s73as_00354520(self, s0);
    if (s0 == NULL) {
        return 0;
    }
    if (av1_s73as_00353a88(s0) != 0) {
        av1_s73as_00354110(self, s0);
        return 1;
    }
    av1_s73as_00353618(s0, 0);
#endif
    return 1;
}

/* 0x0035a6e0 (184 B) */
s32 av1_s73as_0035a6e0(u8 *self, f32 f12, f32 f13) {
    if (self == NULL) {
        return 0;
    }
#if defined(__mips__)
    *(f32 *)(self + 0x64) = f12;
    *(f32 *)(self + 0x68) = f13;
    av1_s73as_00358aa8(*(void **)(self + 0x00), *(void **)(self + 0x28), f12 != 0.0f, f13 != 0.0f);
    if (*(s32 *)(self + 0x08) >= 2) {
        av1_s73as_00358aa8(
            *(void **)(self + 0x00),
            *(void **)(self + 0x2c),
            *(f32 *)(self + 0x64) != 0.0f,
            *(f32 *)(self + 0x68) != 0.0f);
    }
#else
    av1_s73as_b2_wr_f32(self, 0x64, f12);
    av1_s73as_b2_wr_f32(self, 0x68, f13);
    av1_s73as_00358aa8(
        av1_s73as_ptr32_read(self, 0x00),
        av1_s73as_ptr32_read(self, 0x28),
        f12 != 0.0f,
        f13 != 0.0f);
    if (av1_s73as_b2_rd_s32(self, 0x08) >= 2) {
        av1_s73as_00358aa8(
            av1_s73as_ptr32_read(self, 0x00),
            av1_s73as_ptr32_read(self, 0x2c),
            av1_s73as_b2_rd_f32(self, 0x64) != 0.0f,
            av1_s73as_b2_rd_f32(self, 0x68) != 0.0f);
    }
#endif
    return 1;
}

/* 0x0034dc60 (188 B) */
void *av1_s73as_0034dc60(u8 *self) {
    u8 *v1;
    u8 *a1;
    u8 *lst;
    if (self == NULL) {
        return NULL;
    }
    v1 = self + 0x54;
    a1 = self + 0x68;
    lst = self + 0xa0;
#if defined(__mips__)
    *(const void **)(self + 0xb0) = av1_s73as_ro_00419e78;
    *(const void **)(v1 + 0x08) = av1_s73as_ro_00419ef0;
    *(f32 *)(self + 0x54) = 1.0f;
    *(const void **)(v1 + 0x08) = av1_s73as_ro_0041c6b0;
    *(s32 *)(v1 + 0x04) = 0;
    *(f32 *)(v1 + 0x10) = 1.0f;
    *(const void **)(a1 + 0x08) = av1_s73as_ro_00419ef0;
    *(f32 *)(self + 0x68) = 1.0f;
    *(const void **)(a1 + 0x08) = av1_s73as_ro_0041c6d8;
    *(s32 *)(a1 + 0x04) = 0;
    *(f32 *)(a1 + 0x10) = 1.0f;
    *(u32 *)(lst + 0x04) = 0U;
    *(u32 *)(self + 0xa0) = 0U;
    *(u8 *)(lst + 0x08) = 1;
    *(s32 *)(lst + 0x0c) = 0;
    *(f32 *)(self + 0x4c) = 1.0f;
    *(s32 *)(self + 0x50) = 2;
    *(u32 *)(self + 0x00) = 0U;
    *(u8 *)(self + 0x04) = 0;
    *(u8 *)(self + 0x05) = 0;
    *(f32 *)(self + 0x48) = 1.0f;
    *(u32 *)(self + 0x80) = 0U;
    *(u32 *)(self + 0x90) = 0U;
    *(u32 *)(self + 0x94) = 0U;
    *(u32 *)(self + 0x98) = 0U;
    *(u8 *)(self + 0x9c) = 0;
    *(u8 *)(self + 0x7c) = 0;
    *(u8 *)(self + 0x84) = 0;
    *(u32 *)(self + 0x88) = 0U;
    *(u32 *)(self + 0x8c) = 0U;
#else
    av1_s73as_ptr32_write(self, 0xb0, av1_s73as_ro_00419e78);
    av1_s73as_ptr32_write(v1, 0x08, av1_s73as_ro_0041c6b0);
    av1_s73as_b2_wr_f32(self, 0x54, 1.0f);
    av1_s73as_b2_wr_s32(v1, 0x04, 0);
    av1_s73as_b2_wr_f32(v1, 0x10, 1.0f);
    av1_s73as_ptr32_write(a1, 0x08, av1_s73as_ro_0041c6d8);
    av1_s73as_b2_wr_f32(self, 0x68, 1.0f);
    av1_s73as_b2_wr_s32(a1, 0x04, 0);
    av1_s73as_b2_wr_f32(a1, 0x10, 1.0f);
    av1_s73as_b2_wr_u32(lst, 0x04, 0U);
    av1_s73as_b2_wr_u32(self, 0xa0, 0U);
    av1_s73as_b2_wr_u8(lst, 0x08, 1U);
    av1_s73as_b2_wr_s32(lst, 0x0c, 0);
    av1_s73as_b2_wr_f32(self, 0x4c, 1.0f);
    av1_s73as_b2_wr_s32(self, 0x50, 2);
    av1_s73as_b2_wr_u32(self, 0x00, 0U);
    av1_s73as_b2_wr_u8(self, 0x04, 0U);
    av1_s73as_b2_wr_u8(self, 0x05, 0U);
    av1_s73as_b2_wr_f32(self, 0x48, 1.0f);
    av1_s73as_b2_wr_u32(self, 0x80, 0U);
    av1_s73as_b2_wr_u32(self, 0x90, 0U);
    av1_s73as_b2_wr_u32(self, 0x94, 0U);
    av1_s73as_b2_wr_u32(self, 0x98, 0U);
    av1_s73as_b2_wr_u8(self, 0x9c, 0U);
    av1_s73as_b2_wr_u8(self, 0x7c, 0U);
    av1_s73as_b2_wr_u8(self, 0x84, 0U);
    av1_s73as_b2_wr_u32(self, 0x88, 0U);
    av1_s73as_b2_wr_u32(self, 0x8c, 0U);
#endif
    return self;
}

/* 0x00348400 (192 B) */
void av1_s73as_00348400(u8 *self, void *a1) {
    u8 *base;
    u8 *end;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    base = self + 0x7100;
    if (base != NULL) {
        end = self + 0x8700;
        if (base != end) {
            u8 *p = end - 0x580;
            for (;;) {
                u8 *vt = *(u8 **)(p + 0x1a0);
                typedef void (*Fn)(void *, s32);
                ((Fn)(*(void **)(vt + 0x0c)))(p + *(s16 *)(vt + 0x08), 0);
                if (base == p) {
                    break;
                }
                p -= 0x580;
            }
        }
    }
    base = self + 0x6100;
    if (base != NULL) {
        end = self + 0x7100;
        if (base != end) {
            u8 *p = end - 0x200;
            for (;;) {
                u8 *vt = *(u8 **)(p + 0x1a0);
                typedef void (*Fn)(void *, s32);
                ((Fn)(*(void **)(vt + 0x0c)))(p + *(s16 *)(vt + 0x08), 0);
                if (base == p) {
                    break;
                }
                p -= 0x200;
            }
        }
    }
#else
    (void)base;
    (void)end;
#endif
    av1_s73as_0033a8e8(self, a1);
}

/* 0x00351348 (200 B) */
void *av1_s73as_00351348(u8 *self) {
    s32 i;
    u8 *sub;
    if (self == NULL) {
        return NULL;
    }
    sub = self + 0x1a8;
    av1_s73as_0034ffa0(sub);
    av1_s73as_00362248(self + 0xf4);
#if defined(__mips__)
    *(const void **)(self + 0x3c) = av1_s73as_ro_00419eb8;
    {
        u8 *lst = self + 0x218;
        *(u32 *)(lst + 0x04) = 0U;
        *(u32 *)(self + 0x218) = 0U;
        *(u8 *)(lst + 0x08) = 1;
        *(s32 *)(lst + 0x0c) = 0;
    }
    *(f32 *)(self + 0xf0) = 1.0f;
    *(u32 *)(self + 0xd4) = 0U;
    *(u32 *)(self + 0xdc) = 0U;
    *(u32 *)(self + 0xe0) = 0U;
    *(u32 *)(self + 0xd8) = 0U;
    *(u32 *)(self + 0xe4) = 0U;
    *(u32 *)(self + 0xec) = 0U;
    *(f32 *)(self + 0xe8) = 1.0f;
    *(u32 *)(self + 0x1a0) = 0U;
    *(u32 *)(self + 0x1a4) = 0U;
    for (i = 3; i >= 0; i--, sub += 28) {
        av1_s73as_003522c0(self, sub);
    }
    *(u8 *)(self + 0xd0) = 1;
    *(u32 *)(self + 0x228) = 0U;
    *(u8 *)(self + 0x22c) = 0;
#else
    av1_s73as_ptr32_write(self, 0x3c, av1_s73as_ro_00419eb8);
    {
        u8 *lst = self + 0x218;
        av1_s73as_b2_wr_u32(lst, 0x04, 0U);
        av1_s73as_b2_wr_u32(self, 0x218, 0U);
        av1_s73as_b2_wr_u8(lst, 0x08, 1U);
        av1_s73as_b2_wr_s32(lst, 0x0c, 0);
    }
    av1_s73as_b2_wr_f32(self, 0xf0, 1.0f);
    av1_s73as_b2_wr_u32(self, 0xd4, 0U);
    av1_s73as_b2_wr_u32(self, 0xdc, 0U);
    av1_s73as_b2_wr_u32(self, 0xe0, 0U);
    av1_s73as_b2_wr_u32(self, 0xd8, 0U);
    av1_s73as_b2_wr_u32(self, 0xe4, 0U);
    av1_s73as_b2_wr_u32(self, 0xec, 0U);
    av1_s73as_b2_wr_f32(self, 0xe8, 1.0f);
    av1_s73as_b2_wr_u32(self, 0x1a0, 0U);
    av1_s73as_b2_wr_u32(self, 0x1a4, 0U);
    for (i = 3; i >= 0; i--, sub += 28) {
        av1_s73as_003522c0(self, sub);
    }
    av1_s73as_b2_wr_u8(self, 0xd0, 1U);
    av1_s73as_b2_wr_u32(self, 0x228, 0U);
    av1_s73as_b2_wr_u8(self, 0x22c, 0U);
#endif
    return self;
}

/* 0x003493a0 (208 B) */
void av1_s73as_003493a0(u8 *self, s32 flag) {
    s32 i;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    if (*(u8 *)(self + 0x180) == 0) {
        return;
    }
    *(u8 *)(self + 0x180) = 0;
    for (i = 0; i < (*(Av1S73AsB2Vec **)(self + 0x184))->cnt; i++) {
        av1_s73as_00354210(*av1_s73as_b2_vec_at(*(Av1S73AsB2Vec **)(self + 0x184), i));
    }
    av1_s73as_0034e2e0(self + 0xc8, 0);
    if (flag != 0) {
        av1_s73as_0034e2e0(self, 0);
    }
#else
    if (av1_s73as_b2_rd_u8(self, 0x180) == 0U) {
        return;
    }
    av1_s73as_b2_wr_u8(self, 0x180, 0U);
    {
        u8 *v = (u8 *)av1_s73as_ptr32_read(self, 0x184);
        if (v != NULL) {
            s32 cnt = av1_s73as_b2_rd_s32(v, 0x04);
            u8 *arr = (u8 *)av1_s73as_ptr32_read(v, 0x00);
            for (i = 0; i < cnt; i++) {
                av1_s73as_00354210(av1_s73as_ptr32_read(arr, i << 2));
            }
        }
    }
    av1_s73as_0034e2e0(self + 0xc8, 0);
    if (flag != 0) {
        av1_s73as_0034e2e0(self, 0);
    }
#endif
}

/* 0x0034b260 (208 B) */
s32 av1_s73as_0034b260(u8 *self, u8 *node, s32 mode) {
    u8 *lst;
    if (self == NULL || node == NULL) {
        return 0;
    }
#if defined(__mips__)
    if (mode != 0) {
        u8 *vt = *(u8 **)(node + 0x3c);
        typedef void (*Fn)(void *);
        ((Fn)(*(void **)(vt + 0x1c)))(node + *(s16 *)(vt + 0x18));
        return 1;
    }
    lst = self + 0x1c4;
    if (*(u8 **)(self + 0x1c4) == node) {
        *(u8 **)(self + 0x1c4) = *(u8 **)(node + 0x38);
    } else {
        *(u8 **)(*(u8 **)(node + 0x34) + 0x38) = *(u8 **)(node + 0x38);
    }
    if (*(u8 **)(lst + 0x04) == node) {
        *(u8 **)(lst + 0x04) = *(u8 **)(node + 0x34);
    } else {
        *(u8 **)(*(u8 **)(node + 0x38) + 0x34) = *(u8 **)(node + 0x34);
    }
    if (*(u8 *)(lst + 0x08) != 0) {
        *(u8 **)(node + 0x38) = NULL;
        if (node != NULL) {
            u8 *vt = *(u8 **)(node + 0x3c);
            typedef void (*Fn)(void *, s32);
            ((Fn)(*(void **)(vt + 0x2c)))(node + *(s16 *)(vt + 0x28), 3);
        }
    } else {
        *(u8 **)(node + 0x38) = NULL;
        *(u8 **)(node + 0x34) = NULL;
    }
    *(s32 *)(lst + 0x0c) = *(s32 *)(lst + 0x0c) - 1;
#else
    if (mode != 0) {
        return 1;
    }
    lst = self + 0x1c4;
    if (av1_s73as_ptr32_read(self, 0x1c4) == node) {
        av1_s73as_ptr32_write(self, 0x1c4, av1_s73as_ptr32_read(node, 0x38));
    } else {
        av1_s73as_ptr32_write(av1_s73as_ptr32_read(node, 0x34), 0x38, av1_s73as_ptr32_read(node, 0x38));
    }
    if (av1_s73as_ptr32_read(lst, 0x04) == node) {
        av1_s73as_ptr32_write(lst, 0x04, av1_s73as_ptr32_read(node, 0x34));
    } else {
        av1_s73as_ptr32_write(av1_s73as_ptr32_read(node, 0x38), 0x34, av1_s73as_ptr32_read(node, 0x34));
    }
    if (av1_s73as_b2_rd_u8(lst, 0x08) != 0U) {
        av1_s73as_ptr32_write(node, 0x38, NULL);
    } else {
        av1_s73as_ptr32_write(node, 0x38, NULL);
        av1_s73as_ptr32_write(node, 0x34, NULL);
    }
    av1_s73as_b2_wr_s32(lst, 0x0c, av1_s73as_b2_rd_s32(lst, 0x0c) - 1);
#endif
    return 1;
}

/* 0x0034cee0 (212 B) */
void av1_s73as_0034cee0(u8 *a0, void *a1) {
    OPENTAK_ALIGNED(8) u8 buf[128];
    u32 sz;
    u32 off;
    OPENTAK_ALIGNED(8) u8 async_st[32];
    void *fh;
    s32 res;
    if (a0 == NULL) {
        return;
    }
#if defined(__mips__)
    {
        u8 *vt = *(u8 **)(a0 + 0x20);
        typedef void *(*Fn)(void *);
        void *nm = ((Fn)(*(void **)(vt + 0x124)))(a0 + *(s16 *)(vt + 0x120));
        av1_s73as_0034ca70(a1, nm, buf);
    }
#else
    av1_s73as_0034ca70(a1, a0, buf);
#endif
    fh = av1_s73as_0021ab18(buf, &sz, &off);
    do {
        av1_s73as_002aceb0();
    } while (av1_s73as_0021b170(fh, 0, 0, 0, async_st) != 1);
    av1_s73as_0021b238(fh, 0);
    res = av1_s73as_0028c1f8(buf, sz, off, 0, 0, 0);
    av1_s73as_0028d5c0(770, av1_s73as_str_0042b9e8, res, 0);
}

/* 0x0034e768 (216 B) */
void av1_s73as_0034e768(void *p, void *a1, char *dst) {
    const char *src = (const char *)a1;
    s32 len;
    s32 i;
    s32 j;
    (void)p;
    if (src == NULL || dst == NULL) {
        return;
    }
    len = av1_s73as_00381438(src);
    i = len - 1;
    while (i > 0 && src[i] != '\\') {
        i--;
    }
    if (src[i] == '\\') {
        i++;
    }
    j = 0;
    {
        const char *q = src + i;
        while (*q != '\0' && *q != '.') {
            dst[j] = *q;
            q++;
            j++;
        }
    }
    dst[j] = '\0';
}

/* 0x0034d528 (220 B) */
void av1_s73as_0034d528(u8 *self) {
    s32 i;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    for (i = 0; i < (*(Av1S73AsB2Vec **)(self + 0x00))->cnt; i++) {
        void *sub = *av1_s73as_b2_vec_at(*(Av1S73AsB2Vec **)(self + 0x00), i);
        s32 j;
        for (j = 0; j < av1_s73as_0034c228(sub); j++) {
            void *p = av1_s73as_0034c238(sub, j);
            if (p != NULL) {
                av1_s73as_0034fc18(p);
            }
        }
    }
#else
    {
        u8 *v = (u8 *)av1_s73as_ptr32_read(self, 0x00);
        if (v != NULL) {
            s32 cnt = av1_s73as_b2_rd_s32(v, 0x04);
            u8 *arr = (u8 *)av1_s73as_ptr32_read(v, 0x00);
            for (i = 0; i < cnt; i++) {
                void *sub = av1_s73as_ptr32_read(arr, i << 2);
                s32 n = av1_s73as_0034c228(sub);
                s32 j;
                for (j = 0; j < n; j++) {
                    void *p = av1_s73as_0034c238(sub, j);
                    if (p != NULL) {
                        av1_s73as_0034fc18(p);
                    }
                }
            }
        }
    }
#endif
}

/* 0x0034d608 (220 B) */
void av1_s73as_0034d608(u8 *self) {
    s32 i;
    if (self == NULL) {
        return;
    }
#if defined(__mips__)
    for (i = 0; i < (*(Av1S73AsB2Vec **)(self + 0x00))->cnt; i++) {
        void *sub = *av1_s73as_b2_vec_at(*(Av1S73AsB2Vec **)(self + 0x00), i);
        s32 j;
        for (j = 0; j < av1_s73as_0034c228(sub); j++) {
            void *p = av1_s73as_0034c238(sub, j);
            if (p != NULL) {
                av1_s73as_0034fc60(p);
            }
        }
    }
#else
    {
        u8 *v = (u8 *)av1_s73as_ptr32_read(self, 0x00);
        if (v != NULL) {
            s32 cnt = av1_s73as_b2_rd_s32(v, 0x04);
            u8 *arr = (u8 *)av1_s73as_ptr32_read(v, 0x00);
            for (i = 0; i < cnt; i++) {
                void *sub = av1_s73as_ptr32_read(arr, i << 2);
                s32 n = av1_s73as_0034c228(sub);
                s32 j;
                for (j = 0; j < n; j++) {
                    void *p = av1_s73as_0034c238(sub, j);
                    if (p != NULL) {
                        av1_s73as_0034fc60(p);
                    }
                }
            }
        }
    }
#endif
}
