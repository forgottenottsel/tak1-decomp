#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 GameCore/Cutscene (-G0 -fno-common). */

typedef void (*Av1S73G0V0Fn)(void *self);
typedef void (*Av1S73G0V1PFn)(void *self, const void *a1);
typedef void *(*Av1S73G0PPuFn)(void *self, u32 a1);
typedef void (*Av1S73G0V5Fn)(void *self, void *a1, u8 a2, s8 a3, s8 a4);
typedef void *(*Av1S73G0PP0Fn)(void *self);
typedef void (*Av1S73G0VP2Fn)(void *self, void *a1, void *a2);
typedef void (*Av1S73G0VPFFn)(void *self, f32 f1);
typedef void (*Av1S73G0VPFFFn)(void *self, f32 f1, f32 f2);
typedef void (*Av1S73G0VPFFFFFn)(void *self, f32 f1, f32 f2, f32 f3, f32 f4);
typedef void (*Av1S73G0VPIIIIFn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef void (*Av1S73G0VPIFFFn)(void *self, s32 a1, f32 f1, f32 f2, f32 f3);
typedef void (*Av1S73G0VPIFFFFn)(void *self, s32 a1, f32 f1, f32 f2, f32 f3, f32 f4);
typedef void (*Av1S73G0VPIIIIIFn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
typedef void (*Av1S73G0VPPFn)(void *self, void *a1, void *a2);
typedef void (*Av1S73G0VPPUFn)(void *self, void *a1, u32 a2);
typedef s32 (*Av1S73G0PSIIPFn)(void *self, s32 a1, s32 *a2);

typedef struct { s16 d; s16 pad; Av1S73G0V0Fn fn; } Av1S73G0VSlot0;
typedef struct { s16 d; s16 pad; Av1S73G0V1PFn fn; } Av1S73G0VSlot1P;
typedef struct { s16 d; s16 pad; Av1S73G0VPFFn fn; } Av1S73G0VSlotVPF;
typedef struct { s16 d; s16 pad; Av1S73G0VPFFFn fn; } Av1S73G0VSlotVPFF;
typedef struct { s16 d; s16 pad; Av1S73G0VPFFFFFn fn; } Av1S73G0VSlotVPFFFF;
typedef struct { s16 d; s16 pad; Av1S73G0PPuFn fn; } Av1S73G0VSlotPPU;

typedef struct {
    const char *f0;
    const char *f4;
    const char *f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S73GcG03DED38;

typedef struct {
    const void *f0;
    s32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S73GcG04095A0;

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
} Av1S73GcG0434930;

typedef struct {
    u32 lo;
    u32 hi;
} Av1S73GcU64Pair;

#if defined(__mips__)
typedef struct {
    u32 pad0 : 7;
    u32 b7 : 1;
    u32 pad8 : 24;
} Av1S73G0Bit7;
#endif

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

static inline u8 av1_s73gc_g0_rd_u8(const void *b, s32 o) { u8 v = 0U; if (b == NULL) return 0U; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s73gc_g0_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s73gc_g0_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s73gc_g0_rd_u32(const void *b, s32 o) { u32 v = 0U; if (b == NULL) return 0U; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s73gc_g0_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b == NULL) return 0.0f; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline Av1S73GcU64Pair av1_s73gc_g0_rd_u64p(const void *b, s32 o) { Av1S73GcU64Pair v = { 0U, 0U }; if (b == NULL) return v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s73gc_g0_wr_u8(void *b, s32 o, u8 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g0_wr_s32(void *b, s32 o, s32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g0_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g0_wr_f32(void *b, s32 o, f32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_g0_wr_u64p(void *b, s32 o, Av1S73GcU64Pair v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }

static inline Av1S73G0V0Fn av1_s73gc_g0_fn_v0(const void *vt, s32 o) { Av1S73G0V0Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0PPuFn av1_s73gc_g0_fn_ppu(const void *vt, s32 o) { Av1S73G0PPuFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0V5Fn av1_s73gc_g0_fn_v5(const void *vt, s32 o) { Av1S73G0V5Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static __attribute__((unused)) inline Av1S73G0VP2Fn av1_s73gc_g0_fn_vp2(const void *vt, s32 o) { Av1S73G0VP2Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0PP0Fn av1_s73gc_g0_fn_pp0(const void *vt, s32 o) { Av1S73G0PP0Fn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPFFn av1_s73gc_g0_fn_vpf(const void *vt, s32 o) { Av1S73G0VPFFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0V1PFn av1_s73gc_g0_fn_v1p(const void *vt, s32 o) { Av1S73G0V1PFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPFFFn av1_s73gc_g0_fn_vpff(const void *vt, s32 o) { Av1S73G0VPFFFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPFFFFFn av1_s73gc_g0_fn_vpffff(const void *vt, s32 o) { Av1S73G0VPFFFFFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0PSIIPFn av1_s73gc_g0_fn_psiip(const void *vt, s32 o) { Av1S73G0PSIIPFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPIIIIFn av1_s73gc_g0_fn_vpiiii(const void *vt, s32 o) { Av1S73G0VPIIIIFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPIFFFn av1_s73gc_g0_fn_vpifff(const void *vt, s32 o) { Av1S73G0VPIFFFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPIFFFFn av1_s73gc_g0_fn_vpiffff(const void *vt, s32 o) { Av1S73G0VPIFFFFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPIIIIIFn av1_s73gc_g0_fn_vpiiiii(const void *vt, s32 o) { Av1S73G0VPIIIIIFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S73G0VPPFn av1_s73gc_g0_fn_vpp(const void *vt, s32 o) { Av1S73G0VPPFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static __attribute__((unused)) inline Av1S73G0VPPUFn av1_s73gc_g0_fn_vppu(const void *vt, s32 o) { Av1S73G0VPPUFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S73G0_OFF(b, o)          ((b) != NULL ? (u8 *)(b) + (s32)(o) : (u8 *)NULL)
#define AV1_S73G0_RD_PTR(b, o)       av1_s73gc_ptr32_read((b), (o))
#define AV1_S73G0_WR_PTR(b, o, v)    av1_s73gc_ptr32_write((b), (o), (v))
#define AV1_S73G0_RD_U8(b, o)        av1_s73gc_g0_rd_u8((b), (o))
#define AV1_S73G0_RD_S16(b, o)       av1_s73gc_g0_rd_s16((b), (o))
#define AV1_S73G0_RD_S32(b, o)       av1_s73gc_g0_rd_s32((b), (o))
#define AV1_S73G0_RD_U32(b, o)       av1_s73gc_g0_rd_u32((b), (o))
#define AV1_S73G0_RD_F32(b, o)       av1_s73gc_g0_rd_f32((b), (o))
#define AV1_S73G0_RD_U64P(b, o)      av1_s73gc_g0_rd_u64p((b), (o))
#define AV1_S73G0_WR_U8(b, o, v)     av1_s73gc_g0_wr_u8((b), (o), (v))
#define AV1_S73G0_WR_S32(b, o, v)    av1_s73gc_g0_wr_s32((b), (o), (v))
#define AV1_S73G0_WR_U32(b, o, v)    av1_s73gc_g0_wr_u32((b), (o), (v))
#define AV1_S73G0_WR_F32(b, o, v)    av1_s73gc_g0_wr_f32((b), (o), (v))
#define AV1_S73G0_WR_U64P(b, o, v)   av1_s73gc_g0_wr_u64p((b), (o), (v))
#define AV1_S73G0_VCALL_V0(vt, o)    av1_s73gc_g0_fn_v0((vt), (o))
#define AV1_S73G0_VCALL_PPU(vt, o)   av1_s73gc_g0_fn_ppu((vt), (o))
#define AV1_S73G0_VCALL_V5(vt, o)       av1_s73gc_g0_fn_v5((vt), (o))
#define AV1_S73G0_VCALL_VP2(vt, o)      av1_s73gc_g0_fn_vp2((vt), (o))
#define AV1_S73G0_VCALL_PP0(vt, o)      av1_s73gc_g0_fn_pp0((vt), (o))
#define AV1_S73G0_VCALL_VPF(vt, o)      av1_s73gc_g0_fn_vpf((vt), (o))
#define AV1_S73G0_VCALL_V1P(vt, o)      av1_s73gc_g0_fn_v1p((vt), (o))
#define AV1_S73G0_VCALL_VPFF(vt, o)     av1_s73gc_g0_fn_vpff((vt), (o))
#define AV1_S73G0_VCALL_VPFFFF(vt, o)   av1_s73gc_g0_fn_vpffff((vt), (o))
#define AV1_S73G0_VCALL_PSIIP(vt, o)    av1_s73gc_g0_fn_psiip((vt), (o))
#define AV1_S73G0_VCALL_VPIIII(vt, o)   av1_s73gc_g0_fn_vpiiii((vt), (o))
#define AV1_S73G0_VCALL_VPIFFF(vt, o)   av1_s73gc_g0_fn_vpifff((vt), (o))
#define AV1_S73G0_VCALL_VPIFFFF(vt, o)  av1_s73gc_g0_fn_vpiffff((vt), (o))
#define AV1_S73G0_VCALL_VPIIIII(vt, o)  av1_s73gc_g0_fn_vpiiiii((vt), (o))
#define AV1_S73G0_VCALL_VPP(vt, o)      av1_s73gc_g0_fn_vpp((vt), (o))
#define AV1_S73G0_VCALL_VPPU(vt, o)     av1_s73gc_g0_fn_vppu((vt), (o))
static inline void av1_s73gc_g0_inv_v0(u8 *obj, const void *vt, s32 so) {
    if (vt != NULL) {
        Av1S73G0V0Fn fn = av1_s73gc_g0_fn_v0(vt, so + 4);
        if (fn != NULL) fn(AV1_S73G0_OFF(obj, av1_s73gc_g0_rd_s16(vt, so)));
    }
}
static inline void av1_s73gc_g0_inv_v1p(u8 *obj, const void *vt, s32 so, const void *a1) {
    if (vt != NULL) {
        Av1S73G0V1PFn fn = av1_s73gc_g0_fn_v1p(vt, so + 4);
        if (fn != NULL) fn(AV1_S73G0_OFF(obj, av1_s73gc_g0_rd_s16(vt, so)), a1);
    }
}
static inline void av1_s73gc_g0_inv_vpffff(u8 *obj, const void *vt, s32 so, f32 f1, f32 f2, f32 f3, f32 f4) {
    if (vt != NULL) {
        Av1S73G0VPFFFFFn fn = av1_s73gc_g0_fn_vpffff(vt, so + 4);
        if (fn != NULL) fn(AV1_S73G0_OFF(obj, av1_s73gc_g0_rd_s16(vt, so)), f1, f2, f3, f4);
    }
}
static inline void *av1_s73gc_g0_inv_ppu(u8 *obj, const void *vt, s32 so, u32 a1) {
    if (vt != NULL) {
        Av1S73G0PPuFn fn = av1_s73gc_g0_fn_ppu(vt, so + 4);
        if (fn != NULL) return fn(AV1_S73G0_OFF(obj, av1_s73gc_g0_rd_s16(vt, so)), a1);
    }
    return NULL;
}
#define AV1_S73G0_INV_V0(obj, vt_expr, so)             av1_s73gc_g0_inv_v0((obj), (vt_expr), (so))
#define AV1_S73G0_INV_V1P(obj, vt_expr, so, a1)        av1_s73gc_g0_inv_v1p((obj), (vt_expr), (so), (a1))
#define AV1_S73G0_INV_VPFFFF(obj, vt_expr, so, f1, f2, f3, f4) av1_s73gc_g0_inv_vpffff((obj), (vt_expr), (so), (f1), (f2), (f3), (f4))
#define AV1_S73G0_INV_PPU(obj, vt_expr, so, a1)        av1_s73gc_g0_inv_ppu((obj), (vt_expr), (so), (a1))
#else
#define AV1_S73G0_OFF(b, o)             ((u8 *)(b) + (o))
#define AV1_S73G0_RD_PTR(b, o)          (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S73G0_WR_PTR(b, o, v)       (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S73G0_RD_U8(b, o)           (*(u8 *)((const u8 *)(b) + (o)))
#define AV1_S73G0_RD_S16(b, o)          (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S73G0_RD_S32(b, o)          (*(s32 *)((const u8 *)(b) + (o)))
#define AV1_S73G0_RD_U32(b, o)          (*(u32 *)((const u8 *)(b) + (o)))
#define AV1_S73G0_RD_F32(b, o)          (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S73G0_RD_U64P(b, o)         (*(Av1S73GcU64Pair *)((const u8 *)(b) + (o)))
#define AV1_S73G0_WR_U8(b, o, v)        (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G0_WR_S32(b, o, v)       (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G0_WR_U32(b, o, v)       (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G0_WR_F32(b, o, v)       (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G0_WR_U64P(b, o, v)      (*(Av1S73GcU64Pair *)((u8 *)(b) + (o)) = (v))
#define AV1_S73G0_VCALL_V0(vt, o)       (*(Av1S73G0V0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_PPU(vt, o)      (*(Av1S73G0PPuFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_V5(vt, o)       (*(Av1S73G0V5Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VP2(vt, o)      (*(Av1S73G0VP2Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_PP0(vt, o)      (*(Av1S73G0PP0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPF(vt, o)      (*(Av1S73G0VPFFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_V1P(vt, o)      (*(Av1S73G0V1PFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPFF(vt, o)     (*(Av1S73G0VPFFFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPFFFF(vt, o)   (*(Av1S73G0VPFFFFFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_PSIIP(vt, o)    (*(Av1S73G0PSIIPFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPIIII(vt, o)   (*(Av1S73G0VPIIIIFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPIFFF(vt, o)   (*(Av1S73G0VPIFFFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPIFFFF(vt, o)  (*(Av1S73G0VPIFFFFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPIIIII(vt, o)  (*(Av1S73G0VPIIIIIFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPP(vt, o)      (*(Av1S73G0VPPFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_VCALL_VPPU(vt, o)     (*(Av1S73G0VPPUFn *)((const u8 *)(vt) + (o)))
#define AV1_S73G0_INV_V0(obj, vt_expr, so) \
    (((const Av1S73G0VSlot0 *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G0_OFF((obj), ((const Av1S73G0VSlot0 *)(vt_expr))[(so) / 8].d)))
#define AV1_S73G0_INV_V1P(obj, vt_expr, so, a1) \
    (((const Av1S73G0VSlot1P *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G0_OFF((obj), ((const Av1S73G0VSlot1P *)(vt_expr))[(so) / 8].d), (a1)))
#define AV1_S73G0_INV_VPFFFF(obj, vt_expr, so, f1, f2, f3, f4) \
    (((const Av1S73G0VSlotVPFFFF *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G0_OFF((obj), ((const Av1S73G0VSlotVPFFFF *)(vt_expr))[(so) / 8].d), (f1), (f2), (f3), (f4)))
#define AV1_S73G0_INV_PPU(obj, vt_expr, so, a1) \
    (((const Av1S73G0VSlotPPU *)(vt_expr))[(so) / 8].fn( \
        AV1_S73G0_OFF((obj), ((const Av1S73G0VSlotPPU *)(vt_expr))[(so) / 8].d), (a1)))
#endif

extern Av1S73GcG03DED38 av1_s73gc_ro_003ded38[];
extern Av1S73GcG04095A0 av1_s73gc_ro_004095a0[];
extern const f32 av1_s73gc_ro_003da3a0[];
extern const s32 av1_s73gc_ro_003e5700[];
extern u8 av1_s73gc_ro_003ed2e0[];
extern u8 av1_s73gc_ro_003ed3a8[];
extern u8 av1_s73gc_ro_003ed3c8[];
extern u8 av1_s73gc_ro_003ed470[];
extern const char av1_s73gc_ro_003ef9b8[];
extern const char av1_s73gc_ro_003efe70[];
extern const char av1_s73gc_ro_003f01c8[];
extern const char av1_s73gc_ro_003f1260[];
extern const char av1_s73gc_ro_003f1278[];
extern const char av1_s73gc_ro_003f1c48[];
extern u8 av1_s73gc_ro_003f36b8[];
extern u8 av1_s73gc_ro_003fe768[];
extern u8 av1_s73gc_ro_003fe830[];
extern u8 av1_s73gc_ro_003fe850[];
extern u8 av1_s73gc_ro_003fe8f8[];
extern u8 av1_s73gc_ro_003ff5d0[];
extern u8 av1_s73gc_ro_003ff698[];
extern u8 av1_s73gc_ro_003ff6b8[];
extern u8 av1_s73gc_ro_003ff760[];
extern u8 av1_s73gc_ro_003ff940[];
extern u8 av1_s73gc_ro_003ff960[];
extern u8 av1_s73gc_ro_003ffa08[];
extern u8 av1_s73gc_ro_00400a50[];
extern u8 av1_s73gc_ro_00400b18[];
extern u8 av1_s73gc_ro_00400b38[];
extern u8 av1_s73gc_ro_00400be0[];
extern u8 av1_s73gc_ro_00400e28[];
extern u8 av1_s73gc_ro_00400ee8[];
extern u8 av1_s73gc_ro_004010f0[];
extern u8 av1_s73gc_ro_004011b0[];
extern u8 av1_s73gc_ro_00403b58[];
extern u8 av1_s73gc_ro_00403b98[];
extern u8 av1_s73gc_ro_004044a8[];
extern u8 av1_s73gc_ro_00406090[];
extern u8 av1_s73gc_ro_004060f0[];
extern u8 av1_s73gc_ro_00407388[];
extern u8 av1_s73gc_ro_00407b38[];
extern u8 av1_s73gc_ro_00408580[];
extern u8 av1_s73gc_ro_00408940[];
extern u8 av1_s73gc_ro_00414798[];
extern u8 av1_s73gc_ro_00414858[];
extern u8 av1_s73gc_ro_00422368[];
extern u8 av1_s73gc_ro_00422378[];
extern u8 av1_s73gc_ro_004227c0[];

extern f32 av1_s73gc_g_00420b08;
extern u8 av1_s73gc_g_00420b48[];
extern f32 av1_s73gc_g_00420b5c;
extern const char av1_s73gc_g_00420dc0[];
extern const char av1_s73gc_g_00420e88[];
extern const char av1_s73gc_g_00420f20[];
extern const char av1_s73gc_g_00420f28[];
extern const char av1_s73gc_g_00420f38[];
extern u8 *av1_s73gc_g_00421628;
extern const char av1_s73gc_g_00421c10[];
extern const u8 av1_s73gc_g_00421d10[];
extern u8 *av1_s73gc_g_00421f38;
extern const char av1_s73gc_g_004221b0[];
extern const char av1_s73gc_g_00422358[];
extern const char av1_s73gc_g_00422368[];
extern const char av1_s73gc_g_00422378[];
extern const char av1_s73gc_g_00422380[];
extern u8 *av1_s73gc_g_0042820c;
extern u8 *av1_s73gc_g_00429030;
extern u8 *av1_s73gc_g_0042a8f8;
extern u8 *av1_s73gc_gp_0042a8fc;
extern u8 *av1_s73gc_g_0042ad84;
extern u8 *av1_s73gc_g_0042b988;
extern u32 av1_s73gc_g_0042c670;
extern u32 av1_s73gc_g_0042c6a8;
extern u32 av1_s73gc_g_0042c6b0;
extern u32 av1_s73gc_g_0042c6e0;
extern u32 av1_s73gc_g_0042c820;
extern u32 av1_s73gc_g_0042c824;
extern Av1S73GcG0434930 av1_s73gc_g_0042c890;
extern u8 av1_s73gc_g_0042c8a0[];
extern u8 av1_s73gc_g_0042c910[];
extern u8 av1_s73gc_g_0042c920[];
extern u8 av1_s73gc_g_0042c950[];
extern u8 av1_s73gc_g_0042c970[];
extern u32 av1_s73gc_g_0042c980;
extern u32 av1_s73gc_g_0042c984;
extern u8 av1_s73gc_g_0042d780[];
extern u8 av1_s73gc_g_004338c0[];
extern Av1S73GcG0434930 av1_s73gc_g_00434930;
extern u32 av1_s73gc_g_00434934;
extern u8 av1_s73gc_g_00434b50[];
extern u32 av1_s73gc_g_0043f9dc;
extern u8 *av1_s73gc_g_00440f64;
extern u8 *av1_s73gc_g_00444360;

extern void av1_s73gc_c_00108120_vp(void *);
extern s32 av1_s73gc_c_0010b390_piii(void *, s32, s32, s32);
extern s32 av1_s73gc_c_0010c970_ipi(void *, s32);
extern void av1_s73gc_c_0010ed88_vp(void *);
extern void av1_s73gc_c_0010ff90_vpu(void *, u32);
extern void av1_s73gc_c_00114090_vp(void *);
extern void av1_s73gc_c_00122f18_vpu(void *, u32);
extern void av1_s73gc_c_00123158_vp(void *);
extern void av1_s73gc_c_00123188_vp(void *);
extern void av1_s73gc_c_00123e90_vp(void *);
extern void av1_s73gc_c_0012d460_vp(void *);
extern void *av1_s73gc_c_0012e1d8_p(void);
extern void av1_s73gc_c_00141678_vp(void *);
extern s32 av1_s73gc_c_00141678_ip(void *);
extern s32 av1_s73gc_c_00141878_ip(void *);
extern void av1_s73gc_c_00141998_vpu(void *, u32);
extern s32 av1_s73gc_c_00141ec8_ip(void *);
extern s32 av1_s73gc_c_001432c8_ippp(void *, void *, void *);
extern void av1_s73gc_c_0014eea8_vpiii(void *, s32, s32, s32);
extern void *av1_s73gc_c_0014f808_vp(void *);
extern void av1_s73gc_c_0014f920_vp(void *);
extern void av1_s73gc_c_0014fb60_v(void);
extern u8 av1_s73gc_c_0014fc98_uppp(void *, void *, void *);
extern void av1_s73gc_c_001514f0_vpu(void *, u32);
extern s32 av1_s73gc_c_001b0ad8_ipp(void *, void *);
extern void av1_s73gc_c_001b93c0_vpu(void *, u32);
extern void av1_s73gc_c_001c48a8_vpu(void *, u32);
extern void av1_s73gc_c_002174f0_vpppp(const void *, ...);
extern void av1_s73gc_c_0021d098_vp(void *);
extern void *av1_s73gc_c_0021d158_pu(u32);
extern void *av1_s73gc_c_0021d208_pu(u32);
extern void av1_s73gc_c_0021d2b8_vp(void *);
extern void av1_s73gc_c_0021f8a0_vf(f32);
extern void av1_s73gc_c_00250340_vf(f32);
extern void av1_s73gc_c_00274de8_vpi(void *, s32);
extern void *av1_s73gc_c_002ae140_pp(void *);
extern void *av1_s73gc_c_002ae188_ppu(void *, u32);
extern void *av1_s73gc_c_002be098_ppp(void *, void *);
extern void *av1_s73gc_c_002bfd28_ppu(void *, u32);
extern void av1_s73gc_c_002dd198_vp(void *);
extern void av1_s73gc_c_002dd218_vp(void *);
extern void *av1_s73gc_c_002f8b20_vp(void *);
extern void *av1_s73gc_c_0030bc98_vpp(void *, void *);
extern void *av1_s73gc_c_0030d7f8_vpp(void *, void *);
extern void *av1_s73gc_c_00324b80_vpp(void *, void *);
extern void av1_s73gc_c_00335148_v(void);
extern void av1_s73gc_c_0033b0f8_vpfu(void *, f32, u32);
extern void *av1_s73gc_c_0033b5d0_vp(void *);
extern void *av1_s73gc_c_0033f410_vp(void *);
extern void av1_s73gc_c_0033f5a8_vpp(void *, void *);
extern void av1_s73gc_c_0033fcd8_vp(void *);
extern void av1_s73gc_c_00343a58_vp(void *);
extern void av1_s73gc_c_00343d40_vp(void *);
extern void av1_s73gc_c_00349470_vpu(void *, u32);
extern void av1_s73gc_c_0034df28_vpf(void *, f32);
extern void av1_s73gc_c_0034e128_vp(void *);
extern void av1_s73gc_c_00380c84_vppu(void *, void *, u32);
extern void av1_s73gc_c_00380e38_vpui(void *, s32, u32);
extern void av1_s73gc_c_0038131c_vpp(void *, void *);
extern s32 av1_s73gc_c_00385298_ipp(const void *, const void *);

extern void av1_s73gc_c_00105dd0_vp(void *);
extern void av1_s73gc_c_0010b550_vp(void *);
extern void av1_s73gc_c_0010f608_v(void);
extern s32 av1_s73gc_c_0010ff98_ip(void *);
extern void *av1_s73gc_c_0010ffb8_pp(void *);
extern void *av1_s73gc_c_00123970_pppppui(void *, const void *, const void *, s32, u32, u32);
extern void *av1_s73gc_c_00123990_pppppui(void *, const void *, const void *, s32, u32, u32);
extern void av1_s73gc_c_00123ad0_vpp(void *, void *);
extern void *av1_s73gc_c_0012e1e0_pp(void *);
extern void *av1_s73gc_c_0013fed0_p(void);
extern void av1_s73gc_c_0013fed8_vp(void *);
extern void *av1_s73gc_c_001404b0_pp(void *);
extern void av1_s73gc_c_00140518_vp(void *);
extern void av1_s73gc_001404b8(u8 *);
extern void av1_s73gc_00140518(u8 *);
void av1_s73gc_00140840(u8 *a0, u32 a1);
void av1_s73gc_0012e470(u8 *a0);
extern s32 av1_s73gc_c_00140670_ipi(void *, s32);
extern void av1_s73gc_c_001429a0_vp(void *);
extern void av1_s73gc_c_00142a48_vpu(void *, u32);
extern void av1_s73gc_c_00143928_vpi(void *, s32);
extern s32 av1_s73gc_c_00143df0_ipp(void *, void *);
extern void av1_s73gc_c_001472d0_vppppppp(void *, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void av1_s73gc_c_00158aa8_vp(void *);
extern s32 av1_s73gc_c_001b9440_ip(void *);
extern void av1_s73gc_c_0020c658_vpiff(void *, s32, f32, f32);
extern void av1_s73gc_c_0020d3f0_vpi(void *, s32);
extern void av1_s73gc_c_0020d410_vpi(void *, s32);
extern void av1_s73gc_c_002503f0_vi(s32);
extern void *av1_s73gc_c_00252bb0_ppppii(void *, void *, void *, s32, s32);
extern void av1_s73gc_c_00252e90_vpi(void *, s32);
extern void av1_s73gc_c_00267cf8_vpp(void *, void *);
extern void av1_s73gc_c_002753a0_viipf(s32, s32, void *, f32);
extern void av1_s73gc_c_00275d00_viiiiiffffff(s32, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32);
extern void *av1_s73gc_c_002874f8_pp(const void *);
extern void av1_s73gc_c_00287bc8_vpii(void *, s32, s32);
extern void av1_s73gc_c_00287d70_vi(s32);
extern void av1_s73gc_c_00287da0_viff(s32, f32, f32);
extern void av1_s73gc_c_00287e28_vp(void *);
extern void av1_s73gc_c_00287f88_v(void);
extern void *av1_s73gc_c_00288540_p(void);
extern void av1_s73gc_c_00288920_vppp(void *, void *, void *);
extern void av1_s73gc_c_002889f0_vpppiiii(void *, void *, void *, s32, s32, s32, s32);
extern void *av1_s73gc_c_00287fe0_vpuff(const void *, u32, f32, f32);
extern void av1_s73gc_c_0028edb0_vp(void *);
extern void av1_s73gc_c_00298b58_vppl(const void *, void *, s32);
extern void *av1_s73gc_c_00298c70_ppp(void *, void *);
extern void av1_s73gc_c_00299a80_vp(void *);
extern void av1_s73gc_c_002aa0b8_vp(void *);
extern void av1_s73gc_c_002aeca8_viiii(s32, s32, s32, s32);
extern void *av1_s73gc_c_002ae118_pp(void *);
extern void av1_s73gc_c_002af738_vpp(void *, void *);
extern void av1_s73gc_c_002be8f8_vf(f32);
extern void *av1_s73gc_c_002c2328_pip(s32, void *);
extern void *av1_s73gc_c_002c72c8_ppp(void *, void *);
extern void av1_s73gc_c_002c7398_vp(void *);
extern void av1_s73gc_c_002df280_vp(void *);
extern void av1_s73gc_c_002ee030_vpp(void *, void *);
extern void av1_s73gc_c_002fbaa8_vpp(void *, void *);
extern void av1_s73gc_c_00324cb8_vpp(void *, void *);
extern void av1_s73gc_c_00334388_vi(s32);
extern void av1_s73gc_c_00334750_vpff(void *, f32, f32);
extern void av1_s73gc_c_00334980_vp(void *);
extern void av1_s73gc_c_00334b58_vpi(void *, s32);
extern void av1_s73gc_c_00334bb8_vpi(void *, s32);
extern void *av1_s73gc_c_00335de0_pp(void *);
extern void av1_s73gc_c_0033a9f0_vpu(void *, u32);
extern void av1_s73gc_c_0033aaa8_vpfu(void *, f32, u32);
extern void av1_s73gc_c_0033b310_vpp(void *, const void *);
extern s32 av1_s73gc_c_0033b3e0_ip(void *);
extern void av1_s73gc_c_0033bc00_vppi(void *, const void *, s32);
extern void av1_s73gc_c_0033bd40_vp(void *);
extern void av1_s73gc_c_0033bdf0_vpp(void *, void *);
extern void av1_s73gc_c_0033bfb8_vpp(void *, const void *);
extern void av1_s73gc_c_0033bfd8_vpffff(void *, f32, f32, f32, f32);
extern void av1_s73gc_c_0033bff8_vpfff(void *, f32, f32, f32);
extern void av1_s73gc_c_0033c310_vppp(void *, void *, void *);
extern void av1_s73gc_c_0033c328_vpi(void *, s32);
extern void av1_s73gc_c_0033c630_vpi(void *, s32);
extern void av1_s73gc_c_0033ebb8_vpi(void *, s32);
extern void av1_s73gc_c_0033f518_vpp(void *, void *);
extern f32 av1_s73gc_c_0033f728_f(void);
extern f32 av1_s73gc_c_0033f760_f(void);
extern void av1_s73gc_c_0033f838_vpppiii(void *, void *, void *, s32, s32, s32);
extern void av1_s73gc_c_00340028_vpppiii(void *, void *, u32, s32, s32, s32);
extern void av1_s73gc_c_00340200_vpipp(void *, s32, s32, s32, s32);
extern void av1_s73gc_c_00340248_vpff(void *, f32, f32);
extern void av1_s73gc_c_00340270_vpff(void *, f32, f32);
extern void av1_s73gc_c_003402e0_vpff(void *, f32, f32);
extern void av1_s73gc_c_00340348_vpff(void *, f32, f32);
extern void av1_s73gc_c_003403a0_vpf(void *, f32);
extern void av1_s73gc_c_003403a8_vpf(void *, f32);
extern void av1_s73gc_c_003403f0_vpi(void *, s32);
extern void av1_s73gc_c_003404c8_vpffff(void *, f32, f32, f32, f32);
extern void av1_s73gc_c_00340618_vpffff(void *, f32, f32, f32, f32);
extern void av1_s73gc_c_003408b8_vpiiiii(void *, s32, s32, s32, s32, s32);
extern void av1_s73gc_c_00340e98_vp(void *);
extern void av1_s73gc_c_00340f10_vp(void *);
extern void av1_s73gc_c_00340f18_vp(void *);
extern void av1_s73gc_c_00340fc8_vpi(void *, s32);
extern f32 av1_s73gc_c_00341120_fp(void *);
extern void av1_s73gc_c_00341938_vpffff(void *, f32, f32, f32, f32);
extern void av1_s73gc_c_00343d20_vpp(void *, const void *);
extern void av1_s73gc_c_003450c0_vpp(void *, void *);
extern void av1_s73gc_c_00345770_vpf(void *, f32);
extern void av1_s73gc_c_003457c8_vpf(void *, f32);
extern void av1_s73gc_c_003457e8_vpf(void *, f32);
extern void av1_s73gc_c_00345800_vpf(void *, f32);
extern void av1_s73gc_c_00345810_vpf(void *, f32);
extern void av1_s73gc_c_00345820_vpff(void *, f32, f32);
extern void *av1_s73gc_c_00345850_ppifffff(void *, s32, f32, f32, f32, f32, f32);
extern void *av1_s73gc_c_00349910_ppf(void *, f32);
extern void av1_s73gc_c_00349968_vpf(void *, f32);
extern void av1_s73gc_c_003499a8_vpf(void *, f32);
extern void av1_s73gc_c_00349a88_vpi(void *, s32);
extern void *av1_s73gc_c_00349ac0_ppp(void *, void *);
extern void av1_s73gc_c_0034a130_vppii(void *, const void *, s32, s32);
extern void *av1_s73gc_c_0034a668_pppp(void *, const void *, void *);
extern void *av1_s73gc_c_0034b000_pppp(void *, const void *, const void *);
extern void *av1_s73gc_c_00350020_pp(void *);
extern void av1_s73gc_c_00368228_vi(s32);
extern s32 av1_s73gc_c_003811d0_ipp(const void *, const void *);
extern void av1_s73gc_c_00381908_vppu(void *, const void *, u32);
extern void av1_s73gc_c_003821d0_vppp(void *, const void *, const void *);

void av1_s73gc_00123278(u8 *a0) {
    AV1_S73G0_WR_U32(a0, 0x0, 0U);
    AV1_S73G0_WR_U32(a0, 0x4, 0U);
    AV1_S73G0_WR_U32(a0, 0x8, 0U);
    av1_s73gc_c_00380e38_vpui(AV1_S73G0_OFF(a0, 0xc), 0, 20480U);
}

void av1_s73gc_00151db0(void *a0, u8 *a1) {
    (void)a0;
    if (AV1_S73G0_RD_PTR(a1, 0x0) != NULL) {
        av1_s73gc_c_0014f920_vp(AV1_S73G0_RD_PTR(AV1_S73G0_RD_PTR(a1, 0x0), 0x0));
        AV1_S73G0_WR_PTR(a1, 0x0, NULL);
    }
}

u8 av1_s73gc_001514b0(void *a0, u8 *a1, u8 a2) {
    u8 *p;
    void *r;
    s32 res;
    (void)a0;
    p = AV1_S73G0_RD_PTR(a1, 0xa4);
    r = av1_s73gc_c_002bfd28_ppu(AV1_S73G0_RD_PTR(p, 0xc), a2);
    res = 0;
    if (r != NULL) {
        res = (AV1_S73G0_RD_U8(r, 0xdc) != 0U);
    }
    return (u8)res;
}

u8 *av1_s73gc_00144710(u8 *a0) {
    av1_s73gc_c_0014f808_vp(a0);
    AV1_S73G0_WR_S32(a0, 0x50, -1);
    AV1_S73G0_WR_PTR(a0, 0x60, av1_s73gc_ro_00403b98);
    AV1_S73G0_WR_U32(a0, 0x4c, 0U);
    return a0;
}

u8 *av1_s73gc_0010fbd0(u8 *a0) {
    av1_s73gc_c_0033f410_vp(a0);
    AV1_S73G0_WR_U32(a0, 0x1b4, 0U);
    AV1_S73G0_WR_U32(a0, 0x1b8, 0U);
    AV1_S73G0_WR_PTR(a0, 0x1a0, av1_s73gc_ro_00408580);
    av1_s73gc_c_0010ff90_vpu(a0, 0U);
    return a0;
}

void av1_s73gc_00119b20(u8 *a0) {
    AV1_S73G0_WR_U8(a0, 0x4a040, 1U);
    AV1_S73G0_WR_U8(av1_s73gc_g_00421628, 0xfc, 0U);
    av1_s73gc_c_0021f8a0_vf(0.25f);
}

void av1_s73gc_00130e00(u8 *a0, s32 a1, void *a2, u8 a3, s8 a4, s8 a5) {
    u8 *slot = AV1_S73G0_OFF(a0, a1 << 9);
    u8 *vt = AV1_S73G0_RD_PTR(slot, 0x360);
#if !defined(__mips__)
    if (vt == NULL || AV1_S73G0_VCALL_V5(vt, 0x1f4) == NULL) {
        return;
    }
#endif
    AV1_S73G0_VCALL_V5(vt, 0x1f4)(AV1_S73G0_OFF(slot, 0x1c0 + AV1_S73G0_RD_S16(vt, 0x1f0)), a2, a3, a4, a5);
}

void av1_s73gc_00108088(u8 *a0, s32 a1) {
    AV1_S73G0_WR_S32(a0, 0x10, -1);
    AV1_S73G0_WR_F32(a0, 0xe0, av1_s73gc_g_00420b08);
    AV1_S73G0_WR_U32(a0, 0x20, 0U);
    AV1_S73G0_WR_U32(a0, 0x4, 0U);
    AV1_S73G0_WR_U32(a0, 0x18, 0U);
    AV1_S73G0_WR_S32(a0, 0xc, -1);
    AV1_S73G0_WR_U32(a0, 0x14, 0U);
    AV1_S73G0_WR_U32(a0, 0x1c, 0U);
    if (a1 == 0 && (AV1_S73G0_RD_U32(a0, 0xe4) & 0x80U) != 0U) {
        AV1_S73G0_WR_U32(a0, 0xe4, AV1_S73G0_RD_U32(a0, 0xe4) & 0x180U);
        return;
    }
    AV1_S73G0_WR_U32(a0, 0xe4, 0U);
    AV1_S73G0_WR_U32(a0, 0x1c4, 0U);
}

void av1_s73gc_00108008(u8 *a0, u32 a1) {
    if (AV1_S73G0_RD_PTR(a0, 0x1c4) != NULL) {
        s32 n = AV1_S73G0_RD_S32(a0, 0x1c8) - 1;
        while (n > 0) {
            n--;
        }
        av1_s73gc_c_0021d098_vp(AV1_S73G0_RD_PTR(a0, 0x1c4));
        AV1_S73G0_WR_PTR(a0, 0x1c4, NULL);
    }
    if ((a1 & 1U) != 0U) {
        av1_s73gc_c_0021d2b8_vp(a0);
    }
}

u8 *av1_s73gc_0011c640(u8 *a0) {
    av1_s73gc_c_0033b5d0_vp(a0);
    AV1_S73G0_WR_PTR(a0, 0x1a0, av1_s73gc_ro_00407b38);
    av1_s73gc_c_0033b5d0_vp(AV1_S73G0_OFF(a0, 0xb340));
    av1_s73gc_c_0033f5a8_vpp(AV1_S73G0_OFF(a0, 0x1c0), AV1_S73G0_OFF(a0, 0xb340));
    return a0;
}

void av1_s73gc_00144a40(u8 *a0) {
    u8 *p = AV1_S73G0_OFF(a0, 0x70);
    AV1_S73G0_WR_PTR(a0, 0x54, av1_s73gc_ro_00403b58);
    if (p != NULL) {
        u8 *q = AV1_S73G0_OFF(a0, 0xb0);
        while (p != q) {
            q -= 32;
        }
    }
    av1_s73gc_c_0014fb60_v();
}

u8 *av1_s73gc_0014ee50(u8 *a0, void *a1) {
    (void)a1;
    av1_s73gc_c_002f8b20_vp(a0);
    AV1_S73G0_WR_U32(a0, 0x24, 0U);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_004010f0);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_004011b0);
    av1_s73gc_c_0014eea8_vpiii(a0, 0, 0, 0);
    return a0;
}

u8 *av1_s73gc_00122808(u8 *a0) {
    f32 z = 0.0f;
    AV1_S73G0_WR_U32(a0, 0x0, 0U);
    AV1_S73G0_WR_U8(a0, 0x18, 0U);
    AV1_S73G0_WR_F32(a0, 0x4, z);
    AV1_S73G0_WR_F32(a0, 0xc, z);
    av1_s73gc_c_00122f18_vpu(a0, 0U);
    AV1_S73G0_WR_F32(a0, 0x8, z);
    av1_s73gc_c_00123158_vp(AV1_S73G0_OFF(a0, 0xd0));
    av1_s73gc_c_00123158_vp(AV1_S73G0_OFF(a0, 0xdc));
    av1_s73gc_c_00123188_vp(a0);
    return a0;
}

void av1_s73gc_00143d90(void *a0, void *a1, u8 *a2) {
    (void)a0;
    if ((AV1_S73G0_RD_U32(a2, 0x0) & av1_s73gc_g_0042c824) == av1_s73gc_g_0042c820) {
        av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_003f36b8, a1, AV1_S73G0_OFF(a2, 548), AV1_S73G0_RD_PTR(a2, 0x160));
    } else {
        av1_s73gc_c_002174f0_vpppp(av1_s73gc_ro_004227c0, a1, AV1_S73G0_RD_PTR(a2, 0x160), NULL);
    }
}

s32 av1_s73gc_0010c2f0(u8 *a0) {
    s32 res = 0;
    if (av1_s73gc_c_0010b390_piii(a0, 12, -1, -1) != 0) {
        if (AV1_S73G0_RD_S32(a0, 0x18) == 4) {
            res = (av1_s73gc_c_001b0ad8_ipp(AV1_S73G0_RD_PTR(a0, 0x30), AV1_S73G0_OFF(a0, 0x15c)) != 0);
        }
    }
    return res;
}

void av1_s73gc_0013d4c8(u8 *a0, s32 a1) {
    s32 *arr = (s32 *)AV1_S73G0_OFF(a0, 0x19d0);
    s32 v = AV1_S73G0_RD_S32(arr, a1 << 2);
    if (v != AV1_S73G0_RD_S32(a0, 0x19dc)) {
        av1_s73gc_c_00274de8_vpi(AV1_S73G0_OFF(a0, v * 624 + 5360), 1);
        AV1_S73G0_WR_S32(a0, 0x19dc, AV1_S73G0_RD_S32(arr, a1 << 2));
    }
}

void av1_s73gc_00140e18(u8 *a0) {
    s32 prev = av1_s73gc_g_00434930.f4;
    AV1_S73G0_WR_U8(a0, 0x48, 0U);
    av1_s73gc_g_00434930.f4 = 99;
    AV1_S73G0_WR_U8(a0, 0x49, 1U);
    av1_s73gc_c_00141998_vpu(a0, 1U);
    AV1_S73G0_WR_U32(a0, 0x14, 2U);
    AV1_S73G0_WR_U8(a0, 0x49, 0U);
    av1_s73gc_g_00434930.f4 = prev;
}

void *av1_s73gc_001579b0(u8 *a0, void *a1) {
    av1_s73gc_c_0030d7f8_vpp(a0, a1);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_00400b38);
    AV1_S73G0_WR_PTR(a0, 0x51c, av1_s73gc_ro_00400a50);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_00400be0);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_00400b18);
    av1_s73gc_c_001514f0_vpu(AV1_S73G0_OFF(a0, 0x650), 0U);
    AV1_S73G0_WR_U32(a0, 0x784, 0U);
    return a0;
}

s32 av1_s73gc_001524d8(const void *a0) {
    const Av1S73GcG04095A0 *p = av1_s73gc_ro_004095a0;
    const Av1S73GcG04095A0 *end = (const Av1S73GcG04095A0 *)((const u8 *)p + 4980);
    for (; p < end; p++) {
        if (av1_s73gc_c_00385298_ipp(p->f0, a0) == 0) {
            return p->f4;
        }
    }
    return -1;
}

void av1_s73gc_0015f5d0(void *a0, void *a1) {
    void *s2 = av1_s73gc_c_002be098_ppp(a0, a1);
    u8 *p = (u8 *)av1_s73gc_c_002be098_ppp(a0, a1);
    u8 *q = AV1_S73G0_RD_PTR(p, 0x3e48);
    s32 st = AV1_S73G0_RD_S32(q, 0x318);
    if (st == 2) {
        return;
    }
    if (st == 1) {
        return;
    }
    av1_s73gc_c_001c48a8_vpu(q, s2 != NULL);
}

void av1_s73gc_0010d008(void *a0, u8 *a1) {
    (void)a0;
    av1_s73gc_c_00108120_vp(a1);
#if defined(__mips__)
    if (((const Av1S73G0Bit7 *)(a1 + 0xe4))->b7 != 0U) {
        *(u32 *)(a1 + 0xe4) |= 0x100U;
        return;
    }
#else
    {
        u32 v = AV1_S73G0_RD_U32(a1, 0xe4);
        if (((v >> 7) & 1U) != 0U) {
            AV1_S73G0_WR_U32(a1, 0xe4, v | 0x100U);
            return;
        }
    }
#endif
    if (a1 != NULL) {
        av1_s73gc_00108008(a1, 3U);
    }
}

s32 av1_s73gc_0010cae0(u8 *a0) {
    OPENTAK_ALIGNED(8) u8 buf[112];
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return 0;
    }
#endif
    av1_s73gc_c_0038131c_vpp(buf, a0);
    while (av1_s73gc_c_0010c970_ipi(a0, 1) != 0) {
        if (AV1_S73G0_RD_S32(a0, 0x14c) == 4) {
            if (av1_s73gc_c_00385298_ipp(buf, AV1_S73G0_OFF(a0, 348)) == 0) {
                return 1;
            }
        }
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    return 0;
}

void *av1_s73gc_00123f30(u8 *a0) {
    av1_s73gc_c_00380e38_vpui(a0, 0, 184U);
    AV1_S73G0_WR_U8(a0, 0x11, 4U);
    AV1_S73G0_WR_U8(a0, 0x61, 6U);
    AV1_S73G0_WR_U8(a0, 0x31, 30U);
    AV1_S73G0_WR_U8(a0, 0x51, 100U);
    AV1_S73G0_WR_U8(a0, 0x9, 4U);
    AV1_S73G0_WR_U8(a0, 0x91, 6U);
    AV1_S73G0_WR_U8(a0, 0x71, 6U);
    AV1_S73G0_WR_U8(a0, 0x79, 6U);
    AV1_S73G0_WR_U8(a0, 0x41, 100U);
    AV1_S73G0_WR_U32(a0, 0xbc, 0U);
    AV1_S73G0_WR_U8(a0, 0xc0, 0U);
    AV1_S73G0_WR_U32(a0, 0xb8, 0U);
    return a0;
}

void av1_s73gc_00126918(void *a0) {
    if (AV1_S73G0_RD_S32(AV1_S73G0_RD_PTR(av1_s73gc_g_00421f38, 0x21c), 0x20) == 5 &&
        AV1_S73G0_RD_S32(AV1_S73G0_RD_PTR(av1_s73gc_g_00421f38, 0x21c), 0x4) == 33) {
        u8 *p = (u8 *)av1_s73gc_c_0012e1d8_p();
        AV1_S73G0_INV_V0(p, AV1_S73G0_RD_PTR(p, 0x1a0), 0x20);
    }
    av1_s73gc_c_0033fcd8_vp(a0);
}

u8 *av1_s73gc_00157940(u8 *a0) {
    av1_s73gc_c_0030d7f8_vpp(a0, av1_s73gc_g_0042c970);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_00400b38);
    AV1_S73G0_WR_PTR(a0, 0x51c, av1_s73gc_ro_00400a50);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_00400be0);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_00400b18);
    av1_s73gc_c_001514f0_vpu(AV1_S73G0_OFF(a0, 0x650), 0U);
    AV1_S73G0_WR_U32(a0, 0x784, 0U);
    return a0;
}

void av1_s73gc_00143250(u8 *a0, void *a1) {
    s32 idx = 0;
    s32 off;
    if (av1_s73gc_c_001432c8_ippp(a0, a1, &idx) == 0) {
        u8 *dst = AV1_S73G0_OFF(a0, (idx << 6) + 144);
#if !defined(__mips__)
        if (dst != NULL && a1 != NULL)
#endif
        {
            av1_s73gc_c_0038131c_vpp(dst, a1);
        }
        AV1_S73G0_WR_S32(a0, 0x10, AV1_S73G0_RD_S32(a0, 0x10) + 1);
    }
    off = (idx << 6) + 144;
    AV1_S73G0_WR_PTR(a0, 0x28, AV1_S73G0_OFF(a0, off));
}

void av1_s73gc_00151438(u8 *a0, void *a1, void *a2, u8 *a3) {
    u8 r = av1_s73gc_c_0014fc98_uppp(a0, a1, a2);
    if (a3 != NULL) {
        AV1_S73G0_WR_U8(a3, 0x0, r);
    }
    {
        u8 *vt = AV1_S73G0_RD_PTR(a0, 0x0);
        if ((AV1_S73G0_RD_U32(vt, 0x58) & 4U) != 0U) {
            av1_s73gc_c_002dd218_vp(a1);
        } else {
            av1_s73gc_c_002dd198_vp(a1);
        }
    }
}

u8 *av1_s73gc_0010f310(u8 *a0, u32 a1, u32 a2) {
    u8 *p = AV1_S73G0_OFF(a0, 16);
    u8 *q;
    AV1_S73G0_WR_PTR(a0, 0x0, av1_s73gc_ro_00406090);
    AV1_S73G0_WR_U32(a0, 0x4, a1);
    AV1_S73G0_WR_U32(a0, 0x8, a2);
    av1_s73gc_c_00114090_vp(p);
    AV1_S73G0_WR_PTR(p, 0x1a0, av1_s73gc_ro_004060f0);
    q = AV1_S73G0_OFF(p, 0x49c90);
    av1_s73gc_c_0033f410_vp(q);
    av1_s73gc_c_00343a58_vp(AV1_S73G0_OFF(p, 0x49e40));
    return a0;
}

void av1_s73gc_00115cb8(u8 *a0) {
    u8 *g;
    u8 *sub;
    u8 *vt;
    av1_s73gc_c_0033b0f8_vpfu(AV1_S73G0_OFF(a0, 0x3e570), 0.2f, 0U);
    av1_s73gc_c_0034df28_vpf(AV1_S73G0_OFF(av1_s73gc_g_0042b988, 200), 0.0f);
    av1_s73gc_c_0034e128_vp(AV1_S73G0_OFF(av1_s73gc_g_0042b988, 200));
    g = av1_s73gc_g_00421f38;
    sub = AV1_S73G0_RD_PTR(g, 0x38d8);
    vt = AV1_S73G0_RD_PTR(sub, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3a4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x3a4)(AV1_S73G0_OFF(sub, AV1_S73G0_RD_S16(vt, 0x3a0)));
    }
}

void av1_s73gc_00115d30(u8 *a0) {
    u8 *g;
    u8 *sub;
    u8 *vt;
    av1_s73gc_c_0033b0f8_vpfu(AV1_S73G0_OFF(a0, 0x3e570), 0.2f, 0U);
    av1_s73gc_c_0034df28_vpf(AV1_S73G0_OFF(av1_s73gc_g_0042b988, 200), 0.0f);
    av1_s73gc_c_0034e128_vp(AV1_S73G0_OFF(av1_s73gc_g_0042b988, 200));
    g = av1_s73gc_g_00421f38;
    sub = AV1_S73G0_RD_PTR(g, 0x38d8);
    vt = AV1_S73G0_RD_PTR(sub, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3a4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x3a4)(AV1_S73G0_OFF(sub, AV1_S73G0_RD_S16(vt, 0x3a0)));
    }
}

void av1_s73gc_00134ab0(u8 *a0) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x8000);
    if (AV1_S73G0_RD_U8(sub, 0x201c) != 0U) {
        AV1_S73G0_WR_U8(sub, 0x201c, 0U);
        av1_s73gc_c_00287fe0_vpuff(av1_s73gc_g_00420e88, 0U, 1.0f, 0.0f);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x3f8);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x418);
    }
}

void *av1_s73gc_00151898(u8 *a0) {
    u8 *p = (u8 *)av1_s73gc_c_0021d158_pu(20U);
    u8 *q = (u8 *)av1_s73gc_c_0021d208_pu(32U);
    AV1_S73G0_WR_PTR(p, 0x0, q);
    AV1_S73G0_WR_S32(p, 0xc, 8);
    AV1_S73G0_WR_PTR(a0, 0x0, p);
    AV1_S73G0_WR_S32(a0, 0x4, 1);
    AV1_S73G0_WR_S32(p, 0x8, 8);
    AV1_S73G0_WR_U32(p, 0x4, 0U);
    AV1_S73G0_WR_U8(p, 0x10, 0U);
    AV1_S73G0_WR_U8(p, 0x11, 0U);
    return a0;
}

void av1_s73gc_00134b28(u8 *a0) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x8000);
    if (AV1_S73G0_RD_U8(sub, 0x201c) != 1U) {
        AV1_S73G0_WR_U8(sub, 0x201c, 1U);
        av1_s73gc_c_00287fe0_vpuff(av1_s73gc_g_00420e88, 0U, 1.0f, 0.0f);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x3f8);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x420);
    }
}

void av1_s73gc_00134ba8(u8 *a0) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x8000);
    if (AV1_S73G0_RD_U8(sub, 0x201c) != 2U) {
        AV1_S73G0_WR_U8(sub, 0x201c, 2U);
        av1_s73gc_c_00287fe0_vpuff(av1_s73gc_g_00420e88, 0U, 1.0f, 0.0f);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x3f8);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x1a0), 0x428);
    }
}

void av1_s73gc_00136e80(u8 *a0, u32 a1) {
    u32 i;
    AV1_S73G0_WR_U8(a0, 0x33, (u8)a1);
    for (i = 0U; i < AV1_S73G0_RD_U32(AV1_S73G0_RD_PTR(a0, 0x21c), 0x10); i++) {
        u8 *arr = AV1_S73G0_OFF(a0, 588 + (i << 2));
        av1_s73gc_c_001b93c0_vpu(AV1_S73G0_RD_PTR(arr, 0), a1);
#if !defined(__mips__)
        if (i >= 4096U) {
            break;
        }
#endif
    }
}

void av1_s73gc_0013ff28(u8 *a0, u8 *a1, void *a2) {
    u8 *p = AV1_S73G0_RD_PTR(a0, 0x391c);
    if (p != NULL) {
        u8 *q = AV1_S73G0_RD_PTR(p, 0x18);
        s16 d = AV1_S73G0_RD_S16(q, 0x20);
        u8 *base = (u8 *)av1_s73gc_c_0013fed0_p();
        u8 *fn_slot = AV1_S73G0_OFF(q, 32);
        u8 *obj = AV1_S73G0_OFF(base, (s32)(av1_s73gc_uptr)a1);
#if !defined(__mips__)
        if (AV1_S73G0_VCALL_VPP(fn_slot, 0x4) != NULL)
#endif
        {
            AV1_S73G0_VCALL_VPP(fn_slot, 0x4)(AV1_S73G0_OFF(base, d), obj, a2);
        }
    }
    av1_s73gc_c_0013fed8_vp(a0);
}

void *av1_s73gc_00152578(u8 *a0, const void *a1) {
    const Av1S73GcG04095A0 *p = av1_s73gc_ro_004095a0;
    const Av1S73GcG04095A0 *end = p + 249;
    u32 val;
    for (; p < end; p++) {
#if !defined(__mips__)
        if (p->f0 == NULL || a1 == NULL) {
            continue;
        }
#endif
        if (av1_s73gc_c_00385298_ipp(p->f0, a1) == 0) {
            val = p->fc;
            goto done;
        }
    }
    val = av1_s73gc_g_0042c670;
done:
    AV1_S73G0_WR_U32(a0, 0x0, val);
    return a0;
}

s32 av1_s73gc_00136f00(u8 *a0) {
    s32 res = 0;
    u32 i;
    for (i = 0U; i < AV1_S73G0_RD_U32(AV1_S73G0_RD_PTR(a0, 0x21c), 0x10); i++) {
        u8 *arr = AV1_S73G0_OFF(a0, 588 + (i << 2));
        if (av1_s73gc_c_001b9440_ip(AV1_S73G0_RD_PTR(arr, 0)) != 0) {
            res = 1;
        }
#if !defined(__mips__)
        if (i >= 4096U) {
            break;
        }
#endif
    }
    return res;
}

void av1_s73gc_00154660(u8 *a0, void *a1) {
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_003ff960);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_003ff940);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_003ffa08);
    while (AV1_S73G0_RD_PTR(a0, 0x60c) != NULL) {
        u8 *cur = AV1_S73G0_RD_PTR(a0, 0x60c);
        u8 *next = AV1_S73G0_RD_PTR(cur, 0x20);
        av1_s73gc_c_0021d098_vp(cur);
        AV1_S73G0_WR_PTR(a0, 0x60c, next);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    av1_s73gc_c_00324cb8_vpp(a0, a1);
}

void av1_s73gc_0012dc70(u8 *a0) {
    u8 *g;
    av1_s73gc_0012e470(a0);
    av1_s73gc_c_0033f5a8_vpp(a0, AV1_S73G0_OFF(a0, 5616));
    av1_s73gc_c_0033f5a8_vpp(a0, AV1_S73G0_OFF(a0, 6048));
    av1_s73gc_c_0033f5a8_vpp(a0, AV1_S73G0_OFF(a0, 6992));
    av1_s73gc_c_00368228_vi(1);
    g = av1_s73gc_g_00421f38;
    if (AV1_S73G0_RD_S32(AV1_S73G0_RD_PTR(g, 0x21c), 0x20) == 1) {
        u8 *vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3fc) != NULL)
#endif
        {
            AV1_S73G0_VCALL_V0(vt, 0x3fc)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x3f8)));
        }
    }
    AV1_S73G0_WR_F32(a0, 0x15e0, -1.0f);
}

