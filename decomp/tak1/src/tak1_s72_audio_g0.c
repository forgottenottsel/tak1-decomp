#include "ps2_types.h"
#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Audio / SoundDriver / IOP / FMV (-G0 -fno-common, ee-gcc 2.95.3-136). */

#if defined(__mips__)
#define AV1_S72AS_INLINE_G0 static __inline__
typedef unsigned int Av1S72AsU128 __attribute__((mode(TI)));
typedef u32 av1_s72as_uptr;
#define AV1_S72AS_WR_PTR32(base, off, ptr) (*(const void **)((u8 *)(base) + (off)) = (ptr))
#define AV1_S72AS_RD_PTR(base, off) (*(u8 **)((u8 *)(base) + (off)))
#define AV1_S72AS_RD_CPTR(base, off) (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S72AS_REG32_NV_G0(addr) (*(u32 *)(addr))
static __inline__ f32 av1_s72as_fmax_g0(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s72as_fmin_g0(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ s32 av1_s72as_pmaxw_g0(s32 a, s32 b) {
    s32 res;
    __asm__("pmaxw %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}
static __inline__ s32 av1_s72as_pminw_g0(s32 a, s32 b) {
    s32 res;
    __asm__("pminw %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}
static __inline__ f32 av1_s72as_fabsf_g0(f32 a) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(a));
    return res;
}
#else
#define AV1_S72AS_INLINE_G0 static inline
__extension__ typedef unsigned __int128 Av1S72AsU128;
typedef uintptr_t av1_s72as_uptr;
extern volatile u32 av1_s72as_mmio_dummy;
#define AV1_S72AS_REG32_NV_G0(addr) (*((void)(addr), &av1_s72as_mmio_dummy))
extern void av1_s72as_ptr32_write(void *base, s32 off, const void *p);
extern void *av1_s72as_ptr32_read(const void *base, s32 off);
extern void *av1_s72as_ptr_read(const void *base, s32 off);
#define AV1_S72AS_WR_PTR32(base, off, ptr) av1_s72as_ptr32_write((base), (off), (ptr))
#define AV1_S72AS_RD_PTR(base, off) ((u8 *)av1_s72as_ptr32_read((base), (off)))
#define AV1_S72AS_RD_CPTR(base, off) ((const u8 *)av1_s72as_ptr_read((base), (off)))
static inline f32 av1_s72as_fmax_g0(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s72as_fmin_g0(f32 a, f32 b) { return (a < b) ? a : b; }
static inline s32 av1_s72as_pmaxw_g0(s32 a, s32 b) { return (a > b) ? a : b; }
static inline s32 av1_s72as_pminw_g0(s32 a, s32 b) { return (a < b) ? a : b; }
static inline f32 av1_s72as_fabsf_g0(f32 a) { return (a < 0.0f) ? -a : a; }
static inline s16 av1_s72as_rd_s16_g0(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline s32 av1_s72as_rd_s32_g0(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline u32 av1_s72as_rd_u32_g0(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline f32 av1_s72as_rd_f32_g0(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
static inline void av1_s72as_wr_s32_g0(void *base, s32 off, s32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
static inline void av1_s72as_wr_f32_g0(void *base, s32 off, f32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
#endif

typedef struct Av1S72AsPtrVec {
    void **arr;
    s32 cnt;
} Av1S72AsPtrVec;

typedef struct Av1S72AsConstPtrVec {
    const void **arr;
    s32 n;
} Av1S72AsConstPtrVec;

typedef struct Av1S72AsNameNode {
    const char *name;
    u32 pad[2];
    struct Av1S72AsNameNode *next;
} Av1S72AsNameNode;

typedef struct Av1S72AsNameList {
    const char *name;
    Av1S72AsNameNode *head;
} Av1S72AsNameList;

#if defined(__mips__)
AV1_S72AS_INLINE_G0 void **av1_s72as_vec_at_ptr_g0(Av1S72AsPtrVec *v, s32 idx) {
    if (idx < 0) {
        idx = v->cnt - 1;
    } else if (idx >= v->cnt) {
        return NULL;
    }
    return &v->arr[idx];
}
#endif

typedef struct Av1S72AsUnalignedU64 {
    u64 v;
} OPENTAK_PACKED Av1S72AsUnalignedU64;

/* --- External symbols --- */
extern const u8 av1_s72as_ro_00419f80[16];
extern const u8 av1_s72as_ro_0041a428[16];

extern void av1_s72as_0034e260_ext(void *self, f32 v);
extern void av1_s72as_00350d18_ext(void *p, s32 flags);
extern f32 av1_s72as_0034f4c8_ext(f32 x);
extern s32 av1_s72as_0035a4e0_b_ext(void *p);
extern void av1_s72as_003539f8_ext(void *p);
extern void av1_s72as_00353a40_ext(void *p);
extern void av1_s72as_0034f6c8_ext(void *p);
extern void av1_s72as_0034f6f8_ext(void *p);
extern void av1_s72as_00352f70_ext(void *p, s32 v);
extern void av1_s72as_00354110_ext(void *self, void *p);
extern s32 av1_s72as_00353600_ext(void *p);
extern s32 av1_s72as_00353aa0_ext(void *p);
extern void av1_s72as_0035a5c0_ext(void *p, f32 val);
extern void av1_s72as_00359270_ext(void *p, void *q);
extern void av1_s72as_0021d2b8_ext(void *p);
extern void av1_s72as_00363700_ext(void *p);
extern void av1_s72as_0023e978_ext(void *p, s32 v);
extern f32 av1_s72as_00331598_ext(void);
extern void *av1_s72as_00352458_ext(void *self, void *p);
extern void av1_s72as_00285628_ext(void *a0, s32 a1, f32 f);
extern void av1_s72as_00349470_ext(void *p, s32 a1);
extern void av1_s72as_0034de18_ext(void *p);
extern void av1_s72as_0034b978_ext(void *p);
extern void av1_s72as_003555a8_ext(void);
extern void av1_s72as_00353ab0_ext(void *p);
extern f32 av1_s72as_0034c3a8_ext(u32 a0);
extern void *av1_s72as_003535c0_ext(void *p);
extern s32 av1_s72as_003811d0_ext(const char *a, const char *b);
extern void *av1_s72as_00353ee0_ext(void *a0, void *a1, void *a2);
extern void *av1_s72as_003538e8_ext(void *p);
extern void av1_s72as_0035a440_ext(void *p);
extern void av1_s72as_0035a248_ext(void *p, s32 mode);
extern s32 av1_s72as_00358950_ext(u32 a0, u32 a1, s32 a2);
extern void av1_s72as_0033f4a0_ext(void *p, s32 flags);
extern void av1_s72as_00353780_ext(void *p);
extern void av1_s72as_003534d0_ext(void *p);
extern void *av1_s72as_00350020_ext(void *p);
extern s32 av1_s72as_00353fc8_ext(void *a0, void *a1);
extern void av1_s72as_0038131c_ext(char *dst, const char *src);
extern s32 av1_s72as_00381438_ext(const char *s);
extern void av1_s72as_0034e768_ext(void *p, void *a1, char *dst);
extern s32 av1_s72as_00384098_ext(void);

/* Forward declarations for same-TU calls */
u8 *av1_s72as_00352408(u8 *self, u8 *node);
s32 av1_s72as_003524d8(u8 *self, u8 *node);

/* 0x00349968 (52 B) */
void av1_s72as_00349968(u8 *self, f32 v) {
    av1_s72as_0034e260_ext(self, av1_s72as_fmin_g0(av1_s72as_fmax_g0(v, 0.0f), 1.0f));
}

/* 0x00349910 (56 B) */
s32 av1_s72as_00349910(f32 v) {
    av1_s72as_0034f4c8_ext(av1_s72as_fmin_g0(av1_s72as_fmax_g0(v, 0.0f), 1.0f));
    return 1;
}

/* 0x0034c328 (60 B) */
f32 av1_s72as_0034c328(const u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return 0.0f;
    }
#endif
    return av1_s72as_fmin_g0(av1_s72as_fmax_g0((f32)(*(const s8 *)(self + 0x0c)) * 0.01f, 0.0f), 1.0f);
}

/* 0x0034c368 (60 B) */
f32 av1_s72as_0034c368(const u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return 0.0f;
    }
#endif
    return av1_s72as_fmin_g0(av1_s72as_fmax_g0((f32)(*(const s8 *)(self + 0x0d)) * 0.01f, 0.0f), 1.0f);
}

/* 0x0035a580 (60 B) */
s32 av1_s72as_0035a580(u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return -1;
    }
#endif
    if (av1_s72as_0035a4e0_b_ext(self) == 0) {
        return -1;
    }
    if (self[0x6c] != 0U) {
#if !defined(__mips__)
        return av1_s72as_rd_s32_g0(self, 0x70);
#else
        return *(s32 *)(self + 0x70);
#endif
    }
    return -1;
}

/* 0x003537f0 (68 B) */
void av1_s72as_003537f0(u8 *self, f32 v) {
#if defined(__mips__)
    const u8 *vt;
    s16 off;
    void (*fn)(void *);
    *(f32 *)(self + 0x30) = av1_s72as_fmin_g0(av1_s72as_fmax_g0(v, 0.0f), 1.0f);
    vt = AV1_S72AS_RD_CPTR(self, 0x50);
    off = *(const s16 *)(vt + 0x48);
    fn = *(void (**)(void *))(vt + 0x4c);
    fn(self + off);
#else
    if (self == NULL) {
        return;
    }
    av1_s72as_wr_f32_g0(self, 0x30, av1_s72as_fmin_g0(av1_s72as_fmax_g0(v, 0.0f), 1.0f));
    {
        const u8 *vt = AV1_S72AS_RD_CPTR(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x48);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x4c);
            if (fn != NULL) {
                fn(self + off);
            }
        }
    }
#endif
}

/* 0x003541c8 (68 B) */
void av1_s72as_003541c8(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
#endif
    p = AV1_S72AS_RD_PTR(self, 0x48);
    while (p != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        av1_s72as_003539f8_ext(p);
        p = AV1_S72AS_RD_PTR(p, 0x4c);
    }
}

/* 0x00354210 (68 B) */
void av1_s72as_00354210(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
#endif
    p = AV1_S72AS_RD_PTR(self, 0x48);
    while (p != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        av1_s72as_00353a40_ext(p);
        p = AV1_S72AS_RD_PTR(p, 0x4c);
    }
}

/* 0x0034fc18 (72 B) */
s32 av1_s72as_0034fc18(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return 1;
    }
#endif
    p = AV1_S72AS_RD_PTR(self, 0x14);
    while (p != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        av1_s72as_0034f6c8_ext(p);
        p = AV1_S72AS_RD_PTR(p, 0x28);
    }
    return 1;
}

/* 0x0034fc60 (72 B) */
s32 av1_s72as_0034fc60(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return 1;
    }
#endif
    p = AV1_S72AS_RD_PTR(self, 0x14);
    while (p != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        av1_s72as_0034f6f8_ext(p);
        p = AV1_S72AS_RD_PTR(p, 0x28);
    }
    return 1;
}

/* 0x00353480 (76 B) */
void av1_s72as_00353480(u8 *self) {
#if defined(__mips__)
    if (*(s32 *)(self + 0x1c) == 1) {
        const u8 *vt;
        s16 off;
        s32 (*fn)(void *);
        av1_s72as_00352f70_ext(self, 0);
        vt = AV1_S72AS_RD_CPTR(self, 0x50);
        off = *(const s16 *)(vt + 0x60);
        fn = *(s32 (**)(void *))(vt + 0x64);
        fn(self + off);
    }
#else
    if (self != NULL && av1_s72as_rd_s32_g0(self, 0x1c) == 1) {
        const u8 *vt;
        av1_s72as_00352f70_ext(self, 0);
        vt = AV1_S72AS_RD_CPTR(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x60);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x64);
            if (fn != NULL) {
                fn(self + off);
            }
        }
    }
#endif
}

/* 0x00354528 (76 B) */
void av1_s72as_00354528(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
#endif
    while ((p = AV1_S72AS_RD_PTR(self, 0x48)) != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        av1_s72as_00354110_ext(self, p);
    }
}

/* 0x003664c0 (76 B) */
void av1_s72as_003664c0(u8 *self, const void *item) {
    s32 i;
#if !defined(__mips__)
    s32 n;
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
    n = av1_s72as_rd_s32_g0(self, 4);
    if (n <= 0) {
        return;
    }
    for (i = 0; i < n && steps < 4096U; i++, steps++) {
        u8 *arr = AV1_S72AS_RD_PTR(self, 0);
        if (arr == NULL) {
            return;
        }
        if (AV1_S72AS_RD_PTR(arr, i * 4) == NULL) {
            AV1_S72AS_WR_PTR32(arr, i * 4, item);
            return;
        }
    }
#else
    Av1S72AsConstPtrVec *vec = (Av1S72AsConstPtrVec *)self;
    for (i = 0; i < vec->n; i++) {
        if (vec->arr[i] == NULL) {
            vec->arr[i] = item;
            return;
        }
    }
#endif
}

/* 0x00352408 (80 B) */
u8 *av1_s72as_00352408(u8 *self, u8 *node) {
#if !defined(__mips__)
    u32 steps = 0U;
    (void)self;
    while (node != NULL) {
        if (steps++ >= 4096U) {
            return NULL;
        }
        if (av1_s72as_00353600_ext(node) != 0 && av1_s72as_00353aa0_ext(node) == 0) {
            return node;
        }
        node = AV1_S72AS_RD_PTR(node, 0x4c);
    }
    return node;
#else
    (void)self;
    for (; node != NULL; node = *(u8 **)(node + 0x4c)) {
        if (av1_s72as_00353600_ext(node) == 0) {
            continue;
        }
        if (av1_s72as_00353aa0_ext(node) == 0) {
            break;
        }
    }
    return node;
#endif
}

/* 0x00365dd8 (80 B) */
void *av1_s72as_00365dd8(u8 *self, s32 idx) {
    Av1S72AsPtrVec *vec;
#if !defined(__mips__)
    s32 cnt;
    u8 *arr;
    if (self == NULL || idx < 0) {
        return NULL;
    }
    vec = (Av1S72AsPtrVec *)AV1_S72AS_RD_PTR(self, 0x20);
    if (vec == NULL) {
        return NULL;
    }
    cnt = av1_s72as_rd_s32_g0(vec, 4);
    if (idx >= cnt) {
        return NULL;
    }
    arr = AV1_S72AS_RD_PTR(vec, 0);
    if (arr == NULL) {
        return NULL;
    }
    return AV1_S72AS_RD_PTR(arr, idx * 4);
#else
    if (idx < 0 || (vec = *(Av1S72AsPtrVec **)(self + 0x20), idx >= vec->cnt)) {
        return NULL;
    }
    return *av1_s72as_vec_at_ptr_g0(vec, idx);
#endif
}

/* 0x00353e78 (84 B) */
s32 av1_s72as_00353e78(u8 *self) {
    u8 *p;
    s32 cnt = 0;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return 0;
    }
#endif
    p = AV1_S72AS_RD_PTR(self, 0x48);
    while (p != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        if (av1_s72as_00353600_ext(p) != 0) {
            cnt++;
        }
        p = AV1_S72AS_RD_PTR(p, 0x4c);
    }
    return cnt;
}

/* 0x0035a248 (84 B) */
void av1_s72as_0035a248(u8 *self, u32 flags) {
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    av1_s72as_0035a5c0_ext(self, 0.0f);
    av1_s72as_00359270_ext(AV1_S72AS_RD_PTR(self, 0), self + 4);
    if ((flags & 1U) != 0U) {
        av1_s72as_0021d2b8_ext(self);
    }
}

/* 0x0035a888 (84 B) */
s32 av1_s72as_0035a888(f32 v) {
    s32 iv = (s32)(av1_s72as_fmin_g0(av1_s72as_fmax_g0(v, 0.0f), 1.0f) * 0.707106769f * 16383.0f);
    iv = av1_s72as_pmaxw_g0(iv, 0);
    return av1_s72as_pminw_g0(iv, 16383);
}

/* 0x003634e0 (84 B) */
void av1_s72as_003634e0(u8 *self) {
    s32 st;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    st = av1_s72as_rd_s32_g0(self, 0x20);
    if (st == 1 || st == 4) {
        av1_s72as_00363700_ext(AV1_S72AS_RD_PTR(self, 0x18));
    }
    AV1_S72AS_WR_PTR32(self, 0x18, NULL);
#else
    st = *(s32 *)(self + 0x20);
    if (st == 1) {
        av1_s72as_00363700_ext(AV1_S72AS_RD_PTR(self, 0x18));
    } else if (st == 4) {
        av1_s72as_00363700_ext(AV1_S72AS_RD_PTR(self, 0x18));
    }
    *(u32 *)(self + 0x18) = 0U;
#endif
}

/* 0x003651b8 (84 B) */
void av1_s72as_003651b8(u8 *self) {
#if defined(__mips__)
    const u8 *vt = AV1_S72AS_RD_CPTR(self, 4);
    s16 off = *(const s16 *)(vt + 0x28);
    s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x2c);
    if (fn(self + off) != 0) {
        av1_s72as_0023e978_ext(self + 8, 0);
    } else {
        av1_s72as_0023e978_ext(self + 8, 2);
    }
#else
    if (self == NULL) {
        return;
    }
    {
        const u8 *vt = AV1_S72AS_RD_CPTR(self, 4);
        s32 res = 0;
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x28);
            s32 (*fn)(void *) = (s32 (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x2c);
            if (fn != NULL) {
                res = fn(self + off);
            }
        }
        av1_s72as_0023e978_ext(self + 8, (res != 0) ? 0 : 2);
    }
