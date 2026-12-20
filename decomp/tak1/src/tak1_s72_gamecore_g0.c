#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 GameCore/Cutscene (-G0 -fno-common). */

typedef void (*Av1S72G0V0Fn)(void *self);
typedef void (*Av1S72G0V1Fn)(void *self, s32 a1);
typedef void (*Av1S72G0V1PFn)(void *self, void *a1);
typedef void *(*Av1S72G0P0Fn)(void *self);
typedef void (*Av1S72G0Fn0)(void);

typedef struct {
    const void *name;
    Av1S72G0Fn0 fn;
} Av1S72GcG03E2310;

typedef struct {
    s16 delta;
    s16 pad;
    Av1S72G0V1PFn fn;
} Av1S72GcG0VSlot;

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S72G0PtrSlot;

enum { AV1_S72G0_PTR_TAB_CAP = 512 };
static Av1S72G0PtrSlot av1_s72gc_g0_ptr_tab[AV1_S72G0_PTR_TAB_CAP];
static u32 av1_s72gc_g0_ptr_next = 0U;

static inline u8 *av1_s72gc_ptr32_read_g0(const void *base, s32 off) {
    uintptr_t key;
    u32 raw32 = 0U;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    memcpy(&raw32, (const u8 *)base + off, sizeof(raw32));
    if (raw32 == 0U) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    for (i = 0U; i < (u32)AV1_S72G0_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g0_ptr_tab[i].used != 0U &&
            av1_s72gc_g0_ptr_tab[i].key == key &&
            av1_s72gc_g0_ptr_tab[i].lo32 == raw32) {
            return av1_s72gc_g0_ptr_tab[i].val;
        }
    }
    return NULL;
}