void av1_s73gc_00136c90(u8 *a0, void *a1) {
    if (AV1_S73G0_RD_S32(a0, 0x248) > 0) {
        s32 i = 0;
        u8 *arr = AV1_S73G0_OFF(a0, 576);
#if !defined(__mips__)
        if (a0 == NULL) {
            return;
        }
#endif
        do {
            u8 *p = (u8 *)av1_s73gc_c_002ae118_pp(AV1_S73G0_RD_PTR(arr, 0));
            if (AV1_S73G0_RD_S32(p, 0x90c) == 1) {
                av1_s73gc_c_002af738_vpp(AV1_S73G0_RD_PTR(arr, 0), a1);
            }
            arr += 4;
            i++;
#if !defined(__mips__)
            if (i >= 4096) {
                break;
            }
#endif
        } while (i < AV1_S73G0_RD_S32(a0, 0x248));
    }
}

s32 av1_s73gc_00137b88(u8 *a0) {
    u8 *sub;
    if (AV1_S73G0_RD_U8(a0, 0x38f9) == 0U) {
        sub = AV1_S73G0_RD_PTR(a0, 0x21c);
        if (AV1_S73G0_RD_S32(sub, 0x24) == 2) {
            return 4;
        }
        return 3;
    }
    sub = AV1_S73G0_RD_PTR(a0, 0x21c);
    av1_s73gc_c_00349910_ppf(av1_s73gc_g_0042b988, AV1_S73G0_RD_F32(sub, 0x28));
    sub = AV1_S73G0_RD_PTR(a0, 0x21c);
    av1_s73gc_c_00349968_vpf(av1_s73gc_g_0042b988, AV1_S73G0_RD_F32(sub, 0x2c));
    sub = AV1_S73G0_RD_PTR(a0, 0x21c);
    av1_s73gc_c_003499a8_vpf(av1_s73gc_g_0042b988, AV1_S73G0_RD_F32(sub, 0x28) * 0.75f);
    return 4;
}