#endif
}

/* 0x0034c2c8 (92 B) */
f32 av1_s72as_0034c2c8(const u8 *self) {
    f32 r = av1_s72as_00331598_ext();
    s32 a;
    s32 b;
#if !defined(__mips__)
    if (self == NULL) {
        return 0.0f;
    }
#endif
    a = *(const s8 *)(self + 0x0a);
    b = *(const s8 *)(self + 0x0b);
    return ((f32)a + (r * (f32)(b - a))) * 0.25f;
}

/* 0x003524d8 (92 B) */
s32 av1_s72as_003524d8(u8 *self, u8 *node) {
    u8 *cur = av1_s72as_00352408(self, node);
    s32 cnt = 0;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (cur != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            break;
        }
#endif
        cnt++;
        cur = (u8 *)av1_s72as_00352458_ext(self, cur);
    }
    return cnt;
}

/* 0x00353c40 (92 B) */
void av1_s72as_00353c40(u8 *self) {
#if defined(__mips__)
    const u8 *vt = AV1_S72AS_RD_CPTR(self, 0x50);
    s16 off0 = *(const s16 *)(vt + 0x48);
    void (*fn0)(void *) = *(void (**)(void *))(vt + 0x4c);
    const u8 *vt1;
    s16 off1;
    void (*fn1)(void *);
    const u8 *vt2;
    s16 off2;
    void (*fn2)(void *);
    fn0(self + off0);
    vt1 = AV1_S72AS_RD_CPTR(self, 0x50);
    off1 = *(const s16 *)(vt1 + 0x50);
    fn1 = *(void (**)(void *))(vt1 + 0x54);
    fn1(self + off1);
    vt2 = AV1_S72AS_RD_CPTR(self, 0x50);
    off2 = *(const s16 *)(vt2 + 0x58);
    fn2 = *(void (**)(void *))(vt2 + 0x5c);
    fn2(self + off2);
#else
    if (self == NULL) {
        return;
    }
    {
        const u8 *vt = AV1_S72AS_RD_CPTR(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x48);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x4c);
            if (fn != NULL) { fn(self + off); }
        }
        vt = AV1_S72AS_RD_CPTR(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x50);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x54);
            if (fn != NULL) { fn(self + off); }
        }
        vt = AV1_S72AS_RD_CPTR(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x58);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x5c);
            if (fn != NULL) { fn(self + off); }
        }
    }
