#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7 GameCore/Cutscene (-G0 -mno-split-addresses -fno-common). */

typedef struct {
    u32 f0;
    u8 f4;
} Av1S7MnoG421AE0;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Av1S7MnoG421AE8;

#if !defined(__mips__)
#include <string.h>

typedef struct { u64 lo, hi; } av1_s7gc_mno_u128;

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S7MnoPtrSlot;

enum { AV1_S7M_PTR_TAB_CAP = 256 };
static Av1S7MnoPtrSlot av1_s7gc_mno_ptr_tab[AV1_S7M_PTR_TAB_CAP];
static u32 av1_s7gc_mno_ptr_next = 0U;

static inline u8 *av1_s7gc_mno_rd_ptr32(const void *base, s32 off) {
    uintptr_t key;
    u32 lo32;
    void *vp;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo32, (const u8 *)base + off, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S7M_PTR_TAB_CAP; i++) {
        if (av1_s7gc_mno_ptr_tab[i].used != 0U &&
            av1_s7gc_mno_ptr_tab[i].key == key &&
            av1_s7gc_mno_ptr_tab[i].lo32 == lo32) {
            return av1_s7gc_mno_ptr_tab[i].val;
        }
    }
    if (lo32 == 0U) {
        return NULL;
    }
    memcpy(&vp, (const u8 *)base + off, sizeof(vp));
    return (u8 *)vp;
}
static inline void av1_s7gc_mno_wr_ptr32(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S7M_PTR_TAB_CAP; i++) {
        if (av1_s7gc_mno_ptr_tab[i].used != 0U && av1_s7gc_mno_ptr_tab[i].key == key) {
            av1_s7gc_mno_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s7gc_mno_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S7M_PTR_TAB_CAP; i++) {
        if (av1_s7gc_mno_ptr_tab[i].used == 0U) {
            av1_s7gc_mno_ptr_tab[i].key = key;
            av1_s7gc_mno_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s7gc_mno_ptr_tab[i].lo32 = lo32;
            av1_s7gc_mno_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s7gc_mno_ptr_tab[av1_s7gc_mno_ptr_next].key = key;
    av1_s7gc_mno_ptr_tab[av1_s7gc_mno_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s7gc_mno_ptr_tab[av1_s7gc_mno_ptr_next].lo32 = lo32;
    av1_s7gc_mno_ptr_tab[av1_s7gc_mno_ptr_next].used = 1U;
    av1_s7gc_mno_ptr_next = (av1_s7gc_mno_ptr_next + 1U) & (u32)(AV1_S7M_PTR_TAB_CAP - 1);
}
static inline s16 av1_s7gc_mno_rd_s16(const void *base, s32 off) {
    s16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
typedef void (*Av1S7MnoVoid0Fn)(void *self);
typedef void *(*Av1S7MnoPtr1Fn)(void *self, s32 a1);
typedef s32 (*Av1S7MnoRet0Fn)(void *self);
typedef s32 (*Av1S7MnoRet1Fn)(void *self, u32 a1);
typedef s32 (*Av1S7MnoRet2Fn)(void *self, u32 a1, s32 a2);
typedef s32 (*Av1S7MnoRet2PFn)(void *self, s32 a1, s32 *a2);
typedef s32 (*Av1S7MnoInt1PFn)(void *self, void *a1);
typedef s32 (*Av1S7MnoInt2PFn)(void *self, void *a1, s32 a2);
typedef void (*Av1S7MnoRaw2Fn)(void *a0, void *a1);
static inline Av1S7MnoVoid0Fn av1_s7gc_mno_rdfn_v0(const void *vt, s32 off) {
    Av1S7MnoVoid0Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoPtr1Fn av1_s7gc_mno_rdfn_p1(const void *vt, s32 off) {
    Av1S7MnoPtr1Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoRet0Fn av1_s7gc_mno_rdfn_r0(const void *vt, s32 off) {
    Av1S7MnoRet0Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoRet1Fn av1_s7gc_mno_rdfn_r1(const void *vt, s32 off) {
    Av1S7MnoRet1Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoRet2Fn av1_s7gc_mno_rdfn_r2(const void *vt, s32 off) {
    Av1S7MnoRet2Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoRet2PFn av1_s7gc_mno_rdfn_r2p(const void *vt, s32 off) {
    Av1S7MnoRet2PFn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoInt1PFn av1_s7gc_mno_rdfn_i1p(const void *vt, s32 off) {
    Av1S7MnoInt1PFn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoInt2PFn av1_s7gc_mno_rdfn_i2p(const void *vt, s32 off) {
    Av1S7MnoInt2PFn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7MnoRaw2Fn av1_s7gc_mno_rdfn_raw2(const void *vt, s32 off) {
    Av1S7MnoRaw2Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
#define AV1_S7M_RD_PTR(b, o)       av1_s7gc_mno_rd_ptr32((b), (o))
#define AV1_S7M_WR_PTR(b, o, v)    av1_s7gc_mno_wr_ptr32((b), (o), (v))
#define AV1_S7M_RD_S16(b, o)       av1_s7gc_mno_rd_s16((b), (o))
#define AV1_S7M_VCALL_V0(vt, o)    (av1_s7gc_mno_rdfn_v0((vt), (o)))
#define AV1_S7M_VCALL_P1(vt, o)    (av1_s7gc_mno_rdfn_p1((vt), (o)))
#define AV1_S7M_VCALL_R0(vt, o)    (av1_s7gc_mno_rdfn_r0((vt), (o)))
#define AV1_S7M_VCALL_R1(vt, o)    (av1_s7gc_mno_rdfn_r1((vt), (o)))
#define AV1_S7M_VCALL_R2(vt, o)    (av1_s7gc_mno_rdfn_r2((vt), (o)))
#define AV1_S7M_VCALL_R2P(vt, o)   (av1_s7gc_mno_rdfn_r2p((vt), (o)))
#define AV1_S7M_VCALL_I1P(vt, o)   (av1_s7gc_mno_rdfn_i1p((vt), (o)))
#define AV1_S7M_VCALL_I2P(vt, o)   (av1_s7gc_mno_rdfn_i2p((vt), (o)))
#define AV1_S7M_VCALL_RAW2(vt, o)  (av1_s7gc_mno_rdfn_raw2((vt), (o)))
#else
typedef unsigned int av1_s7gc_mno_u128 __attribute__((mode(TI)));
typedef void (*Av1S7MnoVoid0Fn)(void *self);
typedef void *(*Av1S7MnoPtr1Fn)(void *self, s32 a1);
typedef s32 (*Av1S7MnoRet0Fn)(void *self);
typedef s32 (*Av1S7MnoRet1Fn)(void *self, u32 a1);
typedef s32 (*Av1S7MnoRet2Fn)(void *self, u32 a1, s32 a2);
typedef s32 (*Av1S7MnoRet2PFn)(void *self, s32 a1, s32 *a2);
typedef s32 (*Av1S7MnoInt1PFn)(void *self, void *a1);
typedef s32 (*Av1S7MnoInt2PFn)(void *self, void *a1, s32 a2);
typedef void (*Av1S7MnoRaw2Fn)(void *a0, void *a1);
#define AV1_S7M_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S7M_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S7M_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S7M_VCALL_V0(vt, o)    (*(Av1S7MnoVoid0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_P1(vt, o)    (*(Av1S7MnoPtr1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_R0(vt, o)    (*(Av1S7MnoRet0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_R1(vt, o)    (*(Av1S7MnoRet1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_R2(vt, o)    (*(Av1S7MnoRet2Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_R2P(vt, o)   (*(Av1S7MnoRet2PFn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_I1P(vt, o)   (*(Av1S7MnoInt1PFn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_I2P(vt, o)   (*(Av1S7MnoInt2PFn *)((const u8 *)(vt) + (o)))
#define AV1_S7M_VCALL_RAW2(vt, o)  (*(Av1S7MnoRaw2Fn *)((const u8 *)(vt) + (o)))
#endif

typedef struct {
    av1_s7gc_mno_u128 q[11];
} Av1S7MnoSlot;

extern u8 *av1_s7gc_g_00421628;
extern u8 *av1_s7gc_g_00421f38;
extern u8 *av1_s7gc_g_0042a8f8;
extern u32 av1_s7gc_g_0042c820;
extern u32 av1_s7gc_g_0042c824;
extern u32 av1_s7gc_g_0042c8a0;
extern u32 av1_s7gc_g_0042c8a4;
extern u32 av1_s7gc_g_0042c990;
extern u32 av1_s7gc_g_0042c994;

extern void av1_s7gc_c_00122ed8_vi(void *, s32);
extern void av1_s7gc_c_00122ee0_vi(void *, s32);
extern void av1_s7gc_c_00122ee8_viii(void *, s32, s32, s32);
extern void av1_s7gc_c_0012da80_vi(s32);
extern void av1_s7gc_c_00138ac0_v0(void);
extern s32 av1_s7gc_c_0013fed0_i(void *);
extern u32 av1_s7gc_c_001404b0_up(void *);
extern s32 av1_s7gc_c_00140670_ips(void *, s32);
extern void av1_s7gc_c_00140840_vpi(void *, u32);
extern void av1_s7gc_c_00141180_vp(void *);
extern s32 av1_s7gc_c_001415f8_ippp(void *, void *, void *);
extern s32 av1_s7gc_c_001415f8_ipuu(void *, u32, u32);
extern s32 av1_s7gc_c_00141638_ipuu(void *, u32, u32);
extern s32 av1_s7gc_c_001438d0_i(void *);
extern void av1_s7gc_c_00143928_vpi(void *, s32);
extern s32 av1_s7gc_c_00143df0_ipi(void *, s32);
extern void av1_s7gc_c_0014f450_p(void *);
extern s32 av1_s7gc_c_001847c0_ip(void *);
extern u32 av1_s7gc_c_002c72c8_iuu(s32, u32);
extern void av1_s7gc_c_0030d298_v0(void);

typedef struct {
    u8 pad0[0x34];
    u32 f34[1];
} Av1S7Gc122EE8;

void av1_s7gc_001059d0(u8 *a0, f32 f1) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0030d298_v0();
    *(f32 *)(a0 + 0x564) = *(f32 *)(a0 + 0x560) + f1;
}

void av1_s7gc_0011d4a0(u8 *a0) {
    u8 *vt = AV1_S7M_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (a0 == NULL || vt == NULL || AV1_S7M_VCALL_R0(vt, 0x35c) == NULL) {
        return;
    }
#endif
    if (AV1_S7M_VCALL_R0(vt, 0x35c)(a0 + AV1_S7M_RD_S16(vt, 0x358)) != 0) {
        u8 *vt2 = AV1_S7M_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt2 == NULL || AV1_S7M_VCALL_V0(vt2, 0x50c) == NULL) {
            return;
        }
#endif
        AV1_S7M_VCALL_V0(vt2, 0x50c)(a0 + AV1_S7M_RD_S16(vt2, 0x508));
    }
}

void av1_s7gc_00122ee8(Av1S7Gc122EE8 *a0, s32 a1, u32 a2, s32 a3) {
#if !defined(__mips__)
    if (a0 == NULL || a1 < 0) {
        return;
    }
#endif
    if (a1 != 8 || a3 == 0) {
        a0->f34[a1] = a2;
        *((u8 *)a0 + a1 + 0xa0) = (u8)a3;
    }
}

void av1_s7gc_00124280(u8 *a0) {
    u8 *p = av1_s7gc_g_00421f38;
#if !defined(__mips__)
    if (a0 == NULL || p == NULL) {
        return;
    }
#endif
    *(u32 *)(a0 + 0xb8) = 0U;
    av1_s7gc_c_0012da80_vi(*(s32 *)(p + 0x38d8));
}

void av1_s7gc_00136f88(u8 *a0) {
    u8 *p = AV1_S7M_RD_PTR(a0, 0x38c8);
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL || p == NULL) {
        return;
    }
#endif
    vt = AV1_S7M_RD_PTR(p, 8);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7M_VCALL_V0(vt, 0x14) == NULL || AV1_S7M_RD_PTR(a0, 0x21c) == NULL) {
        return;
    }
#endif
    AV1_S7M_VCALL_V0(vt, 0x14)(p + AV1_S7M_RD_S16(vt, 0x10));
    *(u32 *)(AV1_S7M_RD_PTR(a0, 0x21c) + 0x1c) = 0U;
}

void av1_s7gc_00138a88(u8 *a0, s32 a1, u8 a2, u8 a3) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    *(u8 *)(a0 + 0x222) = a2;
    *(u8 *)(a0 + 0x223) = a3;
    *(u8 *)(a0 + 0x221) = (u8)a1;
    if (a1 != 0) {
        *(u8 *)(a0 + 0x220) = 1U;
    } else {
        av1_s7gc_c_00138ac0_v0();
    }
}

void av1_s7gc_0013e068(u8 *a0, f32 f1, s32 a1, f32 f2, s32 a2) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    if (a1 != 0 || a2 != 0) {
        *(u32 *)(a0 + 0x392c) = 0U;
        if (a1 != 0) {
            *(u32 *)(a0 + 0x392c) = 1U;
        }
        if (a2 != 0) {
            *(u32 *)(a0 + 0x392c) |= 8U;
        }
        *(f32 *)(a0 + 0x3930) = f1;
        *(f32 *)(a0 + 0x3934) = f2;
    }
}

s32 av1_s7gc_0013fed8(u8 *a0) {
    s32 r = av1_s7gc_c_0013fed0_i(a0);
    u8 *p = AV1_S7M_RD_PTR(a0, 0x391c);
    if (p != NULL) {
        u8 *vt = AV1_S7M_RD_PTR(p, 0x18);
#if !defined(__mips__)
        if (vt == NULL || AV1_S7M_VCALL_R0(vt, 0x1c) == NULL) {
            return r;
        }
#endif
        r += AV1_S7M_VCALL_R0(vt, 0x1c)(p + AV1_S7M_RD_S16(vt, 0x18));
    }
    return r;
}

u8 *av1_s7gc_001430f8(void *a0, u32 a1, u8 *a2, u8 *a3) {
    u32 i;
    (void)a0;
#if !defined(__mips__)
    if (a2 == NULL || a3 == NULL) {
        return NULL;
    }
#endif
    for (i = 0U; i < a1; i++) {
        if (*(s32 *)(a3 + 0x160) == *(s32 *)(a2 + 0x10)) {
            return a2;
        }
        a2 += 0x40;
    }
    return NULL;
}

u8 *av1_s7gc_00143130(void *a0, u32 a1, u8 *a2, u8 *a3) {
    u32 i;
    (void)a0;
#if !defined(__mips__)
    if (a2 == NULL || a3 == NULL) {
        return NULL;
    }
#endif
    for (i = 0U; i < a1; i++) {
        if (*(s32 *)(a3 + 0x160) == *(s32 *)a2) {
            return a2;
        }
        a2 += *(s32 *)(a2 + 8) + 0x70;
    }
    return NULL;
}

u32 av1_s7gc_001438e0(void *a0, u8 *a1) {
    u32 mask = 0U;
    s32 i;
    u8 *p;
    (void)a0;
#if !defined(__mips__)
    if (a1 == NULL) {
        return 0U;
    }
#endif
    p = a1 + 0x490;
    for (i = 0; i < 3; i++) {
        if (p[i] != 0U) {
            mask |= (u32)(u8)(1U << i);
        }
    }
    return mask;
}

void av1_s7gc_00147808(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0014f450_p(a0);
    *(u8 *)(a0 + 0x538) = 0U;
    vt = AV1_S7M_RD_PTR(a0, 0x43c);
#if !defined(__mips__)
    if (vt == NULL) {
        return;
    }
#endif
    if (AV1_S7M_RD_PTR(vt, 0x48) != NULL) {
        AV1_S7M_VCALL_RAW2(vt, 0x48)(a0, a0 + 0x438);
    }
}

u32 *av1_s7gc_001514f0(u32 *a0, u32 a1) {
    u32 i;
    u32 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return NULL;
    }
#endif
    p = a0 + 1;
    *a0 = a1;
    for (i = 0U; i < 0x3fU; i++) {
        *p = 0U;
        p++;
    }
    a0[0x40] = 0x3fU;
    return a0;
}

void av1_s7gc_001154a0(u8 *a0) {
    u8 *s0;
    u8 *vt;
    s32 off;
#if !defined(__mips__)
    if (a0 == NULL || av1_s7gc_g_00421628 == NULL) {
        return;
    }
#endif
    s0 = AV1_S7M_RD_PTR(av1_s7gc_g_00421628, 0x51e0);
    vt = AV1_S7M_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (s0 == NULL || vt == NULL || AV1_S7M_VCALL_R0(vt, 0x3a4) == NULL) {
        return;
    }
#endif
    off = AV1_S7M_VCALL_R0(vt, 0x3a4)(a0 + AV1_S7M_RD_S16(vt, 0x3a0));
    s0 += off;
    *(s0 + 0x4d) = 0U;
    av1_s7gc_c_00141180_vp(AV1_S7M_RD_PTR(av1_s7gc_g_00421628, 0x51e0));
}

s32 av1_s7gc_00141878(u8 *a0) {
    s32 r;
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7M_RD_PTR(a0, 0x20) == NULL ||
        av1_s7gc_g_0042a8f8 == NULL || AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c) == NULL ||
        AV1_S7M_VCALL_R2(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100) == NULL) {
        return 0;
    }
#endif
    av1_s7gc_c_00140840_vpi(a0, *(u32 *)(AV1_S7M_RD_PTR(a0, 0x20) + 4));
    r = AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x90),
        *(u32 *)(a0 + 0x28));
    if (r != 0) {
        return r;
    }
    AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x10),
        0U);
    AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x18),
        0U);
    r = AV1_S7M_VCALL_R2(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x60),
        *(u32 *)(a0 + 0x3c), 0x48800);
    if (r != 0) {
        return r;
    }
    if (av1_s7gc_c_001415f8_ipuu(a0, *(u32 *)(a0 + 0x3c), *(u32 *)(a0 + 0x2c)) == 0) {
        return 7;
    }
    if (av1_s7gc_c_00141638_ipuu(a0, *(u32 *)(a0 + 0x3c), *(u32 *)(a0 + 0x30)) == 0) {
        return 7;
    }
    *(u32 *)(a0 + 0x18) = av1_s7gc_c_002c72c8_iuu(*(s32 *)(a0 + 0x1c) + *(s32 *)(AV1_S7M_RD_PTR(a0, 0x20) + 0x68), *(u32 *)(a0 + 0x18));
    *(u32 *)(a0 + 0x14) = 4U;
    return 0;
}