u8 *av1_s73gc_001236e0(u8 *a0, const void *a1, const void *a2, s32 a3, u32 a4) {
    s32 n = AV1_S73G0_RD_S32(a0, 0x8);
    u8 *entry = NULL;
    if (n < 320) {
        entry = AV1_S73G0_OFF(a0, (n << 6) + 12);
        AV1_S73G0_WR_S32(a0, 0x8, n + 1);
#if !defined(__mips__)
        if (entry != NULL && a1 != NULL)
#endif
        {
            av1_s73gc_c_00381908_vppu(entry, a1, 24U);
        }
#if !defined(__mips__)
        if (entry != NULL && a2 != NULL)
#endif
        {
            av1_s73gc_c_00381908_vppu(AV1_S73G0_OFF(entry, 24), a2, 32U);
        }
        AV1_S73G0_WR_S32(entry, 0x38, a3);
        AV1_S73G0_WR_U32(entry, 0x3c, a4);
    }
    return entry;
}

void av1_s73gc_00136fc8(u8 *a0) {
    u8 *p;
    if (av1_s73gc_g_0043f9dc == 0U) {
        av1_s73gc_c_00334388_vi(0);
    } else {
        av1_s73gc_c_00334388_vi(-1);
    }
    p = AV1_S73G0_RD_PTR(a0, 0x38cc);
    AV1_S73G0_INV_V0(p, AV1_S73G0_RD_PTR(p, 0x1a0), 0x38);
    p = AV1_S73G0_RD_PTR(a0, 0x38d0);
    AV1_S73G0_INV_V0(p, AV1_S73G0_RD_PTR(p, 0x1a0), 0x38);
    p = AV1_S73G0_RD_PTR(a0, 0x38c8);
    AV1_S73G0_INV_V0(p, AV1_S73G0_RD_PTR(p, 0x8), 0x30);
    av1_s73gc_c_0010f608_v();
}