#endif
}

/* 0x00349280 (100 B) */
void av1_s72as_00349280(u8 *self) {
#if defined(__mips__)
    u8 *obj;
    av1_s72as_00349470_ext(self, 0);
    av1_s72as_0034de18_ext(self + 0xc8);
    av1_s72as_0034b978_ext(self);
    av1_s72as_003555a8_ext();
    obj = AV1_S72AS_RD_PTR(self, 0x17c);
    if (obj != NULL) {
        const u8 *vt = AV1_S72AS_RD_CPTR(obj, 0x20);
        s16 off = *(const s16 *)(vt + 0x18);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x1c);
        fn(obj + off);
    }
    *(u32 *)(self + 0x17c) = 0U;
#else
    u8 *obj;
    if (self == NULL) {
        return;
    }
    av1_s72as_00349470_ext(self, 0);
    av1_s72as_0034de18_ext(self + 0xc8);
    av1_s72as_0034b978_ext(self);
    av1_s72as_003555a8_ext();
    obj = AV1_S72AS_RD_PTR(self, 0x17c);
    if (obj != NULL) {
        const u8 *vt = AV1_S72AS_RD_CPTR(obj, 0x20);
        if (vt != NULL) {
            s16 off = av1_s72as_rd_s16_g0(vt, 0x18);
            void (*fn)(void *) = (void (*)(void *))(av1_s72as_uptr)av1_s72as_ptr_read(vt, 0x1c);
            if (fn != NULL) { fn(obj + off); }
        }
    }
    AV1_S72AS_WR_PTR32(self, 0x17c, NULL);