s32 av1_s7gc_00143b30(u8 *a0) {
    s32 buf[4];
    s32 i;
    u8 tried = 0U;
    u32 saved;
    s32 r = 0;
#if !defined(__mips__)
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    if (a0 == NULL || av1_s7gc_g_0042a8f8 == NULL ||
        AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94) == NULL ||
        AV1_S7M_VCALL_R0(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xe4) == NULL ||
        AV1_S7M_VCALL_R2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x2c) == NULL) {
        return 0;
    }
#endif
    saved = *(u32 *)(a0 + 0x28);
    for (i = 0; i < 3; i++) {
        s32 sz;
        s32 mult;
        av1_s7gc_c_00143928_vpi(a0, i);
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x90),
            *(u32 *)(a0 + 0x28));
        sz = av1_s7gc_c_00143df0_ipi(a0, i);
        buf[0] = sz;
        mult = AV1_S7M_VCALL_R0(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xe4)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xe0));
        r = AV1_S7M_VCALL_R2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x2c)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x28),
            buf[0] * mult, buf);
        if (r == 4 && !tried) {
            *(u32 *)(a0 + 0x28) = saved;
            return 4;
        }
        tried = 1U;
        if (r == 0) {
            *(u32 *)(a0 + 0x28) = saved;
            return 0;
        }
    }
    *(u32 *)(a0 + 0x28) = saved;
    return r;
}

