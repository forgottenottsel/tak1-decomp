#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 GameCore/Cutscene (-G8 -fno-common). */

typedef void (*Av1S73G8V0Fn)(void *self);
typedef void (*Av1S73G8V1PFn)(void *self, void *a1);
typedef void *(*Av1S73G8P1Fn)(void *self, u32 a1);
typedef void *(*Av1S73G8PP0Fn)(void *self);
typedef void (*Av1S73G8VPPFn)(void *self, void *a1, void *a2);
typedef void *(*Av1S73G8PPuFn)(void *self, u32 a1);
typedef void (*Av1S73G8VP2Fn)(void *self, void *a1, void *a2);

typedef struct {
    s16 d;
    s16 pad;
    Av1S73G8V0Fn fn;
} Av1S73G8VSlot0;

typedef struct {
    s16 d;
    s16 pad;
    Av1S73G8V1PFn fn;
} Av1S73G8VSlot1P;

typedef struct {
    s16 d;
    s16 pad;
    Av1S73G8P1Fn fn;
} Av1S73G8VSlotP1;

typedef struct {
    s16 d;
    s16 pad;
    Av1S73G8PP0Fn fn;
} Av1S73G8VSlotPP0;

typedef struct {
    u32 f0;
    u32 pad[4];
} Av1S73GcG8LuiU32;

typedef struct {
    u8 *f0;
    u32 pad[4];
} Av1S73GcG8LuiPtr;

typedef struct {
    const void *f0;
    u32 f4;
    u32 f8;
} Av1S73GcG8409140;

typedef struct {
    const char *f0;
    const char *f4;
    const char *f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S73GcG83DED38;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    u8 pad12[2];
    u8 f14;
    u8 f15;
    u8 pad16[2];
} Av1S73GcG8434930;

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
typedef uintptr_t av1_s73gc_uptr;
#else
typedef u32 av1_s73gc_uptr;
#endif

#if !defined(__mips__)

extern u8 *av1_s73gc_ptr32_read(const void *base, s32 off);
extern void av1_s73gc_ptr32_write(void *base, s32 off, const void *p);