static inline void av1_s72gc_ptr32_write_g0(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S72G0_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g0_ptr_tab[i].used != 0U && av1_s72gc_g0_ptr_tab[i].key == key) {
            av1_s72gc_g0_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_g0_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S72G0_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g0_ptr_tab[i].used == 0U) {
            av1_s72gc_g0_ptr_tab[i].key = key;
            av1_s72gc_g0_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_g0_ptr_tab[i].lo32 = lo32;
            av1_s72gc_g0_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s72gc_g0_ptr_tab[av1_s72gc_g0_ptr_next].key = key;
    av1_s72gc_g0_ptr_tab[av1_s72gc_g0_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s72gc_g0_ptr_tab[av1_s72gc_g0_ptr_next].lo32 = lo32;
    av1_s72gc_g0_ptr_tab[av1_s72gc_g0_ptr_next].used = 1U;
    av1_s72gc_g0_ptr_next = (av1_s72gc_g0_ptr_next + 1U) & (u32)(AV1_S72G0_PTR_TAB_CAP - 1);
}

static inline s16 av1_s72gc_g0_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s72gc_g0_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s72gc_g0_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) return 0U; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s72gc_g0_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) return 0.0f; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s72gc_g0_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72gc_g0_wr_f32(void *b, s32 o, f32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72gc_g0_wr_u8(void *b, s32 o, u8 v) { if (b != NULL) *((u8 *)b + o) = v; }

static inline Av1S72G0V0Fn av1_s72gc_g0_fn_v0(const void *vt, s32 o) { Av1S72G0V0Fn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S72G0V1Fn av1_s72gc_g0_fn_v1(const void *vt, s32 o) { Av1S72G0V1Fn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S72G0V1PFn av1_s72gc_g0_fn_v1p(const void *vt, s32 o) { Av1S72G0V1PFn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S72G0P0Fn av1_s72gc_g0_fn_p0(const void *vt, s32 o) { Av1S72G0P0Fn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S72G0_RD_PTR(b, o)       av1_s72gc_ptr32_read_g0((b), (o))
#define AV1_S72G0_WR_PTR(b, o, v)    av1_s72gc_ptr32_write_g0((b), (o), (v))
#define AV1_S72G0_RD_S16(b, o)       av1_s72gc_g0_rd_s16((b), (o))
#define AV1_S72G0_RD_S32(b, o)       av1_s72gc_g0_rd_s32((b), (o))
#define AV1_S72G0_RD_U32(b, o)       av1_s72gc_g0_rd_u32((b), (o))
#define AV1_S72G0_RD_F32(b, o)       av1_s72gc_g0_rd_f32((b), (o))
#define AV1_S72G0_WR_U32(b, o, v)    av1_s72gc_g0_wr_u32((b), (o), (v))
#define AV1_S72G0_WR_F32(b, o, v)    av1_s72gc_g0_wr_f32((b), (o), (v))
#define AV1_S72G0_WR_U8(b, o, v)     av1_s72gc_g0_wr_u8((b), (o), (v))
#define AV1_S72G0_VCALL_V0(vt, o)    av1_s72gc_g0_fn_v0((vt), (o))
#define AV1_S72G0_VCALL_V1(vt, o)    av1_s72gc_g0_fn_v1((vt), (o))
#define AV1_S72G0_VCALL_V1P(vt, o)   av1_s72gc_g0_fn_v1p((vt), (o))
#define AV1_S72G0_VCALL_P0(vt, o)    av1_s72gc_g0_fn_p0((vt), (o))
#else
#define AV1_S72G0_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S72G0_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S72G0_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S72G0_RD_S32(b, o)       (*(s32 *)((const u8 *)(b) + (o)))
#define AV1_S72G0_RD_U32(b, o)       (*(u32 *)((const u8 *)(b) + (o)))
#define AV1_S72G0_RD_F32(b, o)       (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S72G0_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G0_WR_F32(b, o, v)    (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G0_WR_U8(b, o, v)     (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G0_VCALL_V0(vt, o)    (*(Av1S72G0V0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S72G0_VCALL_V1(vt, o)    (*(Av1S72G0V1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S72G0_VCALL_V1P(vt, o)   (*(Av1S72G0V1PFn *)((const u8 *)(vt) + (o)))
#define AV1_S72G0_VCALL_P0(vt, o)    (*(Av1S72G0P0Fn *)((const u8 *)(vt) + (o)))
#endif

extern Av1S72GcG03E2310 av1_s72gc_ro_003e2310[];
extern u8 av1_s72gc_ro_00401078[];
extern u8 av1_s72gc_ro_00406090[];
extern u8 av1_s72gc_ro_00408c80[];
extern u8 av1_s72gc_ro_00408ee8[];
extern u8 av1_s72gc_ro_00413518[];
extern u8 av1_s72gc_ro_00420c78[];
extern u8 av1_s72gc_ro_00420c88[];
extern u8 av1_s72gc_ro_00421050[];
extern u8 av1_s72gc_ro_00422788[];
extern u32 av1_s72gc_g_00434934;

extern s32 av1_s72gc_c_0010b390_piii(void *, s32, s32, s32);
extern void av1_s72gc_c_0010bab8_vpu(void *, u32);
extern void av1_s72gc_c_0010d008_vpp(void *, u8 *);
extern void av1_s72gc_c_00114230_vpu(void *, u32);
extern void av1_s72gc_c_00123248_vpu(void *, u32);
extern void av1_s72gc_c_00123fa0_vpu(void *, u32);
extern void av1_s72gc_c_001242c0_vpu(void *, u32);
extern void av1_s72gc_c_0013d530_vpu(void *, u32);
extern void av1_s72gc_c_0013dc50_vpu(void *, u32);
extern u32 av1_s72gc_c_001404b0_up(void *);
extern void av1_s72gc_c_00140518_vp(void *);
extern void av1_s72gc_c_001408c0_vpu(void *, u32);
extern s32 av1_s72gc_c_00141678_ip(void *);
extern s32 av1_s72gc_c_00141878_ip(void *);
extern void av1_s72gc_c_0014f968_vp(void *);
extern void av1_s72gc_c_001bea38_vpf(void *, f32);
extern void av1_s72gc_c_0021d2b8_vp(void *);
extern void av1_s72gc_c_00287fb8_vpu(const void *, u32);
extern void *av1_s72gc_c_00287fe0_vpuff(const void *, u32, f32, f32);
extern void *av1_s72gc_c_0028c110_ppu(void *, u32, u32);
extern void av1_s72gc_c_0028d940_vpu(void *, u32);
extern void av1_s72gc_c_0028e3b0_vp(void *);
extern void *av1_s72gc_c_002a8610_pppppu(void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void av1_s72gc_c_002a8ba0_vp(void *);
extern void av1_s72gc_c_002aa0b8_vp(void *);
extern void av1_s72gc_c_002ae948_vpu(void *, u32);
extern void av1_s72gc_c_002b8128_vpupuu(void *, u32, void *, u32, u32);
extern void *av1_s72gc_c_002be098_ppp(void *, void *);
extern f32 av1_s72gc_c_002be0f8_fpp(void *, void *);
extern void av1_s72gc_c_00334750_vpff(void *, f32, f32);
extern void av1_s72gc_c_00334b58_vpu(void *, u32);
extern void av1_s72gc_c_00334bb8_vpu(void *, u32);
extern void av1_s72gc_c_0033bd40_vp(void *);
extern void av1_s72gc_c_0033f4a0_vpu(void *, u32);
extern void av1_s72gc_c_00340fc8_vpu(void *, u32);
extern const void *av1_s72gc_c_00343040_pps(const void *, s32);
extern void av1_s72gc_c_00343ab0_vpu(void *, u32);
extern void av1_s72gc_c_00380e38_vpui(void *, s32, u32);
extern s32 av1_s72gc_c_003811d0_ipp(const void *, const void *);
extern s32 av1_s72gc_c_00385298_ipp(const void *, const void *);

s32 av1_s72gc_0010cbc8(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    if (av1_s72gc_c_0010b390_piii(a0, 9, -1, -1) == 0) {
        return 0;
    }
    AV1_S72G0_WR_U32(a0, 0x1c0, AV1_S72G0_RD_U32(a0, 0x154));
    return 1;
}

void av1_s72gc_0010cf08(u8 *a0) {
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return;
    }
#endif
    while (AV1_S72G0_RD_PTR(a0, 0x38) != NULL) {
        u8 *p = AV1_S72G0_RD_PTR(a0, 0x38);
        u8 *next = AV1_S72G0_RD_PTR(p, 0x4);
        av1_s72gc_c_0010d008_vpp(a0, p);
        AV1_S72G0_WR_PTR(a0, 0x38, next);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    AV1_S72G0_WR_PTR(a0, 0x38, NULL);
}

void av1_s72gc_0010db60(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return;
    }
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x38);
    while (p != NULL) {
        if (AV1_S72G0_RD_S32(p, 0x18) == 4) {
            av1_s72gc_c_0010bab8_vpu(p, 2U);
        }
        p = AV1_S72G0_RD_PTR(p, 0x4);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
}

void av1_s72gc_00122738(void *a0, void *a1) {
#if !defined(__mips__)
    u8 buf[0x1d0] = { 0U };
#else
    u8 buf[0x1d0];
#endif
    void *p;
    (void)a0;
    p = av1_s72gc_c_0028c110_ppu(a1, 0U, 0U);
    av1_s72gc_c_0028d940_vpu(p, 1U);
    av1_s72gc_c_002b8128_vpupuu(buf, 0U, a1, 38U, 0U);
}

void av1_s72gc_00122790(void *a0, void *a1) {
#if !defined(__mips__)
    u8 buf[0x1d0] = { 0U };
#else
    u8 buf[0x1d0];
#endif
    void *p;
    (void)a0;
    p = av1_s72gc_c_0028c110_ppu(a1, 0U, 0U);
    av1_s72gc_c_0028d940_vpu(p, 1U);
    av1_s72gc_c_002b8128_vpupuu(buf, 3U, a1, 37U, 0U);
}

void av1_s72gc_0015f640(void *a0, void *a1) {
    f32 f = av1_s72gc_c_002be0f8_fpp(a0, a1);
    void *p = av1_s72gc_c_002be098_ppp(a0, a1);
    av1_s72gc_c_001bea38_vpf(p, -f);
}

void *av1_s72gc_0010fff8(u8 *a0, s32 a1) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return NULL;
    }
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x4);
    if (a1 > 0) {
        s32 i = a1;
        do {
            if (p != NULL) {
                u8 *vt = AV1_S72G0_RD_PTR(p, 0x1a0);
#if !defined(__mips__)
                if (vt == NULL || AV1_S72G0_VCALL_P0(vt, 0x324) == NULL) {
                    break;
                }
#endif
                p = (u8 *)AV1_S72G0_VCALL_P0(vt, 0x324)(p + AV1_S72G0_RD_S16(vt, 0x320));
            }
            i--;
#if !defined(__mips__)
            if (++steps >= 4096U) {
                break;
            }
#endif
        } while (i != 0);
    }
    return p;
}

void av1_s72gc_0010fce8(u8 *a0) {
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return;
    }
#endif
    while (AV1_S72G0_RD_PTR(a0, 0x4) != NULL) {
        u8 *p = AV1_S72G0_RD_PTR(a0, 0x4);
        u8 *vt = AV1_S72G0_RD_PTR(p, 0x1a0);
#if !defined(__mips__)
        if (vt == NULL || AV1_S72G0_VCALL_V1(vt, 0xc) == NULL) {
            break;
        }
#endif
        AV1_S72G0_VCALL_V1(vt, 0xc)(p + AV1_S72G0_RD_S16(vt, 0x8), 3);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    AV1_S72G0_WR_U32(a0, 0x1b4, 0U);
    AV1_S72G0_WR_U32(a0, 0x1b8, 0U);
}

u32 av1_s72gc_001431f0(u8 *a0) {
    u32 n;
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL || AV1_S72G0_RD_PTR(a0, 0x20) == NULL) {
        return 0U;
    }
#endif
    n = AV1_S72G0_RD_U32(a0, 0xc) + 1U;
    AV1_S72G0_WR_U32(a0, 0xc, n);
    p = AV1_S72G0_RD_PTR(a0, 0x20);
    if (n < AV1_S72G0_RD_U32(p, 0x2c)) {
        AV1_S72G0_WR_U32(a0, 0x24, AV1_S72G0_RD_U32(a0, 0x24) + 64U);
        return AV1_S72G0_RD_U32(a0, 0x24);
    }
    av1_s72gc_c_00140518_vp(a0);
    AV1_S72G0_WR_U32(a0, 0x24, 0U);
    return 0U;
}

void av1_s72gc_00140010(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    u8 *vt;
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s72gc_c_00287fb8_vpu(av1_s72gc_ro_00422788, 0U);
    p = AV1_S72G0_RD_PTR(a0, 0x38cc);
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
    vt = AV1_S72G0_RD_PTR(p, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x324) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x324)(p + AV1_S72G0_RD_S16(vt, 0x320));
    }