s32 av1_s7gc_00143df0(void *a0, s32 a1) {
    s32 n;
#if !defined(__mips__)
    if (av1_s7gc_g_0042a8f8 == NULL || AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R2(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xec) == NULL) {
        return 0;
    }
#endif
    n = av1_s7gc_c_001438d0_i(a0);
    return AV1_S7M_VCALL_R2(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xec)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xe8),
        (u32)a1, n);
}

s32 av1_s7gc_0014a280(void *a0, u8 *a1, u32 a2, s32 a3, s32 a4) {
    (void)a0;
#if !defined(__mips__)
    if (a1 == NULL) {
        return 0;
    }
#endif
    if ((*(u32 *)a1 & av1_s7gc_g_0042c8a4) == av1_s7gc_g_0042c8a0) {
        return (s32)(a2 != 0U);
    }
    if ((*(u32 *)a1 & av1_s7gc_g_0042c994) == av1_s7gc_g_0042c990) {
        s32 kind = *(s32 *)(a1 + 0x268);
        if (kind == 0x24) {
            return 6;
        }
        if (av1_s7gc_c_001847c0_ip(a1) != 0xe) {
            if (a4 != 0) {
                switch (kind) {
                case 0x10:
                    return 2;
                case 0x23:
                    return 3;
                case 0x25:
                    return 4;
                case 0x26:
                    return 5;
                }
            } else {
                switch (kind) {
                case 0x23:
                    return 4;
                case 0x10:
                    return 5;
                case 0x25:
                    return 3;
                case 0x26:
                    return 2;
                }
            }
        }
    }
    if ((*(u32 *)a1 & av1_s7gc_g_0042c824) == av1_s7gc_g_0042c820) {
        if (*(s32 *)(a1 + 0x268) == 0xe) {
            return (a3 != 0) ? 7 : 0;
        }
        return 0;
    }
    return 0;
}