void av1_s73gc_00130d68(u8 *a0, s32 a1, f32 f1, f32 f2) {
    u8 *s0 = AV1_S73G0_OFF(AV1_S73G0_OFF(a0, a1), 448);
    u8 *s1 = AV1_S73G0_OFF(a0, a1 + 448);
    u8 *vt = AV1_S73G0_RD_PTR(s0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3ac) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x3ac)(AV1_S73G0_OFF(s1, AV1_S73G0_RD_S16(vt, 0x3a8)));
    }
    vt = AV1_S73G0_RD_PTR(s0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPF(vt, 0x3bc) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPF(vt, 0x3bc)(AV1_S73G0_OFF(s1, AV1_S73G0_RD_S16(vt, 0x3b8)), f1);
    }
    vt = AV1_S73G0_RD_PTR(s0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPF(vt, 0x3dc) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPF(vt, 0x3dc)(AV1_S73G0_OFF(s1, AV1_S73G0_RD_S16(vt, 0x3d8)), f2);
    }
}

s32 av1_s73gc_00123dd0(void *a0, void *a1) {
    s32 sum = 0;
    u8 *cur = (u8 *)av1_s73gc_c_00123970_pppppui(a0, a1, av1_s73gc_g_00420b48, 0, 0U, 1U);
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (cur != NULL) {
        sum += AV1_S73G0_RD_S32(cur, 0x3c);
        cur = (u8 *)av1_s73gc_c_00123990_pppppui(a0, a1, av1_s73gc_g_00420b48, 0, 0U, 1U);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
    return sum;
}

void av1_s73gc_0011f078(void) {
    s32 i = 6;
    u8 *ptrs = av1_s73gc_g_00434b50;
    const f32 *tbl = av1_s73gc_ro_003da3a0;
    do {
        u8 *obj = AV1_S73G0_RD_PTR(ptrs, 0);
        u8 *vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
        f32 x = tbl[0];
        f32 y = tbl[1] - 10.0f;
        tbl += 2;
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xa4) != NULL)
#endif
        {
            AV1_S73G0_VCALL_VPFF(vt, 0xa4)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0xa0)), x, y);
        }
        obj = AV1_S73G0_RD_PTR(ptrs, 0);
        ptrs += 4;
        vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3c) != NULL)