#endif
}

/* 0x00352d58 (100 B) */
void av1_s72as_00352d58(u8 *self) {
#if !defined(__mips__)
    f32 abs_v;
    if (self == NULL) {
        return;
    }
    av1_s72as_00353ab0_ext(self);
    abs_v = av1_s72as_fabsf_g0(av1_s72as_rd_f32_g0(self, 0xb8));
    if (abs_v < 1.0e-7f) {
        av1_s72as_wr_f32_g0(self, 0xb8, av1_s72as_0034c3a8_ext(av1_s72as_rd_u32_g0(self, 4)));
    }
#else
    u32 c;
    av1_s72as_00353ab0_ext(self);
    c = (u8)(av1_s72as_fabsf_g0(*(f32 *)(self + 0xb8)) < 1.0e-7f);
    if (c & 0xffU) {
        *(f32 *)(self + 0xb8) = av1_s72as_0034c3a8_ext(*(u32 *)(self + 4));
    }
#endif
}

/* 0x00354400 (100 B) */
u8 *av1_s72as_00354400(u8 *self, void *key, u8 *cur) {
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return NULL;
    }
#endif
    if (cur == NULL) {
        cur = AV1_S72AS_RD_PTR(self, 0x48);
    } else {
        cur = AV1_S72AS_RD_PTR(cur, 0x4c);
    }
    while (cur != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            return NULL;
        }