void av1_s7gc_00122f18(void *a0) {
    av1_s7gc_c_00122ed8_vi(a0, 1);
    av1_s7gc_c_00122ee0_vi(a0, 2);
    av1_s7gc_c_00122ee8_viii(a0, 0, 6, 0);
    av1_s7gc_c_00122ee8_viii(a0, 1, 5, 0);
    av1_s7gc_c_00122ee8_viii(a0, 2, 8, 0);
    av1_s7gc_c_00122ee8_viii(a0, 3, 7, 0);
    av1_s7gc_c_00122ee8_viii(a0, 8, 9, 0);
    av1_s7gc_c_00122ee8_viii(a0, 9, 6, 1);
    av1_s7gc_c_00122ee8_viii(a0, 10, 5, 1);
    av1_s7gc_c_00122ee8_viii(a0, 0xb, 8, 1);
    av1_s7gc_c_00122ee8_viii(a0, 0xc, 7, 1);
    av1_s7gc_c_00122ee8_viii(a0, 7, 0xe, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x11, 0xb, 0);
    av1_s7gc_c_00122ee8_viii(a0, 4, 10, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0xd, 10, 1);
    av1_s7gc_c_00122ee8_viii(a0, 5, 0xb, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0xe, 0xb, 1);
    av1_s7gc_c_00122ee8_viii(a0, 6, 0xc, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0xf, 0xc, 1);
    av1_s7gc_c_00122ee8_viii(a0, 0x10, 0xe, 1);
    av1_s7gc_c_00122ee8_viii(a0, 0x13, 0x10, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x18, 10, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x19, 0xb, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x1a, 0xc, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x17, 1, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x15, 3, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x14, 4, 0);
    av1_s7gc_c_00122ee8_viii(a0, 0x16, 2, 0);
}