#else
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(p, 0x1a0), 0x324)(p + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(p, 0x1a0), 0x320));
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x38cc);
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
    vt = AV1_S72G0_RD_PTR(p, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x32c) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x32c)(p + AV1_S72G0_RD_S16(vt, 0x328));
    }
#else
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(p, 0x1a0), 0x32c)(p + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(p, 0x1a0), 0x328));
#endif
}

void av1_s72gc_0013d838(u8 *a0) {
    u32 i;
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return;
    }
#endif
    for (i = 0U; i < AV1_S72G0_RD_U32(a0, 0x254); i++) {
        av1_s72gc_c_0013d530_vpu(a0, i);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    av1_s72gc_c_0013dc50_vpu(a0, 1U);
}

void av1_s72gc_00140170(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    u8 *vt;
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s72gc_c_00287fb8_vpu(av1_s72gc_ro_00422788, 0U);
    AV1_S72G0_WR_U8(a0, 0x38d4, 0U);
    p = AV1_S72G0_RD_PTR(a0, 0x38d0);
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
    vt = AV1_S72G0_RD_PTR(p, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x324) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x324)(p + AV1_S72G0_RD_S16(vt, 0x320));
    }
#else
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(p, 0x1a0), 0x324)(p + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(p, 0x1a0), 0x320));
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x38d0);
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
    vt = AV1_S72G0_RD_PTR(p, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x32c) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x32c)(p + AV1_S72G0_RD_S16(vt, 0x328));
    }