#endif
        {
            AV1_S73G0_VCALL_V0(vt, 0x3c)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0x38)));
        }
        i--;
    } while (i >= 0);
}

void av1_s73gc_0014f3b0(u8 *a0, const u8 *a1, Av1S73GcU64Pair a2h, Av1S73GcU64Pair a2l) {
    (void)a2h;
    (void)a2l;
    {
        s32 i;
        u8 *vt;
        for (i = 0; i < 9; i++) {
            AV1_S73G0_WR_F32(a0, 0x50 + (i << 2), AV1_S73G0_RD_F32(a1, i << 2));
        }
        vt = AV1_S73G0_RD_PTR(a0, 0x30);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x94) != NULL)
#endif
        {
            AV1_S73G0_VCALL_V0(vt, 0x94)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x90)));
        }
        vt = AV1_S73G0_RD_PTR(a0, 0x30);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0xac) != NULL)
#endif
        {
            AV1_S73G0_VCALL_V0(vt, 0xac)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0xa8)));
        }
    }
}

void av1_s73gc_00114e70(u8 *a0) {
    u8 *vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
    u8 *sub;
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x36c) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x36c)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x368)));
    }
    sub = AV1_S73G0_OFF(a0, 0xd2b0);
    av1_s73gc_c_0033bd40_vp(sub);
    av1_s73gc_c_0033c630_vpi(sub, 1);
    av1_s73gc_c_0033b310_vpp(sub, av1_s73gc_g_00420f38);
    av1_s73gc_c_0033bfb8_vpp(sub, av1_s73gc_ro_003f01c8);
    av1_s73gc_c_0033bc00_vppi(sub, av1_s73gc_g_00420f20, 256);
    av1_s73gc_c_0033bc00_vppi(sub, av1_s73gc_g_00420f28, 513);
    av1_s73gc_c_0033c328_vpi(sub, 513);
}

u32 av1_s73gc_00123850(void *a0, const void *a1, const void *a2, s32 a3, u32 a4) {
    u8 *entry = (u8 *)av1_s73gc_c_00123970_pppppui(a0, a1, a2, a3, 0U, 7U);
    if (entry == NULL) {
        entry = av1_s73gc_001236e0(a0, a1, a2, a3, a4);
    } else {
        AV1_S73G0_WR_U32(entry, 0x3c, AV1_S73G0_RD_U32(entry, 0x3c) + a4);
    }
    av1_s73gc_c_00123ad0_vpp(a0, entry);
    return AV1_S73G0_RD_U32(entry, 0x3c);
}

void av1_s73gc_00131020(u8 *a0) {
    s32 i = 0;
    u8 *sub = AV1_S73G0_OFF(a0, 0x8000);
    AV1_S73G0_WR_U8(sub, 0x2026, 0U);
    for (;;) {
        u8 *entry = AV1_S73G0_OFF(av1_s73gc_g_0042d780, i * 40);
        u8 *name = AV1_S73G0_RD_PTR(entry, 0x0);
        i++;
#if !defined(__mips__)
        if (name == NULL || i >= 4096) {
            break;
        }
#endif
        if (av1_s73gc_c_003811d0_ipp(name, av1_s73gc_g_00421c10) == 0) {
            break;
        }
        if ((u32)(AV1_S73G0_RD_U8(entry, 0x9) - 1U) < 2U) {
            u8 *p = AV1_S73G0_OFF(a0, 0x8000);
            AV1_S73G0_WR_U8(p, 0x2026, (u8)(AV1_S73G0_RD_U8(p, 0x2026) + 1U));
        }
    }
}

void av1_s73gc_001103c8(u8 *a0) {
    u8 *sub = AV1_S73G0_OFF(a0, 16);
    s32 r = av1_s73gc_c_0010ff98_ip(sub);
    if ((void *)(av1_s73gc_uptr)r == av1_s73gc_c_0010ffb8_pp(sub)) {
        return;
    }
    if (av1_s73gc_c_0010ffb8_pp(sub) != NULL) {
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x8), 0x120);
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x8), 0x128);
    }
    if (av1_s73gc_c_0010ff98_ip(sub) != 0) {
        AV1_S73G0_INV_V0(a0, AV1_S73G0_RD_PTR(a0, 0x8), 0x118);
    }
}

void av1_s73gc_0015a010(u8 *a0, void *a1) {
    u8 *arr_hdr = AV1_S73G0_OFF(a0, 1400);
    if (AV1_S73G0_RD_S32(arr_hdr, 0x4) > 0) {
        s32 i = 0;
        u8 *base = AV1_S73G0_RD_PTR(a0, 0x578);
        do {
            u8 *elem = AV1_S73G0_OFF(base, i << 2);
            u8 *p = AV1_S73G0_RD_PTR(elem, 0);
            void *r;
            i++;
            r = av1_s73gc_c_00298c70_ppp(AV1_S73G0_RD_PTR(p, 0x168), a1);
            av1_s73gc_c_002889f0_vpppiiii(a0, AV1_S73G0_RD_PTR(elem, 0), r, 64, 1, 0, 0);
#if !defined(__mips__)
            if (i >= 4096) {
                break;
            }
#endif
        } while (i < AV1_S73G0_RD_S32(arr_hdr, 0x4));
    }
}

u8 *av1_s73gc_00140360(u8 *a0) {
    s32 i;
    void *r;
    av1_s73gc_c_0020d410_vpi(a0, 0);
    for (i = 0; i < 3; i++) {
        av1_s73gc_c_0020d3f0_vpi(a0, i);
    }
    AV1_S73G0_WR_U32(a0, 0x44, 0U);
    AV1_S73G0_WR_U32(a0, 0x20, 0U);
    AV1_S73G0_WR_S32(a0, 0x4, -1);
    AV1_S73G0_WR_U32(a0, 0x18, 0U);
    AV1_S73G0_WR_U32(a0, 0x24, 0U);
    AV1_S73G0_WR_U32(a0, 0x28, 0U);
    AV1_S73G0_WR_U32(a0, 0x10, 0U);
    AV1_S73G0_WR_U8(a0, 0x48, 0U);
    AV1_S73G0_WR_U8(a0, 0x49, 0U);
    AV1_S73G0_WR_U32(a0, 0x14, 0U);
    r = av1_s73gc_c_001404b0_pp(a0);
    AV1_S73G0_WR_S32(a0, 0x40, -1);
    AV1_S73G0_WR_U32(a0, 0x34, 0U);
    AV1_S73G0_WR_PTR(a0, 0x8, r);
    AV1_S73G0_WR_U8(a0, 0x4a, 1U);
    av1_s73gc_001404b8(a0);
    return a0;
}

u8 *av1_s73gc_00146fe0(u8 *a0) {
    u32 f;
    u32 v1;
    u32 v0;
    av1_s73gc_0014ee50(a0, &av1_s73gc_g_0042c890);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_00400e28);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_00400ee8);
    AV1_S73G0_WR_U8(a0, 0x450, 0U);
    AV1_S73G0_WR_U32(a0, 0x4e0, 0U);
    f = AV1_S73G0_RD_U32(a0, 0x10);
    v1 = av1_s73gc_g_0042c6e0 | av1_s73gc_g_0042c6b0;
    AV1_S73G0_WR_U32(a0, 0x440, 0U);
    v0 = v1 | av1_s73gc_g_0042c6a8;
    AV1_S73G0_WR_U32(a0, 0x4a0, 0U);
    AV1_S73G0_WR_U32(a0, 0x10, f | v0);
    av1_s73gc_c_001472d0_vppppppp(a0, 0U, 0U, 0U, 0U, 0U, 0U, v0, v1, v0);
    return a0;
}

void av1_s73gc_0012ecd8(u8 *a0, void *a1) {
    u8 *sub = AV1_S73G0_OFF(a0, 1808);
    u8 *vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
    void *r = NULL;
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PP0(vt, 0x344) != NULL)
#endif
    {
        r = AV1_S73G0_VCALL_PP0(vt, 0x344)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x340)));
    }
    av1_s73gc_c_0033f838_vpppiii(sub, r, a1, 0, 1, 1);
    av1_s73gc_c_00340348_vpff(sub, 40.0f, 40.0f);
    av1_s73gc_c_003402e0_vpff(sub, 0.5f, 0.5f);
    av1_s73gc_c_00340248_vpff(sub, 60.0f, 202.0f);
    av1_s73gc_c_0033f518_vpp(sub, AV1_S73G0_OFF(a0, 944));
    av1_s73gc_c_003403f0_vpi(sub, 0);
}

u8 *av1_s73gc_00105888(u8 *a0) {
    u8 *p = AV1_S73G0_OFF(a0, 1392);
    s32 i = 2;
    av1_s73gc_c_0030bc98_vpp(a0, av1_s73gc_g_0042c950);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_003ed3c8);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_003ed3a8);
    AV1_S73G0_WR_PTR(a0, 0x51c, av1_s73gc_ro_003ed2e0);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_003ed470);
    do {
        av1_s73gc_c_00105dd0_vp(p);
        i--;
        p += 48;
    } while (i != -1);
    AV1_S73G0_WR_F32(a0, 0x568, 1.5f);
    AV1_S73G0_WR_F32(a0, 0x56c, 0.3f);
    AV1_S73G0_WR_U32(a0, 0x560, 0U);
    AV1_S73G0_WR_U32(a0, 0x564, 0U);
    return a0;
}