s32 av1_s7gc_00141438(u8 *a0) {
    s32 ok = 1;
    s32 idx;
    Av1S7MnoSlot saved;
    s32 r;
#if !defined(__mips__)
    memset(&saved, 0, sizeof(saved));
    if (a0 == NULL || AV1_S7M_RD_PTR(a0, 0x2c) == NULL ||
        av1_s7gc_g_0042a8f8 == NULL || AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c) == NULL ||
        AV1_S7M_VCALL_P1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x9c) == NULL ||
        AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100) == NULL ||
        AV1_S7M_VCALL_I1P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa4) == NULL) {
        return 0;
    }
#endif
    idx = av1_s7gc_c_00140670_ips(a0, 99);
#if !defined(__mips__)
    if (idx < 0 || idx >= 0x19) {
        return 0;
    }
    memcpy(&saved, idx * (s32)sizeof(Av1S7MnoSlot) + AV1_S7M_RD_PTR(a0, 0x2c), sizeof(saved));
#else
    saved = *(Av1S7MnoSlot *)(idx * (s32)sizeof(Av1S7MnoSlot) + AV1_S7M_RD_PTR(a0, 0x2c));
#endif
    r = (s32)AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x90),
        *(u32 *)(a0 + 0x28));
    if (r != 0) {
        return r;
    }
    {
        u8 *buf;
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x10), 0);
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x18), 0);
        buf = (u8 *)AV1_S7M_VCALL_P1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x9c)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x98), 0x1140);
        r = AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x60), buf, 0x1140);