#else
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(p, 0x1a0), 0x32c)(p + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(p, 0x1a0), 0x328));
#endif
}

s32 av1_s72gc_0010b4e0(u8 *a0, s32 a1) {
    u32 saved;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    saved = AV1_S72G0_RD_U32(a0, 0x20);
    if (av1_s72gc_c_0010b390_piii(a0, -1, -1, -1) == 0) {
        return 0;
    }
    if (AV1_S72G0_RD_S32(a0, 0x14c) == a1) {
        return 1;
    }
    AV1_S72G0_WR_U32(a0, 0x20, saved);
    return 0;
}

void av1_s72gc_00126308(u8 *a0) {
#if !defined(__mips__)
    u8 *vt;
    if (a0 == NULL) {
        return;
    }
    vt = AV1_S72G0_RD_PTR(a0, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x344) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x344)(a0 + AV1_S72G0_RD_S16(vt, 0x340));
    }
    vt = AV1_S72G0_RD_PTR(a0, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x354) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x354)(a0 + AV1_S72G0_RD_S16(vt, 0x350));
    }
    vt = AV1_S72G0_RD_PTR(a0, 0x1a0);
    if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x364) != NULL) {
        AV1_S72G0_VCALL_V0(vt, 0x364)(a0 + AV1_S72G0_RD_S16(vt, 0x360));
    }