#endif
        if (key == NULL) {
            break;
        }
        if (key == av1_s72as_003535c0_ext(cur)) {
            break;
        }
        cur = AV1_S72AS_RD_PTR(cur, 0x4c);
    }
    return cur;
}

/* 0x00363670 (104 B) */
void av1_s72as_00363670(u8 *self) {
#if !defined(__mips__)
    u8 *node;
    u8 *head;
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
    node = AV1_S72AS_RD_PTR(self, 4);
    head = AV1_S72AS_RD_PTR(self, 0);
    AV1_S72AS_WR_PTR32(self, 4, (node != NULL) ? AV1_S72AS_RD_PTR(node, 0x0c) : NULL);
    if (head != NULL) {
        node = AV1_S72AS_RD_PTR(self, 4);
        while (node != NULL) {
            if (steps++ >= 4096U) {
                break;
            }
            if (av1_s72as_003811d0_ext((const char *)AV1_S72AS_RD_PTR(node, 0),
                                       (const char *)AV1_S72AS_RD_PTR(self, 0)) == 0) {
                break;
            }
            node = AV1_S72AS_RD_PTR(node, 0x0c);
            AV1_S72AS_WR_PTR32(self, 4, node);
            node = AV1_S72AS_RD_PTR(self, 4);
        }
    }
#else
    Av1S72AsNameList *lst = (Av1S72AsNameList *)self;
    lst->head = lst->head->next;
    if (lst->name != NULL) {
        while (lst->head != NULL && av1_s72as_003811d0_ext(lst->head->name, lst->name) != 0) {
            lst->head = lst->head->next;
        }
    }
#endif
}