s32 av1_s73gc_00143c50(u8 *a0, void *a1) {
    s32 prev;
    u8 *g;
    u8 *vt;
    s32 n;
    s32 sz;
    s32 ret = 0;
    prev = AV1_S73G0_RD_S32(a0, 0x28);
    av1_s73gc_c_00143928_vpi(a0, prev);
    g = av1_s73gc_g_0042a8f8;
    vt = AV1_S73G0_RD_PTR(g, 0x8);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V1P(vt, 0x94) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V1P(vt, 0x94)(AV1_S73G0_OFF(g, AV1_S73G0_RD_S16(vt, 0x90)), (void *)(av1_s73gc_uptr)(u32)AV1_S73G0_RD_S32(a0, 0x28));
    }
    n = av1_s73gc_c_00143df0_ipp(a0, a1);
    g = av1_s73gc_g_0042a8f8;
    vt = AV1_S73G0_RD_PTR(g, 0x8);
    sz = 0;
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PP0(vt, 0xe4) != NULL)
#endif
    {
        sz = (s32)(av1_s73gc_uptr)AV1_S73G0_VCALL_PP0(vt, 0xe4)(AV1_S73G0_OFF(g, AV1_S73G0_RD_S16(vt, 0xe0)));
    }
    g = av1_s73gc_g_0042a8f8;
    vt = AV1_S73G0_RD_PTR(g, 0x8);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PSIIP(vt, 0x2c) != NULL)
#endif
    {
        if (AV1_S73G0_VCALL_PSIIP(vt, 0x2c)(AV1_S73G0_OFF(g, AV1_S73G0_RD_S16(vt, 0x28)), n * sz, &n) != 0) {
            ret = n;
        }
    }
    AV1_S73G0_WR_S32(a0, 0x28, prev);
    return ret;
}

u8 *av1_s73gc_001138d8(u8 *a0) {
    u8 *s5 = AV1_S73G0_OFF(a0, 448);
    u8 *s4;
    u8 *s3;
    u8 *s1;
    u8 *s0;
    av1_s73gc_c_0033b5d0_vp(s5);
    AV1_S73G0_WR_PTR(a0, 0x1a0, av1_s73gc_ro_00407388);
    s4 = AV1_S73G0_OFF(a0, 0xb340);
    av1_s73gc_c_00343a58_vp(s4);
    s3 = AV1_S73G0_OFF(a0, 0xb540);
    av1_s73gc_c_0033b5d0_vp(s3);
    s1 = AV1_S73G0_OFF(a0, 0x16880);
    av1_s73gc_c_0033b5d0_vp(s1);
    s0 = AV1_S73G0_OFF(a0, 0x21bc0);
    av1_s73gc_c_00335de0_pp(s0);
    av1_s73gc_c_0033f5a8_vpp(s5, s4);
    av1_s73gc_c_0033f5a8_vpp(s5, s3);
    av1_s73gc_c_0033f5a8_vpp(s5, s1);
    av1_s73gc_c_0033f5a8_vpp(AV1_S73G0_OFF(a0, 0x16a40), s0);
    return a0;
}

u8 *av1_s73gc_0010fad8(u8 *a0, void *a1) {
    u8 *s2 = AV1_S73G0_OFF(a0, 944);
    u8 *s3 = AV1_S73G0_OFF(a0, 1808);
    u8 *s4 = AV1_S73G0_OFF(a0, 1376);
    u8 *s5 = AV1_S73G0_OFF(a0, 432);
    u8 *s1 = AV1_S73G0_OFF(a0, 2240);
    av1_s73gc_c_0033f410_vp(a0);
    AV1_S73G0_WR_PTR(a0, 0x1a0, av1_s73gc_ro_00408940);
    av1_s73gc_c_00343a58_vp(s5);
    av1_s73gc_c_0033f410_vp(s2);
    av1_s73gc_c_0033f410_vp(s4);
    av1_s73gc_c_0033f410_vp(s3);
    av1_s73gc_c_0033f410_vp(s1);
    AV1_S73G0_WR_PTR(a0, 0xa70, a1);
    av1_s73gc_c_0033f5a8_vpp(s3, s1);
    av1_s73gc_c_0033f5a8_vpp(s1, s2);
    av1_s73gc_c_0033f5a8_vpp(s2, s5);
    av1_s73gc_c_0033f5a8_vpp(a0, s4);
    av1_s73gc_c_0033f5a8_vpp(a0, s3);
    return a0;
}

void av1_s73gc_0012fd68(u8 *a0, u8 a1) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x20000);
    u8 *g;
    u8 *p;
    u8 *vt;
    AV1_S73G0_WR_U8(a0, 0x1b0, a1);
    if (AV1_S73G0_RD_S32(sub, 0x2018) == 1) {
        AV1_S73G0_WR_U32(sub, 0x2018, 0U);
    }
    g = av1_s73gc_g_00421f38;
    p = AV1_S73G0_OFF(AV1_S73G0_RD_PTR(g, 0x38d8), 0x807f0);
    if (av1_s73gc_c_0033b3e0_ip(p) != 0) {
        AV1_S73G0_WR_U8(sub, 0x2028, a1);
        g = av1_s73gc_g_00421f38;
        av1_s73gc_c_00340f18_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(g, 0x38d8), 0x807f0));
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x3fc) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x3fc)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x3f8)));
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x41c) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x41c)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x418)));
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x1ac) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V0(vt, 0x1ac)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x1a8)));
    }
    av1_s73gc_c_00287fe0_vpuff(av1_s73gc_g_00420dc0, 0U, 1.0f, 0.0f);
}

void av1_s73gc_0012f108(u8 *a0) {
    u8 *s0 = AV1_S73G0_OFF(a0, 5072);
    void *obj;
    av1_s73gc_c_00340fc8_vpi(s0, -1);
    obj = av1_s73gc_c_0021d158_pu(76U);
    av1_s73gc_c_00345850_ppifffff(obj, 1, 0.5f, 1.0f, 0.5f, 60.0f, 0.0f);
    av1_s73gc_c_003450c0_vpp(s0, obj);
    av1_s73gc_c_00345770_vpf(s0, 80.0f);
    av1_s73gc_c_003457c8_vpf(s0, -4.0f);
    av1_s73gc_c_003402e0_vpff(s0, 0.5f, 0.5f);
    av1_s73gc_c_00340270_vpff(s0, 0.5f, 0.35f);
    av1_s73gc_c_00340618_vpffff(s0, 1.0f, 1.0f, 1.0f, 0.0f);
}

void av1_s73gc_00140e80(u8 *a0) {
    s32 prev = av1_s73gc_g_00434930.f4;
    u8 *s1;
    s32 idx;
    u8 *p;
    u8 *q;
    av1_s73gc_g_00434930.f4 = 99;
    av1_s73gc_00140518(a0);
    s1 = AV1_S73G0_RD_PTR(a0, 0x2c);
    idx = av1_s73gc_c_00140670_ipi(a0, av1_s73gc_g_00434930.f4);
    AV1_S73G0_WR_U8(a0, 0x48, 1U);
    AV1_S73G0_WR_U8(a0, 0x49, 0U);
    p = AV1_S73G0_OFF(s1, idx * 176);
    AV1_S73G0_WR_PTR(a0, 0x20, p);
    av1_s73gc_00140840(a0, AV1_S73G0_RD_U32(p, 0x4));
    p = AV1_S73G0_RD_PTR(a0, 0x20);
    av1_s73gc_c_002c7398_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1c), AV1_S73G0_RD_S32(p, 0x68)));
    p = AV1_S73G0_RD_PTR(a0, 0x20);
    q = (u8 *)av1_s73gc_c_002c72c8_ppp(
        AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1c), AV1_S73G0_RD_S32(p, 0x68)),
        AV1_S73G0_RD_PTR(a0, 0x18));
    AV1_S73G0_WR_PTR(a0, 0x18, q);
    AV1_S73G0_WR_S32(a0, 0x14, 1);
    av1_s73gc_c_00142a48_vpu(a0, 0x10000000U);
    av1_s73gc_c_001429a0_vp(a0);
    AV1_S73G0_WR_U8(a0, 0x48, 0U);
    av1_s73gc_00140518(a0);
    av1_s73gc_c_002df280_vp(AV1_S73G0_OFF(av1_s73gc_g_0042ad84, 20));
    av1_s73gc_g_00434930.f4 = prev;
}

void av1_s73gc_001144e8(u8 *a0) {
    u8 *vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
    s16 d = AV1_S73G0_RD_S16(vt, 0x80);
    f32 f0;
    f32 f1;
    u8 *g;
    void *r = NULL;
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_V1P(vt, 0x34c) != NULL)
#endif
    {
        AV1_S73G0_VCALL_V1P(vt, 0x34c)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x348)), av1_s73gc_ro_003efe70);
    }
    f0 = av1_s73gc_c_0033f728_f();
    f1 = av1_s73gc_c_0033f760_f();
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0x84) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0x84)(AV1_S73G0_OFF(a0, d), f0, f1);
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xe4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xe4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0xe0)), 0.5f, 0.5f);
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xb4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xb4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0xb0)), 0.5f, 0.5f);
    }
    g = av1_s73gc_g_0042a8f8;
    vt = AV1_S73G0_RD_PTR(g, 0x8);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PP0(vt, 0x44) != NULL)
#endif
    {
        r = AV1_S73G0_VCALL_PP0(vt, 0x44)(AV1_S73G0_OFF(g, AV1_S73G0_RD_S16(vt, 0x40)));
    }
    {
        u8 *sub = AV1_S73G0_OFF(a0, 0x48000);
        AV1_S73G0_WR_PTR(sub, 0x1c68, r);
        AV1_S73G0_WR_U8(sub, 0x1c64, 0U);
    }
}

void av1_s73gc_0012aa90(u8 *a0, const void *a1, const void *a2, const void *a3, void *a4, void *a5, void *a6, void *a7) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x1db30);
    av1_s73gc_c_0033bd40_vp(sub);
    av1_s73gc_c_0033b310_vpp(sub, a1);
    av1_s73gc_c_0033bfb8_vpp(sub, a2);
    av1_s73gc_c_0033bc00_vppi(sub, a3, (s32)(av1_s73gc_uptr)a5);
    av1_s73gc_c_0033bc00_vppi(sub, a4, (s32)(av1_s73gc_uptr)a5);
    av1_s73gc_c_0033c328_vpi(sub, (s32)(av1_s73gc_uptr)a4);
    av1_s73gc_c_0033aaa8_vpfu(sub, 0.75f, 0U);
    av1_s73gc_c_0033bdf0_vpp(sub, a5);
    av1_s73gc_c_0033c310_vppp(sub, a6, (a7 != NULL) ? a7 : NULL);
}

void av1_s73gc_0012ed98(u8 *a0, f32 f1) {
    u8 *p = AV1_S73G0_RD_PTR(a0, 0x6d0);
    if (p == NULL) {
        av1_s73gc_c_00341938_vpffff(AV1_S73G0_OFF(a0, 1376), 0.0f, 1.0f - f1, 1.0f, 1.0f);
    } else {
        f32 f22 = AV1_S73G0_RD_F32(a0, 0x654);
        f32 f20 = 1.0f - f1;
        av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(p, 2548), 0.0f, f22);
        av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x6d0), 2548), 0.3f, f20);
        av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x6d0), 2548), 0);
        av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x6d0), 2644), 0.0f, f22);
        av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x6d0), 2644), 0.3f, f20);
        av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x6d0), 2644), 0);
    }
}

void *av1_s73gc_0011d640(f32 f1, f32 f2) {
    u8 *obj = (u8 *)av1_s73gc_c_0021d158_pu(512U);
    u8 *vt;
    av1_s73gc_c_00343a58_vp(obj);
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPIIII(vt, 0x10c) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPIIII(vt, 0x10c)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0x108)), 255, 255, 255, 255);
    }
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xc4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xc4)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0xc0)), 1.0f, 1.0f);
    }
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xe4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xe4)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0xe0)), 1.0f, 0.5f);
    }
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPF(vt, 0x3ec) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPF(vt, 0x3ec)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0x3e8)), 600.0f);
    }
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xa4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xa4)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0xa0)), f1, f2);
    }
    vt = AV1_S73G0_RD_PTR(obj, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPF(vt, 0x3dc) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPF(vt, 0x3dc)(AV1_S73G0_OFF(obj, AV1_S73G0_RD_S16(vt, 0x3d8)), 0.0f);
    }
    return obj;
}

void av1_s73gc_0012fc58(u8 *a0) {
    s32 i = 0;
    u8 *vt_arr = AV1_S73G0_OFF(a0, 864);
    u8 *obj_arr = AV1_S73G0_OFF(a0, 448);
    do {
        u8 *vt = AV1_S73G0_RD_PTR(vt_arr, 0);
        vt_arr += 512;
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_V0(vt, 0x34) != NULL)
#endif
        {
            AV1_S73G0_VCALL_V0(vt, 0x34)(AV1_S73G0_OFF(obj_arr, AV1_S73G0_RD_S16(vt, 0x30)));
        }
        obj_arr += 512;
        vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_VPIFFFF(vt, 0x3b4) != NULL)
#endif
        {
            AV1_S73G0_VCALL_VPIFFFF(vt, 0x3b4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x3b0)), i, 1.0f, 1.0f, 0.6f, 1.0f);
        }
        vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_VPIFFF(vt, 0x3bc) != NULL)
#endif
        {
            AV1_S73G0_VCALL_VPIFFF(vt, 0x3bc)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x3b8)), i, 40.0f, 0.0f, 0.0f);
        }
        vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S73G0_VCALL_VPIIIII(vt, 0x3c4) != NULL)
#endif
        {
            AV1_S73G0_VCALL_VPIIIII(vt, 0x3c4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x3c0)), i, 0, 255, 2, 2);
        }
        i++;
    } while (i < 9);
}

void av1_s73gc_0010ed88(u8 *a0) {
    u8 *s0 = AV1_S73G0_OFF(a0, 544);
    f32 x;
    f32 y;
    AV1_S73G0_WR_U32(a0, 0xfa0, 0U);
    av1_s73gc_c_00340028_vpppiii(s0, AV1_S73G0_RD_PTR(a0, 0xc), 0x12345678U, 0, 1, 1);
    av1_s73gc_c_003408b8_vpiiiii(s0, 0, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 1, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 2, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 3, 0, 0, 0, 255);
    av1_s73gc_c_00340248_vpff(s0, 0.0f, 0.0f);
    x = av1_s73gc_c_0033f728_f();
    av1_s73gc_c_003403a0_vpf(s0, x);
    y = av1_s73gc_c_0033f760_f();
    av1_s73gc_c_003403a8_vpf(s0, y);
    av1_s73gc_c_0033fcd8_vp(s0);
    av1_s73gc_c_00340e98_vp(s0);
    AV1_S73G0_WR_F32(a0, 0xfa4, 30.0f);
}