#if !defined(__mips__)
        memcpy((Av1S7MnoSlot *)AV1_S7M_RD_PTR(a0, 0x2c) + idx, &saved, sizeof(saved));
        if (buf == NULL) {
            return r;
        }
#else
        *((Av1S7MnoSlot *)AV1_S7M_RD_PTR(a0, 0x2c) + idx) = saved;
#endif
        if (r == 0) {
            ok = av1_s7gc_c_001415f8_ippp(a0, buf, buf + 0x10);
        }
        AV1_S7M_VCALL_I1P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa4)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa0), buf);
    }
    return (ok != 0) ? r : 7;
}

s32 av1_s7gc_00141678(u8 *a0) {
    Av1S7MnoSlot *base;
    void *f3c;
    s32 idx;
    Av1S7MnoSlot saved;
    s32 r;
#if !defined(__mips__)
    memset(&saved, 0, sizeof(saved));
    if (a0 == NULL || AV1_S7M_RD_PTR(a0, 0x2c) == NULL ||
        av1_s7gc_g_0042a8f8 == NULL || AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c) == NULL ||
        AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100) == NULL) {
        return 0;
    }
#endif
    base = (Av1S7MnoSlot *)AV1_S7M_RD_PTR(a0, 0x2c);
    f3c = AV1_S7M_RD_PTR(a0, 0x3c);
    idx = av1_s7gc_c_00140670_ips(a0, 99);