#else
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x344)(a0 + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x340));
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x354)(a0 + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x350));
    AV1_S72G0_VCALL_V0(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x364)(a0 + AV1_S72G0_RD_S16(AV1_S72G0_RD_PTR(a0, 0x1a0), 0x360));
#endif
    av1_s72gc_c_0033bd40_vp(a0 + 0x12640);
}

void av1_s72gc_00152960(u8 *a0, u32 a1) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x0);
    if (p != NULL) {
        u8 *q = AV1_S72G0_RD_PTR(p, 0x0);
        if (q != NULL) {
            av1_s72gc_c_0021d2b8_vp(q);
        }
        av1_s72gc_c_0021d2b8_vp(p);
    }
    if ((a1 & 1U) != 0U) {
        av1_s72gc_c_0021d2b8_vp(a0);
    }
}

s32 av1_s72gc_001413c0(u8 *a0) {
    s32 r;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    av1_s72gc_c_00140518_vp(a0);
    r = av1_s72gc_c_00141678_ip(a0);
    if (r == 0) {
        u8 *p = AV1_S72G0_RD_PTR(a0, 0x20);
#if !defined(__mips__)
        if (p == NULL) {
            return 0;
        }
#endif
        av1_s72gc_g_00434934 = AV1_S72G0_RD_U32(p, 0x3c);
        r = av1_s72gc_c_00141878_ip(a0);
        if (r == 0) {
            av1_s72gc_c_001408c0_vpu(a0, 0U);
        }
    }
    av1_s72gc_c_00140518_vp(a0);
    return r;
}

s32 av1_s72gc_0010c7a8(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    if (av1_s72gc_c_0010b390_piii(a0, 36, -1, -1) == 0) {
        return 0;
    }
    AV1_S72G0_WR_F32(a0, 0x8c, AV1_S72G0_RD_F32(a0, 0x158));
    if (av1_s72gc_c_0010b390_piii(a0, 37, -1, -1) == 0) {
        return 0;
    }
    AV1_S72G0_WR_F32(a0, 0x90, AV1_S72G0_RD_F32(a0, 0x158));
    if (av1_s72gc_c_0010b390_piii(a0, 38, -1, -1) == 0) {
        return 0;
    }
    AV1_S72G0_WR_F32(a0, 0x94, AV1_S72G0_RD_F32(a0, 0x158));
    return 1;
}

void av1_s72gc_0010f388(u8 *a0, s32 a1) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = a0 + 0x10;
    AV1_S72G0_WR_PTR(a0, 0x0, av1_s72gc_ro_00406090);
    av1_s72gc_c_00343ab0_vpu(p + 0x49e40, 2U);
    av1_s72gc_c_0033f4a0_vpu(p + 0x49c90, 2U);
    av1_s72gc_c_00114230_vpu(p, 2U);
    AV1_S72G0_WR_PTR(a0, 0x0, av1_s72gc_ro_00408ee8);
    if ((a1 & 1) != 0) {
        av1_s72gc_c_0021d2b8_vp(a0);
    }
}

void av1_s72gc_0010fde0(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x1b4);
    AV1_S72G0_WR_PTR(a0, 0x1b8, p);
    if (p == NULL) {
        AV1_S72G0_WR_PTR(a0, 0x1b4, AV1_S72G0_RD_PTR(a0, 0x4));
        return;
    } else {
        u8 *nxt = AV1_S72G0_RD_PTR(p, 0x8);
        AV1_S72G0_WR_PTR(a0, 0x1b4, nxt);
        if (nxt == NULL) {
            u8 *vt = AV1_S72G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
            if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x384) != NULL)
#endif
            {
                AV1_S72G0_VCALL_V0(vt, 0x384)(a0 + AV1_S72G0_RD_S16(vt, 0x380));
            }
            return;
        }
    }
    if (av1_s72gc_g_00434934 == 33U) {
        av1_s72gc_c_00287fe0_vpuff(av1_s72gc_ro_00420c78, 0U, 1.0f, 2.0f);
    }
}