/* 0x0034c250 (116 B) */
f32 av1_s72as_0034c250(const u8 *self) {
    f32 r = av1_s72as_00331598_ext();
    s32 a;
    s32 b;
#if !defined(__mips__)
    if (self == NULL) {
        return 0.0f;
    }
#endif
    a = *(const s8 *)(self + 0x08);
    b = *(const s8 *)(self + 0x09);
    return av1_s72as_fmin_g0(av1_s72as_fmax_g0(((f32)a + (r * (f32)(b - a))) * 0.01f, 0.0f), 1.0f);
}

/* 0x0034f940 (120 B) */
s32 av1_s72as_0034f940(u8 *self, s32 pitch) {
    s32 v;
#if !defined(__mips__)
    if (self == NULL) {
        return 0;
    }
    if (pitch == -1) {
        u8 *sub = AV1_S72AS_RD_PTR(self, 0x18);
        av1_s72as_wr_s32_g0(self, 0x10, (sub != NULL) ? av1_s72as_rd_s32_g0(sub, 0x0c) : 0);
    } else {
        av1_s72as_wr_s32_g0(self, 0x10, pitch);
    }
    v = av1_s72as_pminw_g0(av1_s72as_pmaxw_g0((s32)((u32)av1_s72as_rd_s32_g0(self, 0x10) << 12) / 48000, 0), 16383);
    if (self[0] != 0U) {
        return 1;
    }
    {
        u8 *sub = AV1_S72AS_RD_PTR(self, 0x18);
        return av1_s72as_00358950_ext(sub != NULL ? av1_s72as_rd_u32_g0(sub, 0) : 0U, av1_s72as_rd_u32_g0(self, 0x20), v);
    }
#else
    if (pitch == -1) {
        *(s32 *)(self + 0x10) = *(s32 *)(*(u8 **)(self + 0x18) + 0x0c);
    } else {
        *(s32 *)(self + 0x10) = pitch;
    }
    if (self[0] != 0U) {
        return 1;
    } else {
        v = av1_s72as_pminw_g0(av1_s72as_pmaxw_g0((*(s32 *)(self + 0x10) << 12) / 48000, 0), 16383);
        return av1_s72as_00358950_ext(**(u32 **)(self + 0x18), *(u32 *)(self + 0x20), v);
    }
#endif
}