#if !defined(__mips__)
    if (idx < 0 || idx >= 0x19) {
        return 0;
    }
    memcpy(&saved, &base[idx], sizeof(saved));
#else
    saved = base[idx];
#endif
    r = (s32)AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x90),
        *(u32 *)(a0 + 0x28));
    if (r != 0) {
        return r;
    }
    AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x10), 0);
    AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x18), 0);
    r = AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x60), f3c, 0x1140);
    if (r != 0) {
        return r;
    }
#if !defined(__mips__)
    memcpy(&base[idx], &saved, sizeof(saved));
#else
    base[idx] = saved;
#endif
    if (av1_s7gc_c_001415f8_ippp(a0, f3c, base) == 0) {
        return 7;
    }
    {
        s32 idx2 = av1_s7gc_c_00140670_ips(a0, *(s32 *)base);
        Av1S7MnoSlot *p;
        *(u32 *)(a0 + 8) = av1_s7gc_c_001404b0_up(a0);
        p = base;
        do {
            u8 *pb = (u8 *)p;
            if (*(s32 *)(pb + 0x60) != 0 && *(s32 *)(pb + 0x3c) != 99) {
                u32 len = *(u32 *)(pb + 8);
                *(u32 *)(a0 + 8) += len + (((len ^ 0xfU) + 1U) & 0xfU);
            }
            p++;
        } while (p < base + 0x19);
        AV1_S7M_WR_PTR(a0, 0x20, base + idx2);
    }
    return r;
}