void av1_s73gc_0012df18(u8 *a0) {
    f32 f20 = 0.0f;
    f32 f21 = 0.001f;
    u8 *p;
    AV1_S73G0_WR_F32(a0, 0x15e0, 0.2f);
    av1_s73gc_c_00340fc8_vpi(AV1_S73G0_OFF(a0, 5616), 0);
    p = AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1760), 772);
    av1_s73gc_c_00334750_vpff(p, f20, AV1_S73G0_RD_F32(a0, 0x1650));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1760), 772), AV1_S73G0_RD_F32(a0, 0x15e0) - f21, AV1_S73G0_RD_F32(a0, 0x1650));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1760), 772), AV1_S73G0_RD_F32(a0, 0x15e0), f20);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1760), 772), 0);
    av1_s73gc_c_00340fc8_vpi(AV1_S73G0_OFF(a0, 6048), 0);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1910), 772), f20, AV1_S73G0_RD_F32(a0, 0x1800));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1910), 772), AV1_S73G0_RD_F32(a0, 0x15e0) - f21, AV1_S73G0_RD_F32(a0, 0x1800));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1910), 772), AV1_S73G0_RD_F32(a0, 0x15e0), f20);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x1910), 772), 0);
    av1_s73gc_c_00340f10_vp(AV1_S73G0_OFF(a0, 6992));
    av1_s73gc_c_002503f0_vi(1);
}

void av1_s73gc_001105f8(u8 *a0) {
    u8 *s0 = (u8 *)av1_s73gc_c_0010ffb8_pp(AV1_S73G0_OFF(a0, 16));
    if (s0 == NULL) {
        return;
    }
    if (AV1_S73G0_RD_PTR(s0, 0x520) == NULL) {
        av1_s73gc_c_00340fc8_vpi(AV1_S73G0_OFF(s0, 944), 0);
    }
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 244));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 244), 0.0f, AV1_S73G0_RD_F32(s0, 0x3e4));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 244), 0.1f, 1.0f);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 244), 1);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 244), 0);
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 292));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 292), 0.0f, AV1_S73G0_RD_F32(s0, 0x3e8));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 292), 0.1f, 1.0f);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 292), 1);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(s0, 0x520), 292), 0);
}

void av1_s73gc_00108bd0(u8 *a0) {
    u8 *p0 = (u8 *)av1_s73gc_c_0021d158_pu(20U);
    u8 *p1;
    AV1_S73G0_WR_U32(p0, 0xc, 0U);
    av1_s73gc_c_0020c658_vpiff(p0, 5, 0.6667f, 0.1f);
    AV1_S73G0_WR_PTR(a0, 0x3c, p0);
    p1 = (u8 *)av1_s73gc_c_0021d158_pu(20U);
    AV1_S73G0_WR_U32(p1, 0xc, 0U);
    av1_s73gc_c_0020c658_vpiff(p1, 5, 2.0f, 0.1f);
    AV1_S73G0_WR_PTR(a0, 0x40, p1);
    av1_s73gc_c_002753a0_viipf(20, 15, NULL, 0.0f);
    av1_s73gc_c_00275d00_viiiiiffffff(0, 0, 1, 0, AV1_S73G0_RD_PTR(a0, 0x3c), 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f);
    av1_s73gc_c_00275d00_viiiiiffffff(1, 0, 1, 0, AV1_S73G0_RD_PTR(a0, 0x40), 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f);
    av1_s73gc_c_0010b550_vp(a0);
}

void av1_s73gc_001242e8(void) {
    u8 *s2 = av1_s73gc_g_004338c0;
    u8 *s3;
    u8 *sub;
    u8 *s0;
    u8 *s1;
    Av1S73GcU64Pair p;
    av1_s73gc_c_00288920_vppp(s2, NULL, NULL);
    s3 = (u8 *)av1_s73gc_c_002874f8_pp(av1_s73gc_ro_003f1260);
    AV1_S73G0_WR_PTR(s2, 0x78, AV1_S73G0_RD_PTR(s3, 0x0));
    AV1_S73G0_WR_F32(s2, 0x8c, 1.0f);
    p = AV1_S73G0_RD_U64P(av1_s73gc_g_00421d10, 0);
    AV1_S73G0_WR_U64P(s2, 0xd0, p);
    AV1_S73G0_WR_U8(AV1_S73G0_OFF(s2, 208), 0x8, av1_s73gc_g_00421d10[8]);
    AV1_S73G0_WR_U8(AV1_S73G0_OFF(s2, 208), 0x9, av1_s73gc_g_00421d10[9]);
    AV1_S73G0_WR_U8(AV1_S73G0_OFF(s2, 208), 0xa, av1_s73gc_g_00421d10[10]);
    sub = AV1_S73G0_RD_PTR(s3, 0x0);
    s0 = AV1_S73G0_RD_PTR(sub, 0x64);
    s1 = AV1_S73G0_RD_PTR(s0, 0x38);
    if (s1 != NULL) {
        void *mem = av1_s73gc_c_0021d158_pu(48U);
        void *res = av1_s73gc_c_00252bb0_ppppii(mem, s0, s1, 0, -1);
        AV1_S73G0_WR_PTR(s2, 0x90, res);
    }
    av1_s73gc_c_00252e90_vpi(AV1_S73G0_RD_PTR(s2, 0x90), 15);
    av1_s73gc_c_00299a80_vp(AV1_S73G0_RD_PTR(s3, 0x0));
    av1_s73gc_c_0028edb0_vp(s2);
    av1_s73gc_c_002be8f8_vf(0.015625f);
    AV1_S73G0_WR_PTR(s2, 0x174, av1_s73gc_c_002c2328_pip(1, AV1_S73G0_RD_PTR(s2, 0xc)));
    av1_s73gc_c_00298b58_vppl(av1_s73gc_ro_003f1278, s2, 0);
    av1_s73gc_c_002aeca8_viiii(1, 1, 1, 1);
}

void av1_s73gc_0012dab0(u8 *a0) {
    u8 *s0 = AV1_S73G0_OFF(a0, 0x8bb30);
    u8 *p1 = AV1_S73G0_RD_PTR(AV1_S73G0_RD_PTR(av1_s73gc_g_00421f38, 0x38d8), 0x1b0);
    av1_s73gc_c_0033f838_vpppiii(s0, p1, (void *)(av1_s73gc_uptr)9U, 0, 1, 1);
    av1_s73gc_c_003402e0_vpff(s0, 0.5f, 0.05f);
    av1_s73gc_c_00340270_vpff(s0, 0.5f, 0.25f);
    av1_s73gc_c_00340348_vpff(s0, (f32)av1_s73gc_ro_003e5700[0] * 0.9f, (f32)av1_s73gc_ro_003e5700[1] * 0.4f);
    av1_s73gc_c_0033bff8_vpfff(s0, 35.0f, -4.0f, 0.5f);
    av1_s73gc_c_0033bfd8_vpffff(s0, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s73gc_c_003404c8_vpffff(s0, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s73gc_c_0033bfb8_vpp(s0, av1_s73gc_ro_003f1c48);
}

void av1_s73gc_0012e470(u8 *a0) {
    u8 *s3 = AV1_S73G0_OFF(a0, 2240);
    u8 *s2 = AV1_S73G0_OFF(a0, 2672);
    u8 *s0 = AV1_S73G0_OFF(a0, 3104);
    u8 *vt;
    s16 d;
    f32 f0;
    f32 f1;
    AV1_S73G0_WR_U32(a0, 0x15d4, 0U);
    av1_s73gc_c_0033f5a8_vpp(a0, s3);
    av1_s73gc_c_0033f5a8_vpp(a0, s2);
    av1_s73gc_c_0033f5a8_vpp(a0, s0);
    av1_s73gc_c_0033f5a8_vpp(a0, AV1_S73G0_OFF(a0, 5072));
    av1_s73gc_c_0033f5a8_vpp(a0, AV1_S73G0_OFF(a0, 432));
    av1_s73gc_c_0033f5a8_vpp(s3, AV1_S73G0_OFF(a0, 3536));
    av1_s73gc_c_0033f5a8_vpp(s2, AV1_S73G0_OFF(a0, 4048));
    av1_s73gc_c_0033f5a8_vpp(s0, AV1_S73G0_OFF(a0, 4560));
    av1_s73gc_c_00340fc8_vpi(s3, -1);
    av1_s73gc_c_00340fc8_vpi(s2, -1);
    av1_s73gc_c_00340fc8_vpi(s0, -1);
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
    d = AV1_S73G0_RD_S16(vt, 0x80);
    f0 = av1_s73gc_c_0033f728_f();
    f1 = av1_s73gc_c_0033f760_f();
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0x84) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0x84)(AV1_S73G0_OFF(a0, d), f0, f1);
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xe4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xe4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0xe0)), 0.5f, 0.5f);
    }
    vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_VPFF(vt, 0xb4) != NULL)
#endif
    {
        AV1_S73G0_VCALL_VPFF(vt, 0xb4)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0xb0)), 0.5f, 0.5f);
    }
}

s32 av1_s73gc_0013d8a0(u8 *a0) {
    OPENTAK_ALIGNED(8) char buf0[128];
    OPENTAK_ALIGNED(8) char buf1[128];
    u8 *sub = AV1_S73G0_RD_PTR(a0, 0x21c);
    s32 idx = AV1_S73G0_RD_S32(sub, 0x4);
    const char *s = "";
    u8 *r;
    void *h;
#if !defined(__mips__)
    if (idx >= 0 && idx < 0x36 && av1_s73gc_ro_003ded38[idx].f0 != NULL)
#endif
    {
        s = av1_s73gc_ro_003ded38[idx].f0;
    }
    av1_s73gc_c_0038131c_vpp(buf1, (void *)s);
    if (av1_s73gc_c_00385298_ipp(buf1, av1_s73gc_g_004221b0) != 0) {
        av1_s73gc_c_003821d0_vppp(buf0, av1_s73gc_g_00422358, buf1);
    }
    av1_s73gc_c_00287bc8_vpii(buf0, 25, 16);
    h = av1_s73gc_c_00288540_p();
    r = (u8 *)av1_s73gc_c_0034a668_pppp(av1_s73gc_g_0042b988, av1_s73gc_g_00422368, h);
    av1_s73gc_c_0034a130_vppii(av1_s73gc_g_0042b988, av1_s73gc_g_00422378, 4, 3);
    r = (u8 *)av1_s73gc_c_0034b000_pppp(av1_s73gc_g_0042b988, av1_s73gc_g_00422380, av1_s73gc_g_00422378);
    r = (u8 *)av1_s73gc_c_00350020_pp(r);
    AV1_S73G0_WR_PTR(a0, 0x38f0, r);
    r = (u8 *)av1_s73gc_c_00349ac0_ppp(av1_s73gc_g_0042b988, av1_s73gc_g_0042820c);
    AV1_S73G0_WR_F32(r, 0x8, 40.0f);
    sub = AV1_S73G0_RD_PTR(a0, 0x21c);
    if (AV1_S73G0_RD_S32(sub, 0x10) == 2) {
        av1_s73gc_c_00349ac0_ppp(av1_s73gc_g_0042b988, AV1_S73G0_OFF(av1_s73gc_g_0042820c, 240));
    }
    return 1;
}

u8 *av1_s73gc_00158958(u8 *a0) {
    u8 *s3 = AV1_S73G0_OFF(a0, 1380);
    u8 *s1 = AV1_S73G0_OFF(a0, 1400);
    u8 *s4 = AV1_S73G0_OFF(a0, 1420);
    u8 *s5 = AV1_S73G0_OFF(a0, 1440);
    u8 *s6 = AV1_S73G0_OFF(a0, 1460);
    av1_s73gc_c_0030bc98_vpp(a0, av1_s73gc_g_0042c920);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_003fe830);
    AV1_S73G0_WR_PTR(a0, 0x51c, av1_s73gc_ro_003fe768);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_003fe8f8);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_003fe850);
    AV1_S73G0_WR_PTR(a0, 0x564, av1_s73gc_c_0021d208_pu(128U));
    AV1_S73G0_WR_S32(s3, 0x8, 8);
    AV1_S73G0_WR_S32(s3, 0xc, 8);
    AV1_S73G0_WR_U8(s3, 0x11, 0U);
    AV1_S73G0_WR_U32(s3, 0x4, 0U);
    AV1_S73G0_WR_U8(s3, 0x10, 0U);
    AV1_S73G0_WR_PTR(a0, 0x578, av1_s73gc_c_0021d208_pu(32U));
    AV1_S73G0_WR_S32(s1, 0x8, 8);
    AV1_S73G0_WR_S32(s1, 0xc, 8);
    AV1_S73G0_WR_U8(s1, 0x11, 0U);
    AV1_S73G0_WR_U32(s1, 0x4, 0U);
    AV1_S73G0_WR_U8(s1, 0x10, 0U);
    AV1_S73G0_WR_PTR(a0, 0x58c, av1_s73gc_c_0021d208_pu(128U));
    AV1_S73G0_WR_S32(s4, 0x8, 8);
    AV1_S73G0_WR_S32(s4, 0xc, 8);
    AV1_S73G0_WR_U8(s4, 0x11, 0U);
    AV1_S73G0_WR_U32(s4, 0x4, 0U);
    AV1_S73G0_WR_U8(s4, 0x10, 0U);
    AV1_S73G0_WR_PTR(a0, 0x5a0, av1_s73gc_c_0021d208_pu(128U));
    AV1_S73G0_WR_S32(s5, 0x8, 8);
    AV1_S73G0_WR_S32(s5, 0xc, 8);
    AV1_S73G0_WR_U8(s5, 0x11, 0U);
    AV1_S73G0_WR_U32(s5, 0x4, 0U);
    AV1_S73G0_WR_U8(s5, 0x10, 0U);
    AV1_S73G0_WR_PTR(a0, 0x5b4, av1_s73gc_c_0021d208_pu(32U));
    AV1_S73G0_WR_S32(s6, 0xc, 8);
    AV1_S73G0_WR_S32(s6, 0x8, 8);
    AV1_S73G0_WR_U8(s6, 0x11, 0U);
    AV1_S73G0_WR_U32(s6, 0x4, 0U);
    AV1_S73G0_WR_U8(s6, 0x10, 0U);
    av1_s73gc_c_00158aa8_vp(a0);
    return a0;
}