static inline u8 av1_s73gc_g8_rd_u8(const void *b, s32 o) { u8 v = 0U; if (b == NULL) return 0U; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s73gc_g8_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s73gc_g8_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s73gc_g8_rd_u32(const void *b, s32 o) { u32 v = 0U; if (b == NULL) return 0U; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s73gc_g8_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b == NULL) return 0.0f; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s73gc_g8_wr_u8(void *b, s32 o, u8 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g8_wr_s32(void *b, s32 o, s32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g8_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline Av1S73G8V0Fn av1_s73gc_g8_fn_v0(const void *vt, s32 o) { Av1S73G8V0Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G8V1PFn av1_s73gc_g8_fn_v1p(const void *vt, s32 o) { Av1S73G8V1PFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G8P1Fn av1_s73gc_g8_fn_p1(const void *vt, s32 o) { Av1S73G8P1Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G8PP0Fn av1_s73gc_g8_fn_pp0(const void *vt, s32 o) { Av1S73G8PP0Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G8VPPFn av1_s73gc_g8_fn_vpp(const void *vt, s32 o) { Av1S73G8VPPFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G8PPuFn av1_s73gc_g8_fn_ppu(const void *vt, s32 o) { Av1S73G8PPuFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static __attribute__((unused)) inline Av1S73G8VP2Fn av1_s73gc_g8_fn_vp2(const void *vt, s32 o) { Av1S73G8VP2Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S73G8_OFF(b, o)          ((b) != NULL ? (u8 *)(b) + (s32)(o) : (u8 *)NULL)
#define AV1_S73G8_RD_PTR(b, o)       av1_s73gc_ptr32_read((b), (o))
#define AV1_S73G8_WR_PTR(b, o, v)    av1_s73gc_ptr32_write((b), (o), (v))
#define AV1_S73G8_RD_U8(b, o)        av1_s73gc_g8_rd_u8((b), (o))
#define AV1_S73G8_RD_S16(b, o)       av1_s73gc_g8_rd_s16((b), (o))
#define AV1_S73G8_RD_S32(b, o)       av1_s73gc_g8_rd_s32((b), (o))
#define AV1_S73G8_RD_U32(b, o)       av1_s73gc_g8_rd_u32((b), (o))
#define AV1_S73G8_RD_F32(b, o)       av1_s73gc_g8_rd_f32((b), (o))
#define AV1_S73G8_WR_U8(b, o, v)     av1_s73gc_g8_wr_u8((b), (o), (v))
#define AV1_S73G8_WR_S32(b, o, v)    av1_s73gc_g8_wr_s32((b), (o), (v))
#define AV1_S73G8_WR_U32(b, o, v)    av1_s73gc_g8_wr_u32((b), (o), (v))
#define AV1_S73G8_VCALL_V0(vt, o)    av1_s73gc_g8_fn_v0((vt), (o))
#define AV1_S73G8_VCALL_V1P(vt, o)   av1_s73gc_g8_fn_v1p((vt), (o))
#define AV1_S73G8_VCALL_P1(vt, o)    av1_s73gc_g8_fn_p1((vt), (o))
#define AV1_S73G8_VCALL_PP0(vt, o)   av1_s73gc_g8_fn_pp0((vt), (o))
#define AV1_S73G8_VCALL_VPP(vt, o)   av1_s73gc_g8_fn_vpp((vt), (o))
#define AV1_S73G8_VCALL_PPu(vt, o)   av1_s73gc_g8_fn_ppu((vt), (o))
#define AV1_S73G8_VCALL_VP2(vt, o)   av1_s73gc_g8_fn_vp2((vt), (o))
static __attribute__((unused)) inline void av1_s73gc_g8_inv_v0(u8 *obj, const void *vt, s32 so) {
    if (vt != NULL) {
        Av1S73G8V0Fn fn = av1_s73gc_g8_fn_v0(vt, so + 4);
        if (fn != NULL) fn(AV1_S73G8_OFF(obj, av1_s73gc_g8_rd_s16(vt, so)));
    }
}
static inline void av1_s73gc_g8_inv_v1p(u8 *obj, const void *vt, s32 so, void *a1) {
    if (vt != NULL) {
        Av1S73G8V1PFn fn = av1_s73gc_g8_fn_v1p(vt, so + 4);
        if (fn != NULL) fn(AV1_S73G8_OFF(obj, av1_s73gc_g8_rd_s16(vt, so)), a1);
    }
}
static inline void *av1_s73gc_g8_inv_p1(u8 *obj, const void *vt, s32 so, u32 a1) {
    if (vt != NULL) {
        Av1S73G8P1Fn fn = av1_s73gc_g8_fn_p1(vt, so + 4);
        if (fn != NULL) return fn(AV1_S73G8_OFF(obj, av1_s73gc_g8_rd_s16(vt, so)), a1);
    }
    return NULL;
}
#define AV1_S73G8_INV_V0(obj, vt_expr, so)       av1_s73gc_g8_inv_v0((obj), (vt_expr), (so))
#define AV1_S73G8_INV_V1P(obj, vt_expr, so, a1)  av1_s73gc_g8_inv_v1p((obj), (vt_expr), (so), (a1))
#define AV1_S73G8_INV_P1(obj, vt_expr, so, a1)   av1_s73gc_g8_inv_p1((obj), (vt_expr), (so), (a1))
#else
#define AV1_S73G8_OFF(b, o)          ((u8 *)(b) + (o))
#define AV1_S73G8_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S73G8_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S73G8_RD_U8(b, o)        (*(u8 *)((const u8 *)(b) + (o)))
#define AV1_S73G8_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S73G8_RD_S32(b, o)       (*(s32 *)((const u8 *)(b) + (o)))
#define AV1_S73G8_RD_U32(b, o)       (*(u32 *)((const u8 *)(b) + (o)))
#define AV1_S73G8_RD_F32(b, o)       (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S73G8_WR_U8(b, o, v)     (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G8_WR_S32(b, o, v)    (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G8_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G8_VCALL_V0(vt, o)    (*(Av1S73G8V0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_V1P(vt, o)   (*(Av1S73G8V1PFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_P1(vt, o)    (*(Av1S73G8P1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_PP0(vt, o)   (*(Av1S73G8PP0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_VPP(vt, o)   (*(Av1S73G8VPPFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_PPu(vt, o)   (*(Av1S73G8PPuFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_VCALL_VP2(vt, o)   (*(Av1S73G8VP2Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G8_INV_V0(obj, vt_expr, so) \
    (((const Av1S73G8VSlot0 *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G8_OFF((obj), ((const Av1S73G8VSlot0 *)(vt_expr))[(so) / 8].d)))
#define AV1_S73G8_INV_V1P(obj, vt_expr, so, a1) \
    (((const Av1S73G8VSlot1P *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G8_OFF((obj), ((const Av1S73G8VSlot1P *)(vt_expr))[(so) / 8].d), (a1)))
#define AV1_S73G8_INV_P1(obj, vt_expr, so, a1) \
    (((const Av1S73G8VSlotP1 *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G8_OFF((obj), ((const Av1S73G8VSlotP1 *)(vt_expr))[(so) / 8].d), (a1)))
#endif

extern Av1S73GcG83DED38 av1_s73gc_ro_003ded38[];
extern const u8 av1_s73gc_ro_003df3b8[];
extern u8 av1_s73gc_ro_003e0a40[];
extern const char av1_s73gc_ro_003f1010[];
extern const char av1_s73gc_ro_003f1030[];
extern const char av1_s73gc_ro_003f1048[];
extern const char av1_s73gc_ro_003f1068[];
extern const char av1_s73gc_ro_003f1080[];
extern const char av1_s73gc_ro_003f10a0[];
extern const char av1_s73gc_ro_003f10b8[];
extern const char av1_s73gc_ro_003f10d8[];
extern const char av1_s73gc_ro_003f10f8[];
extern const char av1_s73gc_ro_003f1118[];
extern const char av1_s73gc_ro_003f1130[];
extern const char av1_s73gc_ro_003f1148[];
extern const char av1_s73gc_ro_003f1168[];
extern Av1S73GcG8409140 av1_s73gc_ro_00409140[];
extern u8 av1_s73gc_ro_00408c80[];
extern u32 av1_s73gc_gp_00420af8;
extern u8 av1_s73gc_gp_00420c74;
extern u8 av1_s73gc_g_00420b48[];
extern const char av1_s73gc_g_00420dc0[];
extern u8 *av1_s73gc_gp_00420f04;
extern u8 *av1_s73gc_gp_00421628;
extern u8 av1_s73gc_gp_00421634;
extern const char av1_s73gc_g_00421c18[];
extern const char av1_s73gc_g_00421d20[];
extern u8 *av1_s73gc_gp_00421f38;
extern Av1S73GcG8LuiPtr av1_s73gc_lui_00421f38;
extern const char av1_s73gc_g_00422368[];
extern const char av1_s73gc_g_00422378[];
extern const char av1_s73gc_g_00422388[];
extern u8 *av1_s73gc_gp_00422d38;
extern const u8 *av1_s73gc_gp_00429668;
extern u8 *av1_s73gc_gp_0042a8f8;
extern Av1S73GcG8LuiPtr av1_s73gc_lui_0042a8f8;
extern u8 *av1_s73gc_gp_0042a8fc;
extern Av1S73GcG8LuiU32 av1_s73gc_lui_0042ad48;
extern u32 av1_s73gc_gp_0042ad4c;
extern u8 *av1_s73gc_gp_0042b988;
extern Av1S73GcG8LuiPtr av1_s73gc_lui_0042b988;
extern Av1S73GcG8434930 av1_s73gc_g_00434930;

extern s32 av1_s73gc_c_0010f648_i(void);
extern void av1_s73gc_c_00123210_vp(void *);
extern void av1_s73gc_c_001237a0_vpppppp(void *, const void *, void *, s32, void *);
extern void *av1_s73gc_c_00123970_pppppui(void *, const void *, const void *, s32, u32, u32);
extern void *av1_s73gc_c_00123990_pppppui(void *, const void *, const void *, s32, u32, u32);
extern void *av1_s73gc_00123f30(u8 *);
extern void av1_s73gc_c_001242a8_vp(void *);
extern void av1_s73gc_c_00125190_v(void);
extern void av1_s73gc_c_00136f88_vp(void *);
extern void av1_s73gc_c_00137c18_vpfi(void *, f32, s32);
extern void av1_s73gc_c_00138808_vpiu(void *, s32, u32);
extern void av1_s73gc_c_0013d530_vpp(void *, void *);
extern void av1_s73gc_c_00141040_vp(void *);
extern void av1_s73gc_c_00143448_vpi(void *, s32);
extern void av1_s73gc_c_00151a38_vppp(void *, const void *, void *);
extern s32 av1_s73gc_c_001524d8_ip(void *);
extern void av1_s73gc_c_002174f0_vpppp(const void *, ...);
extern void *av1_s73gc_c_0021ab18_pppp(void *, void *, void *);
extern s32 av1_s73gc_c_0021b170_ippppp(void *, void *, void *, void *, void *);
extern void av1_s73gc_c_0021b238_vp(void *);
extern void av1_s73gc_c_00287ce0_v(void);
extern void *av1_s73gc_c_00287fe0_vpuff(const void *, u32, f32, f32);
extern void av1_s73gc_c_0028c068_vi(s32);
extern void av1_s73gc_c_0028c080_v(void);
extern void *av1_s73gc_c_0028c0a8_p(void);
extern void av1_s73gc_c_0028c1f8_vpiiiii(void *, s32, s32, s32, s32, s32);
extern void av1_s73gc_c_002bdf98_vppi(void *, void *, s32);
extern void *av1_s73gc_c_002c72c8_ppp(void *, void *);
extern void *av1_s73gc_c_002d6ed0_pp(void *);
extern void av1_s73gc_c_0033a9f0_vpu(void *, u32);
extern void av1_s73gc_c_0033aaa8_vpfu(void *, f32, u32);
extern void av1_s73gc_c_00349470_vpu(void *, u32);
extern void av1_s73gc_c_00349b00_vp(void *);
extern void av1_s73gc_c_0034ab30_vpp(void *, const void *);
extern void av1_s73gc_c_0034b260_vppu(void *, void *, u32);
extern void av1_s73gc_c_0034b9a8_vppffi(void *, const void *, f32, f32, s32);
extern void av1_s73gc_c_0034df28_vpf(void *, f32);
extern void av1_s73gc_c_0034e1d8_vp(void *);
extern void av1_s73gc_c_0034e260_vpf(void *, f32);
extern s32 av1_s73gc_c_00381438_ip(const void *);
extern void av1_s73gc_c_003821d0_vppp(void *, const void *, const void *);

void av1_s73gc_00143e38(void *a0) {
    void *p2 = av1_s73gc_gp_00422d38;
    av1_s73gc_c_00151a38_vppp(a0, av1_s73gc_ro_003e0a40, p2);
}

void av1_s73gc_00116db0(const u8 *a0) {
    u8 *p = av1_s73gc_gp_00420f04;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    if (p != NULL) {
        do {
            u8 *q = AV1_S73G8_OFF(p, 0x48000);
            if (AV1_S73G8_RD_PTR(q, 0x1c78) == a0) {
                AV1_S73G8_WR_PTR(q, 0x1c78, NULL);
            }
            p = AV1_S73G8_RD_PTR(q, 0x1c70);
#if !defined(__mips__)
            if (++steps >= 4096U) {
                break;
            }
#endif
        } while (p != NULL);
    }
}

void av1_s73gc_001532d8(void *a0, u8 *a1) {
    s32 r;
    (void)a0;
    r = av1_s73gc_c_001524d8_ip(AV1_S73G8_OFF(a1, 548));
    AV1_S73G8_WR_S32(a1, 0x268, r);
    switch (r) {
    case 9:
        AV1_S73G8_WR_U32(a1, 0x180, av1_s73gc_lui_0042ad48.f0);
        break;
    case 14:
        AV1_S73G8_WR_U32(a1, 0x180, av1_s73gc_gp_0042ad4c);
        break;
    default:
        break;
    }
}

void av1_s73gc_00140518(u8 *a0) {
    u8 *p = AV1_S73G8_RD_PTR(a0, 0x18);
    if (p != NULL) {
        AV1_S73G8_INV_V1P(av1_s73gc_gp_0042a8f8, AV1_S73G8_RD_PTR(av1_s73gc_gp_0042a8f8, 0x8), 0xa0, p);
        AV1_S73G8_WR_PTR(a0, 0x18, NULL);
    }
    if (AV1_S73G8_RD_PTR(a0, 0x20) != NULL) {
        AV1_S73G8_WR_PTR(a0, 0x20, NULL);
    }
    if (AV1_S73G8_RD_PTR(a0, 0x1c) != NULL) {
        AV1_S73G8_WR_PTR(a0, 0x1c, NULL);
    }
    AV1_S73G8_WR_U32(a0, 0x24, 0U);
}

s32 av1_s73gc_0010f650(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        u8 ok = (u8)(AV1_S73G8_RD_U8(r, 0x8) == 0U && AV1_S73G8_RD_U8(r, 0x9) == 1U);
        if (ok != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 av1_s73gc_0010f6c0(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        u8 ok = (u8)(AV1_S73G8_RD_U8(r, 0x4) == 0U && AV1_S73G8_RD_U8(r, 0x5) == 1U);
        if (ok != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 av1_s73gc_0010f730(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        u8 ok = (u8)(AV1_S73G8_RD_U8(r, 0x2) == 0U && AV1_S73G8_RD_U8(r, 0x3) == 1U);
        if (ok != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 av1_s73gc_0010f7a0(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        u8 ok = (u8)(AV1_S73G8_RD_U8(r, 0x6) == 0U && AV1_S73G8_RD_U8(r, 0x7) == 1U);
        if (ok != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 av1_s73gc_0010f810(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        u8 ok = (u8)(AV1_S73G8_RD_U8(r, 0xc) == 0U && AV1_S73G8_RD_U8(r, 0xd) == 1U);
        if (ok != 0U) {
            return 1;
        }
    }
    return 0;
}

const void *av1_s73gc_0010cb50(void *a0, u32 a1) {
    s32 n = (s32)av1_s73gc_gp_00420af8;
    s32 i;
    (void)a0;
    for (i = 0; i < n; i++) {
        if (av1_s73gc_ro_00409140[i].f4 == a1) {
            break;
        }
    }
    if (i == n) {
        return NULL;
    }
    return av1_s73gc_ro_00409140[i].f0;
}

s32 av1_s73gc_0010f928(void) {
    if (av1_s73gc_c_0010f648_i() != 0) {
        u8 *g = av1_s73gc_gp_0042a8fc;
        u8 *r = (u8 *)AV1_S73G8_INV_P1(g, AV1_S73G8_RD_PTR(g, 0x0), 0x28, 0U);
        return (av1_s73gc_lui_00421f38.f0 != NULL && AV1_S73G8_RD_U8(r, 0x11) != 0U);
    }
    return 0;
}

void av1_s73gc_0012ab90(u8 *a0) {
    u8 *p = AV1_S73G8_OFF(a0, 0x12640);
    av1_s73gc_gp_00420c74 = 0U;
    av1_s73gc_c_0033a9f0_vpu(p, 1U);
    av1_s73gc_c_0033aaa8_vpfu(p, 0.0f, 0U);
    av1_s73gc_c_00287fe0_vpuff(av1_s73gc_g_00420dc0, 0U, 1.0f, 0.0f);
}

void av1_s73gc_0013dbc8(u8 *a0) {
    av1_s73gc_c_00349470_vpu(av1_s73gc_gp_0042b988, 1U);
    av1_s73gc_c_0034b260_vppu(av1_s73gc_gp_0042b988, AV1_S73G8_RD_PTR(a0, 0x38f0), 0U);
    AV1_S73G8_WR_PTR(a0, 0x38f0, NULL);
    av1_s73gc_c_0034ab30_vpp(av1_s73gc_lui_0042b988.f0, av1_s73gc_g_00422378);
    av1_s73gc_c_0034ab30_vpp(av1_s73gc_lui_0042b988.f0, av1_s73gc_g_00422368);
    av1_s73gc_c_00287ce0_v();
    av1_s73gc_c_00349b00_vp(av1_s73gc_gp_0042b988);
}

void av1_s73gc_0012e030(u8 *a0) {
    u8 *g = av1_s73gc_lui_00421f38.f0;
    u8 *sub = AV1_S73G8_RD_PTR(g, 0x21c);
    if (AV1_S73G8_RD_S32(sub, 0x20) == 2) {
        u8 *vt = AV1_S73G8_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G8_VCALL_V0(vt, 0x404) != NULL)
#endif
        {
            AV1_S73G8_VCALL_V0(vt, 0x404)(AV1_S73G8_OFF(a0, AV1_S73G8_RD_S16(vt, 0x400)));
        }
        AV1_S73G8_WR_U32(av1_s73gc_gp_00421628, 0xac, 0U);
    } else {
        av1_s73gc_c_00136f88_vp(g);
        sub = AV1_S73G8_RD_PTR(av1_s73gc_lui_00421f38.f0, 0x21c);
        AV1_S73G8_WR_S32(sub, 0x20, 3);
        AV1_S73G8_WR_U8(av1_s73gc_gp_00421628, 0xb8, 0U);
        AV1_S73G8_WR_U32(av1_s73gc_gp_00421628, 0xb4, 0U);
    }
}

void av1_s73gc_0015f878(void *a0, void *a1) {
    u8 *g = av1_s73gc_gp_00421f38;
    u8 flag = 0U;
    u8 *p;
    u8 *q;
    u8 *vt;
    if (AV1_S73G8_RD_U32(g, 0x254) != 0U) {
        p = AV1_S73G8_RD_PTR(g, 0x24c);
    } else {
        p = NULL;
    }
    q = AV1_S73G8_RD_PTR(p, 0x3f0);
    vt = AV1_S73G8_RD_PTR(q, 0x4);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G8_VCALL_V1P(vt, 0x14) != NULL)
#endif
    {
        AV1_S73G8_VCALL_V1P(vt, 0x14)(AV1_S73G8_OFF(q, AV1_S73G8_RD_S16(vt, 0x10)), &flag);
    }
    if (flag != 0U) {
        av1_s73gc_c_002bdf98_vppi(a0, a1, 1);
    } else {
        av1_s73gc_c_002bdf98_vppi(a0, a1, 0);
    }
}

void av1_s73gc_001400e0(u8 *a0) {
    u8 *g = av1_s73gc_gp_00421628;
    if (AV1_S73G8_RD_U8(g, 0xc0) == 0U) {
        u8 *sub = AV1_S73G8_RD_PTR(a0, 0x21c);
        av1_s73gc_g_00434930.f8 = 0;
        AV1_S73G8_WR_S32(sub, 0x20, 5);
        av1_s73gc_g_00434930.f4 = 0;
    } else {
        u8 *sub = AV1_S73G8_RD_PTR(a0, 0x21c);
        av1_s73gc_g_00434930.f8 = av1_s73gc_g_00434930.f4;
        AV1_S73G8_WR_S32(sub, 0x20, 3);
        av1_s73gc_g_00434930.f4 = 33;
        AV1_S73G8_WR_U8(g, 0xb8, 0U);
        AV1_S73G8_WR_U32(g, 0xb4, 0U);
    }
    av1_s73gc_gp_00421634 = 0U;
    av1_s73gc_c_00138808_vpiu(a0, av1_s73gc_g_00434930.f4, 0U);
}

void av1_s73gc_0013dc50(u8 *a0, s32 a1) {
    u8 *sub;
    s32 idx;
    const char *s;
    if (a1 != 0) {
        av1_s73gc_c_0034df28_vpf(av1_s73gc_gp_0042b988, 1.0f);
        AV1_S73G8_WR_U8(av1_s73gc_lui_0042b988.f0, 0x7c, 0U);
        AV1_S73G8_WR_S32(av1_s73gc_lui_0042b988.f0, 0x88, 3);
    }
    av1_s73gc_c_0034e260_vpf(av1_s73gc_lui_0042b988.f0, AV1_S73G8_RD_F32(av1_s73gc_gp_00421628, 0xf4));
    av1_s73gc_c_0034e1d8_vp(av1_s73gc_gp_0042b988);
    sub = AV1_S73G8_RD_PTR(a0, 0x21c);
    idx = AV1_S73G8_RD_S32(sub, 0x4);
#if !defined(__mips__)
    if (idx < 0 || idx >= 0x36) {
        return;
    }
#endif
    s = av1_s73gc_ro_003ded38[idx].f8;
#if !defined(__mips__)
    if (s == NULL) {
        return;
    }
#endif
    if (av1_s73gc_c_00381438_ip(s) != 0) {
        av1_s73gc_c_0034b9a8_vppffi(av1_s73gc_gp_0042b988, s, 4.0f, 0.0f, 1);
    }
}

void av1_s73gc_0013dfb0(u8 *a0, u32 a1) {
    u8 *cur = (u8 *)av1_s73gc_c_00123970_pppppui(
        AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260),
        av1_s73gc_g_00422388,
        av1_s73gc_g_00420b48,
        -1,
        0U,
        1U);
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (cur != NULL) {
        if ((AV1_S73G8_RD_U32(cur, 0x3c) & 0xff00U) == a1) {
            AV1_S73G8_WR_U32(cur, 0x3c, AV1_S73G8_RD_U32(cur, 0x3c) & 0xff00U);
        }
        cur = (u8 *)av1_s73gc_c_00123990_pppppui(
            AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260),
            av1_s73gc_g_00422388,
            av1_s73gc_g_00420b48,
            -1,
            0U,
            1U);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    AV1_S73G8_WR_U8(a0, 0x3910, 0U);
}

void *av1_s73gc_00124418(void *a0, void *a1) {
    OPENTAK_ALIGNED(8) u8 buf[112];
    s32 w0;
    s32 w1;
    OPENTAK_ALIGNED(8) u8 extra[24];
    void *p;
    void *ret;
    (void)a0;
    av1_s73gc_c_003821d0_vppp(buf, av1_s73gc_g_00421d20, a1);
    p = av1_s73gc_c_0021ab18_pppp(buf, &w0, &w1);
    do {
        av1_s73gc_c_00125190_v();
    } while (av1_s73gc_c_0021b170_ippppp(p, NULL, NULL, NULL, extra) != 1);
    av1_s73gc_c_0021b238_vp(p);
    av1_s73gc_c_0028c080_v();
    av1_s73gc_c_0028c068_vi(2);
    av1_s73gc_c_0028c068_vi(8);
    av1_s73gc_c_0028c068_vi(4);
    av1_s73gc_c_0028c1f8_vpiiiii(buf, w0, w1, 0, 0, 0);
    ret = av1_s73gc_c_0028c0a8_p();
    if (ret == NULL) {
        av1_s73gc_gp_00429668 = NULL;
    } else {
        av1_s73gc_gp_00429668 = av1_s73gc_ro_003df3b8;
    }
    return ret;
}

void av1_s73gc_001232b0(void *a0, s32 a1, void *a2, void *a3) {
    u8 *p = (u8 *)av1_s73gc_c_00123970_pppppui(a0, av1_s73gc_g_00421c18, a2, a1, 0U, 7U);
    AV1_S73G8_WR_PTR(a0, 0x0, p);
    if (p == NULL) {
        av1_s73gc_c_001237a0_vpppppp(AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260), av1_s73gc_g_00421c18, a2, a1, a3);
        p = (u8 *)av1_s73gc_c_00123970_pppppui(a0, av1_s73gc_g_00421c18, a2, a1, 0U, 7U);
        AV1_S73G8_WR_PTR(a0, 0x0, p);
    }
    if (AV1_S73G8_RD_S32(AV1_S73G8_RD_PTR(a0, 0x0), 0x38) == AV1_S73G8_RD_S32(AV1_S73G8_RD_PTR(av1_s73gc_lui_00421f38.f0, 0x21c), 0x4)) {
        av1_s73gc_c_0013d530_vpp(av1_s73gc_lui_00421f38.f0, NULL);
    } else {
        av1_s73gc_c_00141040_vp(AV1_S73G8_RD_PTR(av1_s73gc_gp_00421628, 0x51e0));
        av1_s73gc_c_00137c18_vpfi(av1_s73gc_lui_00421f38.f0, 0.5f, 1);
        av1_s73gc_c_00138808_vpiu(av1_s73gc_lui_00421f38.f0, AV1_S73G8_RD_S32(AV1_S73G8_RD_PTR(a0, 0x0), 0x38), 0U);
    }
}

void *av1_s73gc_00121420(u8 *a0) {
    av1_s73gc_c_002d6ed0_pp(a0);
    AV1_S73G8_WR_PTR(a0, 0xa8, av1_s73gc_ro_00408c80);
    av1_s73gc_c_00123210_vp(AV1_S73G8_OFF(a0, 260));
    av1_s73gc_00123f30(AV1_S73G8_OFF(a0, 20756));
    av1_s73gc_c_001242a8_vp(AV1_S73G8_OFF(a0, 20952));
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1010, 464U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1030, 384U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1048, 496U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1068, 1184U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1080, 1376U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f10a0, 1616U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f10b8, 1968U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f10d8, 1472U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f10f8, 1312U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1118, 1744U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1130, 1264U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1148, 2336U);
    av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f1168, 1568U);
    AV1_S73G8_WR_U32(a0, 0xc4, 0U);
    av1_s73gc_gp_00421628 = a0;
    AV1_S73G8_WR_S32(a0, 0x100, -1);
    AV1_S73G8_WR_U8(a0, 0xfc, 0U);
    AV1_S73G8_WR_U8(a0, 0xc0, 0U);
    AV1_S73G8_WR_U8(a0, 0xc1, 0U);
    return a0;
}

void av1_s73gc_001408c0(u8 *a0, void *a1) {
    s32 prev_f4 = av1_s73gc_g_00434930.f4;
    u8 *prev_20 = AV1_S73G8_RD_PTR(a0, 0x20);
    u8 *prev_18 = AV1_S73G8_RD_PTR(a0, 0x18);
    u8 *cur_20;
    av1_s73gc_g_00434930.f4 = 98;
    cur_20 = AV1_S73G8_OFF(AV1_S73G8_RD_PTR(a0, 0x2c), 0xfd0);
    AV1_S73G8_WR_PTR(a0, 0x20, cur_20);
    AV1_S73G8_WR_S32(cur_20, 0x3c, av1_s73gc_g_00434930.f4);
    if (a1 != NULL) {
        u8 *sub = AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260);
        u8 *vt = AV1_S73G8_RD_PTR(sub, 0x500c);
        void *res = NULL;
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G8_VCALL_PP0(vt, 0xc) != NULL)
#endif
        {
            res = AV1_S73G8_VCALL_PP0(vt, 0xc)(AV1_S73G8_OFF(sub, AV1_S73G8_RD_S16(vt, 0x8)));
        }
        cur_20 = AV1_S73G8_RD_PTR(a0, 0x20);
        AV1_S73G8_WR_PTR(cur_20, 0x4, res);
        {
            u8 *g = av1_s73gc_lui_0042a8f8.f0;
            u8 *gvt = AV1_S73G8_RD_PTR(g, 0x8);
            u32 arg = AV1_S73G8_RD_U32(AV1_S73G8_RD_PTR(a0, 0x20), 0x4);
            void *mem = NULL;
#if !defined(__mips__)
            if (gvt != NULL && AV1_S73G8_VCALL_PPu(gvt, 0x9c) != NULL)
#endif
            {
                mem = AV1_S73G8_VCALL_PPu(gvt, 0x9c)(AV1_S73G8_OFF(g, AV1_S73G8_RD_S16(gvt, 0x98)), arg);
            }
            AV1_S73G8_WR_PTR(a0, 0x18, mem);
            sub = AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260);
            vt = AV1_S73G8_RD_PTR(sub, 0x500c);
#if !defined(__mips__)
            if (vt != NULL && AV1_S73G8_VCALL_VPP(vt, 0x14) != NULL)
#endif
            {
                AV1_S73G8_VCALL_VPP(vt, 0x14)(AV1_S73G8_OFF(sub, AV1_S73G8_RD_S16(vt, 0x10)), mem, a1);
            }
        }
        av1_s73gc_c_00143448_vpi(a0, av1_s73gc_g_00434930.f4);
    } else {
        u8 *g = av1_s73gc_lui_0042a8f8.f0;
        u8 *gvt = AV1_S73G8_RD_PTR(g, 0x8);
        u32 arg = AV1_S73G8_RD_U32(AV1_S73G8_RD_PTR(a0, 0x20), 0x4);
        void *mem = NULL;
        void *mem2;
        u8 *sub;
        u8 *vt;
#if !defined(__mips__)
        if (gvt != NULL && AV1_S73G8_VCALL_PPu(gvt, 0x9c) != NULL)
#endif
        {
            mem = AV1_S73G8_VCALL_PPu(gvt, 0x9c)(AV1_S73G8_OFF(g, AV1_S73G8_RD_S16(gvt, 0x98)), arg);
        }
        AV1_S73G8_WR_PTR(a0, 0x18, mem);
        mem2 = av1_s73gc_c_002c72c8_ppp(
            AV1_S73G8_OFF(AV1_S73G8_RD_PTR(a0, 0x30), AV1_S73G8_RD_S32(AV1_S73G8_RD_PTR(a0, 0x20), 0x68)),
            mem);
        AV1_S73G8_WR_PTR(a0, 0x18, mem2);
        sub = AV1_S73G8_OFF(av1_s73gc_gp_00421628, 260);
        vt = AV1_S73G8_RD_PTR(sub, 0x500c);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G8_VCALL_VPP(vt, 0x14) != NULL)
#endif
        {
            AV1_S73G8_VCALL_VPP(vt, 0x14)(AV1_S73G8_OFF(sub, AV1_S73G8_RD_S16(vt, 0x10)), mem2, NULL);
        }
    }
    if (a1 == NULL) {
        u8 *g = av1_s73gc_gp_0042a8f8;
        u8 *gvt;
        av1_s73gc_0013dfb0(av1_s73gc_gp_00421f38, 0x300U);
        g = av1_s73gc_lui_0042a8f8.f0;
        gvt = AV1_S73G8_RD_PTR(g, 0x8);
#if !defined(__mips__)
        if (gvt != NULL && AV1_S73G8_VCALL_V1P(gvt, 0xa4) != NULL)
#endif
        {
            AV1_S73G8_VCALL_V1P(gvt, 0xa4)(AV1_S73G8_OFF(g, AV1_S73G8_RD_S16(gvt, 0xa0)), AV1_S73G8_RD_PTR(a0, 0x18));
        }
    } else {
        u8 *g = av1_s73gc_gp_0042a8f8;
        u8 *gvt = AV1_S73G8_RD_PTR(g, 0x8);
#if !defined(__mips__)
        if (gvt != NULL && AV1_S73G8_VCALL_V1P(gvt, 0xa4) != NULL)
#endif
        {
            AV1_S73G8_VCALL_V1P(gvt, 0xa4)(AV1_S73G8_OFF(g, AV1_S73G8_RD_S16(gvt, 0xa0)), AV1_S73G8_RD_PTR(a0, 0x18));
        }
    }
    av1_s73gc_g_00434930.f4 = prev_f4;
    AV1_S73G8_WR_PTR(a0, 0x20, prev_20);
    AV1_S73G8_WR_PTR(a0, 0x18, prev_18);
}