s32 av1_s7gc_00143538(u8 *a0, Av1S7MnoSlot *a1) {
    s32 ok = 1;
    s32 idx;
    Av1S7MnoSlot saved;
    s32 r;
#if !defined(__mips__)
    memset(&saved, 0, sizeof(saved));
    if (a0 == NULL || a1 == NULL || AV1_S7M_RD_PTR(a0, 0x2c) == NULL ||
        av1_s7gc_g_0042a8f8 == NULL || AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14) == NULL ||
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c) == NULL ||
        AV1_S7M_VCALL_P1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x9c) == NULL ||
        AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100) == NULL ||
        AV1_S7M_VCALL_I1P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa4) == NULL) {
        return 0;
    }
#endif
    idx = av1_s7gc_c_00140670_ips(a0, 99);
#if !defined(__mips__)
    if (idx < 0 || idx >= 0x19) {
        return 0;
    }
    memcpy(&saved, idx * (s32)sizeof(Av1S7MnoSlot) + AV1_S7M_RD_PTR(a0, 0x2c), sizeof(saved));
#else
    saved = *(Av1S7MnoSlot *)(idx * (s32)sizeof(Av1S7MnoSlot) + AV1_S7M_RD_PTR(a0, 0x2c));
#endif
    r = (s32)AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x94)(
        av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x90),
        *(u32 *)(a0 + 0x28));
    if (r != 0) {
        return r;
    }
    {
        u8 *buf;
        u8 *src;
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x14)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x10), 0);
        AV1_S7M_VCALL_R1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x1c)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x18), 0);
        buf = (u8 *)AV1_S7M_VCALL_P1(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x9c)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x98), 0x1140);
        r = AV1_S7M_VCALL_I2P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 100)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0x60), buf, 0x1140);
#if !defined(__mips__)
        memcpy((Av1S7MnoSlot *)AV1_S7M_RD_PTR(a0, 0x2c) + idx, &saved, sizeof(saved));
        if (buf == NULL) {
            return r;
        }
#else
        *((Av1S7MnoSlot *)AV1_S7M_RD_PTR(a0, 0x2c) + idx) = saved;
#endif
        src = buf + 0x10;
        if (r == 0) {
            ok = av1_s7gc_c_001415f8_ippp(a0, buf, src);
        }
        if (ok == 0) {
            r = 7;
        }
#if !defined(__mips__)
        memcpy(a1, src, sizeof(*a1));
#else
        *a1 = *(Av1S7MnoSlot *)src;
#endif
        AV1_S7M_VCALL_I1P(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa4)(
            av1_s7gc_g_0042a8f8 + AV1_S7M_RD_S16(AV1_S7M_RD_PTR(av1_s7gc_g_0042a8f8, 8), 0xa0), buf);
    }
    return r;
}