void av1_s72gc_0010fe70(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = AV1_S72G0_RD_PTR(a0, 0x1b4);
    AV1_S72G0_WR_PTR(a0, 0x1b8, p);
    if (p == NULL) {
        AV1_S72G0_WR_PTR(a0, 0x1b4, AV1_S72G0_RD_PTR(a0, 0x4));
        return;
    } else {
        u8 *nxt = AV1_S72G0_RD_PTR(p, 0xc);
        AV1_S72G0_WR_PTR(a0, 0x1b4, nxt);
        if (nxt == NULL) {
            u8 *vt = AV1_S72G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
            if (vt != NULL && AV1_S72G0_VCALL_V0(vt, 0x37c) != NULL)
#endif
            {
                AV1_S72G0_VCALL_V0(vt, 0x37c)(a0 + AV1_S72G0_RD_S16(vt, 0x378));
            }
            return;
        }
    }
    if (av1_s72gc_g_00434934 == 33U) {
        av1_s72gc_c_00287fe0_vpuff(av1_s72gc_ro_00420c88, 0U, 1.0f, 2.0f);
    }
}

void av1_s72gc_00121558(u8 *a0, s32 a1) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    AV1_S72G0_WR_PTR(a0, 0xa8, av1_s72gc_ro_00408c80);
    p = AV1_S72G0_RD_PTR(a0, 0xc4);
    if (p != NULL) {
        u8 *vt = AV1_S72G0_RD_PTR(p, 0x0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S72G0_VCALL_V1(vt, 0xc) != NULL)
#endif
        {
            AV1_S72G0_VCALL_V1(vt, 0xc)(p + AV1_S72G0_RD_S16(vt, 0x8), 3);
        }
    }
    av1_s72gc_c_001242c0_vpu(a0 + 0x51d8, 2U);
    av1_s72gc_c_00123fa0_vpu(a0 + 0x5114, 2U);
    av1_s72gc_c_00123248_vpu(a0 + 0x104, 2U);
    AV1_S72G0_WR_PTR(a0, 0xa8, av1_s72gc_ro_00413518);
    if ((a1 & 1) != 0) {
        av1_s72gc_c_0021d2b8_vp(a0);
    }
}

void av1_s72gc_0012e7f8(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s72gc_c_00340fc8_vpu(a0 + 0x1b0, 0U);
    p = AV1_S72G0_RD_PTR(a0, 0x320);
    av1_s72gc_c_00334750_vpff(p + 0x304, 0.0f, AV1_S72G0_RD_F32(a0, 0x210));
    av1_s72gc_c_00334750_vpff(AV1_S72G0_RD_PTR(a0, 0x320) + 0x304, 3.0f, 0.0f);
    av1_s72gc_c_00334b58_vpu(AV1_S72G0_RD_PTR(a0, 0x320) + 0x304, 1U);
    av1_s72gc_c_00334bb8_vpu(AV1_S72G0_RD_PTR(a0, 0x320) + 0x304, 0U);
}

void av1_s72gc_0012ea10(u8 *a0, s32 a1, s32 a2) {
    u8 *p = NULL;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    switch (a1) {
        case 0: p = a0 + 0xdd0; break;
        case 1: p = a0 + 0xfd0; break;
        case 2: p = a0 + 0x11d0; break;
        default: break;
    }
    if (p != NULL) {
#if !defined(__mips__)
        u8 *vt = AV1_S72G0_RD_PTR(p, 0x1a0);
        const void *str = av1_s72gc_c_00343040_pps(av1_s72gc_ro_00421050, a2);
        if (vt != NULL && AV1_S72G0_VCALL_V1P(vt, 0x32c) != NULL) {
            AV1_S72G0_VCALL_V1P(vt, 0x32c)(p + AV1_S72G0_RD_S16(vt, 0x328), (void *)(uintptr_t)str);
        }
#else
        Av1S72GcG0VSlot *vs = (Av1S72GcG0VSlot *)(AV1_S72G0_RD_PTR(p, 0x1a0) + 0x328);
        u8 *self = p + vs->delta;
        const void *str = av1_s72gc_c_00343040_pps(av1_s72gc_ro_00421050, a2);
        vs->fn(self, (void *)str);
#endif
    }
}