void av1_s73gc_0010efb8(u8 *a0) {
    u8 *s0 = AV1_S73G0_OFF(a0, 544);
    u8 *s2 = AV1_S73G0_OFF(a0, 32);
    f32 x;
    f32 y;
    AV1_S73G0_WR_U32(a0, 0xfa0, 1U);
    av1_s73gc_c_00340028_vpppiii(s0, AV1_S73G0_RD_PTR(a0, 0xc), 0x12345678U, 0, 1, 1);
    av1_s73gc_c_003408b8_vpiiiii(s0, 0, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 1, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 2, 0, 0, 0, 255);
    av1_s73gc_c_003408b8_vpiiiii(s0, 3, 0, 0, 0, 255);
    av1_s73gc_c_00340248_vpff(s0, 0.0f, 0.0f);
    x = av1_s73gc_c_0033f728_f();
    av1_s73gc_c_003403a0_vpf(s0, x);
    y = av1_s73gc_c_0033f760_f();
    av1_s73gc_c_003403a8_vpf(s0, y);
    av1_s73gc_c_0033fcd8_vp(s0);
    av1_s73gc_c_00340e98_vp(s0);
    av1_s73gc_c_003404c8_vpffff(s2, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_s73gc_c_00343d20_vpp(s2, av1_s73gc_ro_003ef9b8);
    av1_s73gc_c_0033fcd8_vp(s2);
    AV1_S73G0_WR_F32(a0, 0xfa4, 5.5f);
}

void av1_s73gc_0012a908(u8 *a0, const void *a1, const void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *a8, void *a9) {
    u8 *s1 = AV1_S73G0_OFF(a0, 0x1db30);
    u8 *s0;
    f32 h;
    av1_s73gc_c_0033bd40_vp(s1);
    av1_s73gc_c_0033b310_vpp(s1, a1);
    av1_s73gc_c_0033bfb8_vpp(s1, a2);
    av1_s73gc_c_0033bc00_vppi(s1, a4, (s32)(av1_s73gc_uptr)a5);
    av1_s73gc_c_0033bc00_vppi(s1, a3, (s32)(av1_s73gc_uptr)a7);
    av1_s73gc_c_0033c328_vpi(s1, (s32)(av1_s73gc_uptr)a5);
    av1_s73gc_c_0033aaa8_vpfu(s1, 0.75f, 0U);
    av1_s73gc_c_0033bdf0_vpp(s1, a7);
    av1_s73gc_c_0033bfd8_vpffff(s1, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s73gc_c_0033bff8_vpfff(s1, 30.0f, -4.0f, 0.5f);
    h = av1_s73gc_c_00341120_fp(s1);
    s0 = AV1_S73G0_OFF(a0, 0x23c30);
    av1_s73gc_c_00345800_vpf(s0, h - 40.0f);
    av1_s73gc_c_0033c310_vppp(s1, a8, (a9 != NULL) ? a9 : a6);
}

void av1_s73gc_0012c628(u8 *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u8 *s0 = AV1_S73G0_OFF(a0, 448);
    av1_s73gc_c_00340fc8_vpi(s0, 0);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 628), 1);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 628), 0.0f, AV1_S73G0_RD_F32(a0, 0x214));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 628), f1, f2);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 628), 0);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 676), 1);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 676), 0.0f, AV1_S73G0_RD_F32(a0, 0x218));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 676), f1, f3);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 676), 0);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 724), 1);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 724), 0.0f, AV1_S73G0_RD_F32(a0, 0x21c));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 724), f1, f4);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 724), 0);
    av1_s73gc_c_00334b58_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 580), 1);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 580), 0.0f, AV1_S73G0_RD_F32(a0, 0x210));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 580), f1, f5);
    av1_s73gc_c_00334bb8_vpi(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a0, 0x330), 580), 0);
}

void av1_s73gc_001310c8(void *a0, u8 *a1) {
    (void)a0;
    AV1_S73G0_INV_VPFFFF(a1, AV1_S73G0_RD_PTR(a1, 0x1a0), 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
    AV1_S73G0_INV_V1P(a1, AV1_S73G0_RD_PTR(a1, 0x1a0), 0x1c0, NULL);
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 580));
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 628));
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 676));
    av1_s73gc_c_00334980_vp(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 724));
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 580), 0.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 628), 0.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 676), 0.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 724), 0.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 580), 2.0f, 0.7f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 628), 2.0f, 0.7f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 676), 2.0f, 0.7f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 724), 2.0f, 0.7f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 580), 4.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 628), 4.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 676), 4.0f, 1.0f);
    av1_s73gc_c_00334750_vpff(AV1_S73G0_OFF(AV1_S73G0_RD_PTR(a1, 0x170), 724), 4.0f, 1.0f);
    av1_s73gc_c_0033ebb8_vpi(AV1_S73G0_RD_PTR(a1, 0x170), 1);
}

void av1_s73gc_0013d9f0(void) {
    av1_s73gc_c_00287da0_viff(0, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(1, 0.75f, 1.0f);
    av1_s73gc_c_00287da0_viff(2, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(3, 0.75f, 1.0f);
    av1_s73gc_c_00287da0_viff(4, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(5, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(6, 0.4f, 1.0f);
    av1_s73gc_c_00287da0_viff(7, 0.4f, 1.0f);
    av1_s73gc_c_00287da0_viff(8, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(9, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(10, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(11, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(12, 0.9f, 1.0f);
    av1_s73gc_c_00287da0_viff(13, 0.9f, 1.0f);
    av1_s73gc_c_00287da0_viff(14, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(15, 0.5f, 1.0f);
    av1_s73gc_c_00287da0_viff(16, 1.0f, 1.0f);
    av1_s73gc_c_00287da0_viff(17, 1.0f, 1.0f);
    av1_s73gc_c_00287da0_viff(18, 1.0f, 1.0f);
    av1_s73gc_c_00287da0_viff(19, 0.9f, 1.0f);
    av1_s73gc_c_00287da0_viff(19, 1.0f, 1.0f);
    av1_s73gc_c_00287d70_vi(1);
    av1_s73gc_c_00287e28_vp(av1_s73gc_g_00444360);
    av1_s73gc_c_00287f88_v();
}

void av1_s73gc_001194f8(u8 *a0) {
    u8 *s0 = AV1_S73G0_OFF(a0, 0x49c90);
    u8 *s1 = AV1_S73G0_OFF(a0, 0x49e40);
    u8 *vt = AV1_S73G0_RD_PTR(a0, 0x1a0);
    void *r = NULL;
    f32 f0;
    f32 f1;
    f32 x;
    f32 y;
    u8 *g;
    av1_s73gc_c_0033f5a8_vpp(a0, s0);
    av1_s73gc_c_0033f5a8_vpp(a0, s1);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PP0(vt, 0x35c) != NULL)
#endif
    {
        r = AV1_S73G0_VCALL_PP0(vt, 0x35c)(AV1_S73G0_OFF(a0, AV1_S73G0_RD_S16(vt, 0x358)));
    }
    av1_s73gc_c_0033f838_vpppiii(s0, r, (void *)(av1_s73gc_uptr)0x12345678U, 0, 1, 1);
    f0 = av1_s73gc_c_0033f728_f();
    f1 = av1_s73gc_c_0033f760_f();
    av1_s73gc_c_00340348_vpff(s0, f0, f1);
    av1_s73gc_c_003404c8_vpffff(s0, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s73gc_c_003403f0_vpi(s0, -150);
    av1_s73gc_c_00340270_vpff(s1, 0.5f, 0.5f);
    av1_s73gc_c_00345770_vpf(s1, 34.0f);
    av1_s73gc_c_003457c8_vpf(s1, -4.0f);
    av1_s73gc_c_003457e8_vpf(s1, -8.0f);
    av1_s73gc_c_003402e0_vpff(s1, 0.5f, 0.5f);
    x = av1_s73gc_c_0033f728_f();
    y = av1_s73gc_c_0033f760_f();
    av1_s73gc_c_00345820_vpff(s1, x * 0.85f, y * 0.85f);
    av1_s73gc_c_00345800_vpf(s1, av1_s73gc_c_0033f728_f() * 0.85f);
    av1_s73gc_c_00345810_vpf(s1, 0.5f);
    av1_s73gc_c_00340fc8_vpi(s1, 0);
    AV1_S73G0_WR_U8(AV1_S73G0_OFF(a0, 0x48000), 0x2040, 0U);
    g = av1_s73gc_gp_0042a8fc;
    vt = AV1_S73G0_RD_PTR(g, 0x0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S73G0_VCALL_PP0(vt, 0x2c) != NULL)
#endif
    {
        u8 *ret = (u8 *)AV1_S73G0_VCALL_PP0(vt, 0x2c)(AV1_S73G0_OFF(g, AV1_S73G0_RD_S16(vt, 0x28)));
        AV1_S73G0_WR_U8(ret, 0x6d, 1U);
    }
}

void *av1_s73gc_00151e10(u8 *a0) {
    av1_s73gc_c_0030bc98_vpp(a0, av1_s73gc_g_0042c910);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_003ff6b8);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_003ff698);
    AV1_S73G0_WR_PTR(a0, 0x51c, av1_s73gc_ro_003ff5d0);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_003ff760);
    AV1_S73G0_WR_U32(a0, 0x568, 0U);
    return a0;
}

void *av1_s73gc_001545f8(u8 *a0) {
    av1_s73gc_c_00324b80_vpp(a0, av1_s73gc_g_0042c8a0);
    AV1_S73G0_WR_PTR(a0, 0x218, av1_s73gc_ro_003ff940);
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_003ff960);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_003ffa08);
    AV1_S73G0_WR_U8(a0, 0x610, 1U);
    AV1_S73G0_WR_U32(a0, 0x60c, 0U);
    AV1_S73G0_WR_U32(a0, 0x5dc, 0U);
    return a0;
}

s32 av1_s73gc_0010f5c0(void) {
    av1_s73gc_c_00335148_v();
    av1_s73gc_g_00434930.f4 = 33;
    av1_s73gc_c_00349470_vpu(av1_s73gc_g_0042b988, 1U);
    return 4;
}

s32 av1_s73gc_0010f2b0(void) {
    av1_s73gc_c_00335148_v();
    if (av1_s73gc_g_00434930.f4 == -1) {
        av1_s73gc_g_00434930.f4 = 55;
        return 1;
    }
    if (av1_s73gc_g_00434930.f4 == 55) {
        AV1_S73G0_WR_U32(av1_s73gc_g_00421628, 0xec, 1U);
        return 2;
    }
    return 3;
}

void av1_s73gc_0011ba98(u8 *a0) {
    u8 *sub = AV1_S73G0_OFF(a0, 0x18000);
    u8 v = AV1_S73G0_RD_U8(sub, 0x3270) ^ 1U;
    AV1_S73G0_WR_U8(sub, 0x3270, v);
    if (v != 0U) {
        av1_s73gc_c_00349a88_vpi(av1_s73gc_g_0042b988, 1);
        av1_s73gc_c_00340200_vpipp(AV1_S73G0_OFF(a0, 0x16830), 50, 0, 1, 1);
        av1_s73gc_c_00340200_vpipp(AV1_S73G0_OFF(a0, 0x169e0), 53, 0, 1, 1);
    } else {
        av1_s73gc_c_00349a88_vpi(av1_s73gc_g_0042b988, 0);
        av1_s73gc_c_00340200_vpipp(AV1_S73G0_OFF(a0, 0x16830), 51, 0, 1, 1);
        av1_s73gc_c_00340200_vpipp(AV1_S73G0_OFF(a0, 0x169e0), 52, 0, 1, 1);
    }
}

void av1_s73gc_00124220(u8 *a0, f32 f12, void *a1_unused, s32 a2) {
    (void)a1_unused;
    if (AV1_S73G0_RD_U8(a0, 0xc0) == 0U) {
        AV1_S73G0_WR_U32(a0, 0xb8, 11U);
        av1_s73gc_c_0012d460_vp(AV1_S73G0_RD_PTR(av1_s73gc_g_00421f38, 0x38d8));
        AV1_S73G0_WR_U8(a0, 0xc0, (u8)a2);
        AV1_S73G0_WR_F32(a0, 0xbc, f12);
    }
}

void av1_s73gc_00126378(u8 *a0) {
    u8 *s0;
    u8 *p;
    if (AV1_S73G0_RD_S32(AV1_S73G0_RD_PTR(av1_s73gc_g_00421f38, 0x21c), 0x4) == 33) {
        u8 *s1 = AV1_S73G0_OFF(a0, 0x70000);
        u8 *obj = (u8 *)av1_s73gc_c_0021d158_pu(7504U);
        av1_s73gc_c_0012e1e0_pp(obj);
        AV1_S73G0_WR_PTR(obj, 0x1a0, av1_s73gc_ro_004044a8);
        av1_s73gc_c_0033f410_vp(AV1_S73G0_OFF(obj, 5616));
        av1_s73gc_c_0033f410_vp(AV1_S73G0_OFF(obj, 6048));
        av1_s73gc_c_00343a58_vp(AV1_S73G0_OFF(obj, 6480));
        av1_s73gc_c_00343a58_vp(AV1_S73G0_OFF(obj, 6992));
        AV1_S73G0_WR_PTR(s1, 0x7ad0, obj);
    }
    s0 = AV1_S73G0_OFF(a0, 0x70000);
    p = AV1_S73G0_RD_PTR(s0, 0x7ad0);
    if (p != NULL) {
        AV1_S73G0_INV_V0(p, AV1_S73G0_RD_PTR(p, 0x1a0), 0x320);
        p = AV1_S73G0_RD_PTR(s0, 0x7ad0);
    }
    av1_s73gc_c_0033f5a8_vpp(a0, p);
}

void av1_s73gc_00140840(u8 *a0, u32 a1) {
    void *r;
    av1_s73gc_c_00140670_ipi(a0, (s32)av1_s73gc_g_00434934);
    r = AV1_S73G0_INV_PPU(av1_s73gc_g_0042a8f8, AV1_S73G0_RD_PTR(av1_s73gc_g_0042a8f8, 0x8), 0x98, a1);
    AV1_S73G0_WR_PTR(a0, 0x18, r);
    AV1_S73G0_WR_PTR(a0, 0x1c, AV1_S73G0_RD_PTR(a0, 0x30));
    if (a1 != 0U) {
        AV1_S73G0_WR_U32(AV1_S73G0_RD_PTR(a0, 0x20), 0x4, a1);
        av1_s73gc_c_00380e38_vpui(AV1_S73G0_RD_PTR(a0, 0x18), 0, a1);
    }
}

void av1_s73gc_00147228(u8 *a0, void *a1) {
    u8 *p;
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_00400e28);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_00400ee8);
    if (AV1_S73G0_RD_PTR(a0, 0x4a0) != NULL) {
        av1_s73gc_c_00267cf8_vpp(av1_s73gc_g_00429030, AV1_S73G0_OFF(a0, 1184));
    }
    p = AV1_S73G0_RD_PTR(a0, 0x440);
    if (p != NULL) {
        av1_s73gc_c_002aa0b8_vp(p);
        AV1_S73G0_WR_PTR(a0, 0x440, NULL);
    }
    AV1_S73G0_WR_PTR(a0, 0x1f0, av1_s73gc_ro_00414798);
    AV1_S73G0_WR_PTR(a0, 0x30, av1_s73gc_ro_00414858);
    av1_s73gc_c_002fbaa8_vpp(AV1_S73G0_OFF(a0, 496), NULL);
    av1_s73gc_c_002ee030_vpp(a0, a1);
}