/* 0x003660b8 (132 B) */
void av1_s72as_003660b8(const u8 *self, f32 x, f32 y, s32 *ox, s32 *oy) {
    f32 scale;
    f32 dx;
    f32 dy;
    s32 ix;
    s32 iy;
#if !defined(__mips__)
    {
        f64 sx;
        f64 sy;
        if (self == NULL || ox == NULL || oy == NULL) {
            return;
        }
        scale = av1_s72as_rd_f32_g0(self, 0x14);
        dx = x - av1_s72as_rd_f32_g0(self, 0x00);
        dy = y - av1_s72as_rd_f32_g0(self, 0x04);
        sx = (f64)dx * (f64)scale;
        if (!(sx >= 0.0)) {
            ix = -1;
        } else if (sx >= 2147483647.0) {
            ix = 2147483647;
        } else {
            ix = (s32)sx;
        }
        av1_s72as_wr_s32_g0((void *)(uintptr_t)ox, 0, ix);
        if (ix < 0) {
            av1_s72as_wr_s32_g0((void *)(uintptr_t)ox, 0, 0);
        } else {
            s32 lim = av1_s72as_rd_s32_g0(self, 0x18);
            if (ix >= lim) {
                av1_s72as_wr_s32_g0((void *)(uintptr_t)ox, 0, lim - 1);
            }
        }
        sy = (f64)dy * (f64)av1_s72as_rd_f32_g0(self, 0x14);
        if (!(sy >= 0.0)) {
            iy = -1;
        } else if (sy >= 2147483647.0) {
            iy = 2147483647;
        } else {
            iy = (s32)sy;
        }
        av1_s72as_wr_s32_g0((void *)(uintptr_t)oy, 0, iy);
        if (iy < 0) {
            av1_s72as_wr_s32_g0((void *)(uintptr_t)oy, 0, 0);
        } else {
            s32 lim = av1_s72as_rd_s32_g0(self, 0x1c);
            if (iy >= lim) {
                av1_s72as_wr_s32_g0((void *)(uintptr_t)oy, 0, lim - 1);
            }
        }
    }
#else
    scale = *(const f32 *)(self + 0x14);
    dx = x - *(const f32 *)(self + 0x00);
    dy = y - *(const f32 *)(self + 0x04);
    ix = (s32)(dx * scale);
    *ox = ix;
    if (ix < 0) {
        *ox = 0;
    } else {
        s32 lim = *(const s32 *)(self + 0x18);
        if (ix >= lim) {
            *ox = lim - 1;
        }
    }
    iy = (s32)(dy * *(const f32 *)(self + 0x14));
    *oy = iy;
    if (iy < 0) {
        *oy = 0;
    } else {
        s32 lim = *(const s32 *)(self + 0x1c);
        if (iy >= lim) {
            *oy = lim - 1;
        }
    }
#endif
}

/* 0x003525a8 (144 B) */
u8 *av1_s72as_003525a8(u8 *self, s32 unused, u8 *node) {
    s32 cnt;
    s32 idx;
    u8 *cur;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    (void)unused;
    cnt = av1_s72as_003524d8(self, node);
    if (cnt == 0) {
        return NULL;
    }
    idx = av1_s72as_00384098_ext() % cnt;
    cur = av1_s72as_00352408(self, node);
    while (cur != NULL) {
#if !defined(__mips__)
        if (steps++ >= 4096U) {
            return NULL;
        }
#endif
        if (--idx == -1) {
            return cur;
        }
        cur = (u8 *)av1_s72as_00352458_ext(self, cur);
    }
    return NULL;
}