void av1_s72gc_00140410(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    AV1_S72G0_WR_U32(a0, 0x20, 0U);
    AV1_S72G0_WR_U32(a0, 0x4, 0xffffffffU);
    AV1_S72G0_WR_U32(a0, 0x18, 0U);
    AV1_S72G0_WR_U32(a0, 0x24, 0U);
    AV1_S72G0_WR_U8(a0, 0x48, 0U);
    AV1_S72G0_WR_U8(a0, 0x49, 0U);
    AV1_S72G0_WR_U8(a0, 0x4a, 1U);
    AV1_S72G0_WR_U32(a0, 0x8, av1_s72gc_c_001404b0_up(a0));
    AV1_S72G0_WR_U32(a0, 0x40, 0xffffffffU);
    av1_s72gc_c_00380e38_vpui(AV1_S72G0_RD_PTR(a0, 0x3c), 0, 16U);
    av1_s72gc_c_00380e38_vpui(AV1_S72G0_RD_PTR(a0, 0x2c), 0, 4400U);
    av1_s72gc_c_00380e38_vpui(AV1_S72G0_RD_PTR(a0, 0x30), 0, 0x5a000U);
}

s32 av1_s72gc_001432c8(u8 *a0, const void *a1, u32 *a2) {
    u32 i = 0U;
    s32 found = 0;
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL || a2 == NULL) {
        return 0;
    }
#endif
    p = a0 + 0x90;
    while (i < AV1_S72G0_RD_U32(a0, 0x10)) {
        if (av1_s72gc_c_003811d0_ipp(a1, p) == 0) {
            found = 1;
            break;
        }
        p += 0x40;
        i++;
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    *a2 = i;
    return found;
}

u8 *av1_s72gc_0014bd10(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return NULL;
    }
#endif
    av1_s72gc_c_0014f968_vp(a0);
    AV1_S72G0_WR_PTR(a0, 0x54, av1_s72gc_ro_00401078);
    p = AV1_S72G0_RD_PTR(a0, 0x0);
#if !defined(__mips__)
    if (p != NULL && AV1_S72G0_RD_PTR(p, 0xd8) != NULL && (AV1_S72G0_RD_U32(p, 0x58) & 0x800U) != 0U)
#else
    if (AV1_S72G0_RD_PTR(p, 0xd8) != NULL && (AV1_S72G0_RD_U32(p, 0x58) & 0x800U) != 0U)
#endif
    {
        void *r = av1_s72gc_c_002a8610_pppppu(
            AV1_S72G0_RD_PTR(p, 0xd8),
            AV1_S72G0_RD_PTR(a0, 0x2c) + 0x40,
            0, 0, 0, 0, 0, 0, -1
        );
        AV1_S72G0_WR_PTR(a0, 0x34, r);
        if (r != NULL) {
            av1_s72gc_c_002a8ba0_vp(r);
        }
    }
    return a0;
}

void av1_s72gc_0014c2c8(u8 *a0, s32 a1) {
    u8 *sub;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    if (AV1_S72G0_RD_PTR(a0, 0xf0) != NULL) {
        av1_s72gc_c_002aa0b8_vp(AV1_S72G0_RD_PTR(a0, 0xf0));
    }
    sub = a0 + 0x100;
    if ((AV1_S72G0_RD_U32(a0, 0xf8) & 4U) != 0U) {
        av1_s72gc_c_002ae948_vpu(sub, 0U);
        AV1_S72G0_WR_U32(a0, 0xf8, AV1_S72G0_RD_U32(a0, 0xf8) & ~4U);
    }
    av1_s72gc_c_0028e3b0_vp(sub);
    if ((a1 & 1) != 0) {
        av1_s72gc_c_0021d2b8_vp(a0);
    }
}

s32 av1_s72gc_00153ac8(void *a0) {
    s32 i;
    const Av1S72GcG03E2310 *p = av1_s72gc_ro_003e2310;
    const Av1S72GcG03E2310 *found = NULL;
    for (i = 0; i < 7; i++) {
        if (av1_s72gc_c_00385298_ipp(AV1_S72G0_RD_PTR(p, 0), a0) == 0) {
            found = p;
            break;
        }
        p++;
    }
    if (found == NULL) {
        return 0;
    }
#if !defined(__mips__)
    if (found->fn != NULL) {
        found->fn();
    }
#else
    found->fn();
#endif
    return 1;
}
