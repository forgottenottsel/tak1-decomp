#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 HUD / UI / EzNode (-G0 -fno-common -snas). */

#if defined(__mips__)
typedef unsigned int av1_s73wh_u128 __attribute__((mode(TI)));
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_COFF(b, o)        ((const u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s73wh_u128;
extern void av1_s73wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s73wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s73wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s73wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static inline const u8 *av1_s73wh_coff(const void *b, s32 o) { return (b != NULL) ? ((const u8 *)b + o) : NULL; }
static __attribute__((unused)) inline s8 av1_s73wh_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s73wh_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s73wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s73wh_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s73wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s73wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s73wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s73wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s73wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s73wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s73wh_cptr_read((b), (o))
#define AV1_RD_S8(b, o)       av1_s73wh_rd_s8((b), (o))
#define AV1_RD_U8(b, o)       av1_s73wh_rd_u8((b), (o))
#define AV1_RD_S16(b, o)      av1_s73wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s73wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s73wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s73wh_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s73wh_rd_f32((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s73wh_wr_u8((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s73wh_wr_s16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s73wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s73wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s73wh_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s73wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s73wh_off((b), (o))
#define AV1_COFF(b, o)        av1_s73wh_coff((b), (o))
#endif

typedef void (*Av1S73whVtV0)(void *self);
typedef void (*Av1S73whVtV1)(void *self, s32 a1);
typedef void (*Av1S73whVtV1P)(void *self, void *p1);
typedef void (*Av1S73whVtV1F)(void *self, f32 a1);
typedef void (*Av1S73whVtV2)(void *self, s32 a1, s32 a2);
typedef void (*Av1S73whVtV2F)(void *self, f32 a1, f32 a2);
typedef void (*Av1S73whVtV2IP)(void *self, s32 a1, void *p2);
typedef void (*Av1S73whVtV3F)(void *self, f32 a1, f32 a2, f32 a3);
typedef void (*Av1S73whVtV4F)(void *self, f32 a1, f32 a2, f32 a3, f32 a4);
typedef void (*Av1S73whVtV4I)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef void (*Av1S73whVtV4P)(void *self, void *p1, void *p2, void *p3, void *p4);
typedef void (*Av1S73whVtVPFF)(void *self, void *p1, f32 f1, f32 f2);
typedef void (*Av1S73whVtV4B)(void *self, s32 a1, u8 a2, s8 a3, s8 a4);
typedef s32 (*Av1S73whVtI0)(void *self);
typedef s32 (*Av1S73whVtI1)(void *self, s32 a1);
typedef f32 (*Av1S73whVtF0)(void *self);
typedef u8 *(*Av1S73whVtP0)(void *self);

#if !defined(__mips__)
static void av1_s73wh_noop_v0(void *self) { (void)self; }
static void av1_s73wh_noop_v1(void *self, s32 a1) { (void)self; (void)a1; }
static void av1_s73wh_noop_v1p(void *self, void *p1) { (void)self; (void)p1; }
static void av1_s73wh_noop_v1f(void *self, f32 a1) { (void)self; (void)a1; }
static void av1_s73wh_noop_v2(void *self, s32 a1, s32 a2) { (void)self; (void)a1; (void)a2; }
static void av1_s73wh_noop_v2f(void *self, f32 a1, f32 a2) { (void)self; (void)a1; (void)a2; }
static void av1_s73wh_noop_v2ip(void *self, s32 a1, void *p2) { (void)self; (void)a1; (void)p2; }
static void av1_s73wh_noop_v3f(void *self, f32 a1, f32 a2, f32 a3) { (void)self; (void)a1; (void)a2; (void)a3; }
static void av1_s73wh_noop_v4f(void *self, f32 a1, f32 a2, f32 a3, f32 a4) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; }
static void av1_s73wh_noop_v4i(void *self, s32 a1, s32 a2, s32 a3, s32 a4) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; }
static void av1_s73wh_noop_v4p(void *self, void *p1, void *p2, void *p3, void *p4) { (void)self; (void)p1; (void)p2; (void)p3; (void)p4; }
static void av1_s73wh_noop_vpff(void *self, void *p1, f32 f1, f32 f2) { (void)self; (void)p1; (void)f1; (void)f2; }
static void av1_s73wh_noop_v4b(void *self, s32 a1, u8 a2, s8 a3, s8 a4) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; }
static s32 av1_s73wh_noop_i0(void *self) { (void)self; return 0; }
static s32 av1_s73wh_noop_i1(void *self, s32 a1) { (void)self; (void)a1; return 0; }
static f32 av1_s73wh_noop_f0(void *self) { (void)self; return 0.0f; }
static u8 *av1_s73wh_noop_p0(void *self) { (void)self; return NULL; }
static inline Av1S73whVtV0 av1_s73wh_rdfn_v0(const void *vt, s32 o) { Av1S73whVtV0 fn; if (vt == NULL) { return av1_s73wh_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v0; }
static inline Av1S73whVtV1 av1_s73wh_rdfn_v1(const void *vt, s32 o) { Av1S73whVtV1 fn; if (vt == NULL) { return av1_s73wh_noop_v1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v1; }
static inline Av1S73whVtV1P av1_s73wh_rdfn_v1p(const void *vt, s32 o) { Av1S73whVtV1P fn; if (vt == NULL) { return av1_s73wh_noop_v1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v1p; }
static inline Av1S73whVtV1F av1_s73wh_rdfn_v1f(const void *vt, s32 o) { Av1S73whVtV1F fn; if (vt == NULL) { return av1_s73wh_noop_v1f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v1f; }
static inline Av1S73whVtV2 av1_s73wh_rdfn_v2(const void *vt, s32 o) { Av1S73whVtV2 fn; if (vt == NULL) { return av1_s73wh_noop_v2; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v2; }
static inline Av1S73whVtV2F av1_s73wh_rdfn_v2f(const void *vt, s32 o) { Av1S73whVtV2F fn; if (vt == NULL) { return av1_s73wh_noop_v2f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v2f; }
static inline Av1S73whVtV2IP av1_s73wh_rdfn_v2ip(const void *vt, s32 o) { Av1S73whVtV2IP fn; if (vt == NULL) { return av1_s73wh_noop_v2ip; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v2ip; }
static inline Av1S73whVtV3F av1_s73wh_rdfn_v3f(const void *vt, s32 o) { Av1S73whVtV3F fn; if (vt == NULL) { return av1_s73wh_noop_v3f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v3f; }
static inline Av1S73whVtV4F av1_s73wh_rdfn_v4f(const void *vt, s32 o) { Av1S73whVtV4F fn; if (vt == NULL) { return av1_s73wh_noop_v4f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v4f; }
static inline Av1S73whVtV4I av1_s73wh_rdfn_v4i(const void *vt, s32 o) { Av1S73whVtV4I fn; if (vt == NULL) { return av1_s73wh_noop_v4i; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v4i; }
static __attribute__((unused)) inline Av1S73whVtV4P av1_s73wh_rdfn_v4p(const void *vt, s32 o) { Av1S73whVtV4P fn; if (vt == NULL) { return av1_s73wh_noop_v4p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v4p; }
static __attribute__((unused)) inline Av1S73whVtVPFF av1_s73wh_rdfn_vpff(const void *vt, s32 o) { Av1S73whVtVPFF fn; if (vt == NULL) { return av1_s73wh_noop_vpff; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_vpff; }
static __attribute__((unused)) inline Av1S73whVtV4B av1_s73wh_rdfn_v4b(const void *vt, s32 o) { Av1S73whVtV4B fn; if (vt == NULL) { return av1_s73wh_noop_v4b; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_v4b; }
static inline Av1S73whVtI0 av1_s73wh_rdfn_i0(const void *vt, s32 o) { Av1S73whVtI0 fn; if (vt == NULL) { return av1_s73wh_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_i0; }
static inline Av1S73whVtI1 av1_s73wh_rdfn_i1(const void *vt, s32 o) { Av1S73whVtI1 fn; if (vt == NULL) { return av1_s73wh_noop_i1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_i1; }
static inline Av1S73whVtF0 av1_s73wh_rdfn_f0(const void *vt, s32 o) { Av1S73whVtF0 fn; if (vt == NULL) { return av1_s73wh_noop_f0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_f0; }
static inline Av1S73whVtP0 av1_s73wh_rdfn_p0(const void *vt, s32 o) { Av1S73whVtP0 fn; if (vt == NULL) { return av1_s73wh_noop_p0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_noop_p0; }
#define AV1_VCALL_V0(vt, o)   (av1_s73wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)   (av1_s73wh_rdfn_v1((vt), (o)))
#define AV1_VCALL_V1P(vt, o)  (av1_s73wh_rdfn_v1p((vt), (o)))
#define AV1_VCALL_V1F(vt, o)  (av1_s73wh_rdfn_v1f((vt), (o)))
#define AV1_VCALL_V2(vt, o)   (av1_s73wh_rdfn_v2((vt), (o)))
#define AV1_VCALL_V2F(vt, o)  (av1_s73wh_rdfn_v2f((vt), (o)))
#define AV1_VCALL_V2IP(vt, o) (av1_s73wh_rdfn_v2ip((vt), (o)))
#define AV1_VCALL_V3F(vt, o)  (av1_s73wh_rdfn_v3f((vt), (o)))
#define AV1_VCALL_V4F(vt, o)  (av1_s73wh_rdfn_v4f((vt), (o)))
#define AV1_VCALL_V4I(vt, o)  (av1_s73wh_rdfn_v4i((vt), (o)))
#define AV1_VCALL_V4P(vt, o)  (av1_s73wh_rdfn_v4p((vt), (o)))
#define AV1_VCALL_VPFF(vt, o) (av1_s73wh_rdfn_vpff((vt), (o)))
#define AV1_VCALL_V4B(vt, o)  (av1_s73wh_rdfn_v4b((vt), (o)))
#define AV1_VCALL_I0(vt, o)   (av1_s73wh_rdfn_i0((vt), (o)))
#define AV1_VCALL_I1(vt, o)   (av1_s73wh_rdfn_i1((vt), (o)))
#define AV1_VCALL_F0(vt, o)   (av1_s73wh_rdfn_f0((vt), (o)))
#define AV1_VCALL_P0(vt, o)   (av1_s73wh_rdfn_p0((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtV0)
#define AV1_VCALL_V1(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtV1)
#define AV1_VCALL_V1P(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV1P)
#define AV1_VCALL_V1F(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV1F)
#define AV1_VCALL_V2(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtV2)
#define AV1_VCALL_V2F(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV2F)
#define AV1_VCALL_V2IP(vt, o) AV1_VCALL((vt), (o), Av1S73whVtV2IP)
#define AV1_VCALL_V3F(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV3F)
#define AV1_VCALL_V4F(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV4F)
#define AV1_VCALL_V4I(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV4I)
#define AV1_VCALL_V4P(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV4P)
#define AV1_VCALL_VPFF(vt, o) AV1_VCALL((vt), (o), Av1S73whVtVPFF)
#define AV1_VCALL_V4B(vt, o)  AV1_VCALL((vt), (o), Av1S73whVtV4B)
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtI0)
#define AV1_VCALL_I1(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtI1)
#define AV1_VCALL_F0(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtF0)
#define AV1_VCALL_P0(vt, o)   AV1_VCALL((vt), (o), Av1S73whVtP0)
#endif

#define AV1_TV0(obj, vo, so)            AV1_VCALL_V0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TV1(obj, vo, so, a1)        AV1_VCALL_V1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TV1P(obj, vo, so, p1)       AV1_VCALL_V1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1))
#define AV1_TV1F(obj, vo, so, a1)       AV1_VCALL_V1F(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TV2(obj, vo, so, a1, a2)    AV1_VCALL_V2(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2))
#define AV1_TV2F(obj, vo, so, a1, a2)   AV1_VCALL_V2F(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2))
#define AV1_TV2IP(obj, vo, so, a1, p2)  AV1_VCALL_V2IP(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (p2))
#define AV1_TV3F(obj, vo, so, a1, a2, a3) AV1_VCALL_V3F(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2), (a3))
#define AV1_TV4F(obj, vo, so, a1, a2, a3, a4) AV1_VCALL_V4F(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2), (a3), (a4))
#define AV1_TV4I(obj, vo, so, a1, a2, a3, a4) AV1_VCALL_V4I(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2), (a3), (a4))
#define AV1_TV4P(obj, vo, so, p1, p2, p3, p4) AV1_VCALL_V4P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1), (p2), (p3), (p4))
#define AV1_TVPFF(obj, vo, so, p1, f1, f2) AV1_VCALL_VPFF(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1), (f1), (f2))
#define AV1_TV4B(obj, vo, so, a, b, c, d) AV1_VCALL_V4B(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a), (b), (c), (d))
#define AV1_TI0(obj, vo, so)            AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI1(obj, vo, so, a1)        AV1_VCALL_I1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TF0(obj, vo, so)            AV1_VCALL_F0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TP0(obj, vo, so)            AV1_VCALL_P0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))

extern const u8 av1_s73wh_vt_004176f0[];
extern const u8 av1_s73wh_vt_00418f28[];
extern const u8 av1_s73wh_vt_00418150[];
extern const u8 av1_s73wh_vt_00416470[];
extern void *av1_s73wh_g_0042cf24;
extern u8 av1_s73wh_g_0042b8f8[];
extern u8 av1_s73wh_g_0042b920[];
extern u8 av1_s73wh_g_003e7298[];
extern void *av1_s73wh_g_0042d2c4;
extern void *av1_s73wh_g_0042d2c8;

extern s32 av1_s73wh_c_00212798(s32 a);
extern void *av1_s73wh_c_0021ca78(s32 size, s32 align, s32 flags);
extern void av1_s73wh_c_0021d098(void *p);
extern void *av1_s73wh_c_0021d158(s32 size);
extern void *av1_s73wh_c_0021d208(s32 size);
extern void av1_s73wh_c_0021d2b8(void *p);
extern void av1_s73wh_c_0021d348(void *p);
extern s32 av1_s73wh_c_0028c110(void *p, s32 a1, s32 a2);
extern void av1_s73wh_c_0028cfa0(void *p, s32 a1);
extern void av1_s73wh_c_002b2da0(void *p);
extern void *av1_s73wh_c_003310b8(s32 size);
extern void av1_s73wh_c_00334238(void *p, s32 a1);
extern void av1_s73wh_c_00334750(void *p, f32 a, f32 b);
extern void av1_s73wh_c_00334838(void *p, f32 a, f32 b);
extern void av1_s73wh_c_00334b58(void *p, s32 a);
extern void av1_s73wh_c_00334bb8(void *p, s32 a);
extern s32 av1_s73wh_c_00335168(void);
extern void av1_s73wh_c_003355d8(void *p);
extern void av1_s73wh_c_00337540(void *p, void *p1);
extern void av1_s73wh_c_00339598(void *p);
extern void av1_s73wh_c_003395c0(void *p, void *p1);
extern void av1_s73wh_c_00339670(void *p, void *p1);
extern u8 *av1_s73wh_c_003398b0(void *p, void *p1);
extern u8 *av1_s73wh_c_0033b540(void *p, void *p1);
extern u8 *av1_s73wh_c_00342c80(void *p);
extern void av1_s73wh_c_0033f238(void *p);
extern void av1_s73wh_c_0033f410(void *p);
extern void av1_s73wh_c_0033f4a0(void *p, s32 a);
extern void av1_s73wh_c_0033f5a8(void *p, void *p1);
extern void av1_s73wh_c_0033f8b8(void *p);
extern void av1_s73wh_c_0033f990(void *p);
extern void av1_s73wh_c_0033ff18(void *p);
extern void av1_s73wh_c_00340028(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s73wh_c_003402e0(void *p, f32 a, f32 b);
extern void av1_s73wh_c_003402f0(void *p, f32 a, f32 b);
extern void av1_s73wh_c_00340318(void *p, f32 a, f32 b);
extern void av1_s73wh_c_00340fb0(void *p, s32 a1, u8 a2, s8 a3, s8 a4);
extern void av1_s73wh_c_00340fc8(void *p, s32 a1);
extern void av1_s73wh_c_00341d70(void *p);
extern s32 av1_s73wh_c_00343040(const void *p, ...);
extern void av1_s73wh_c_00343108(void *dst, const char *s);
extern void av1_s73wh_c_00343160(void *dst, const void *src, s32 n);
extern s32 av1_s73wh_c_003431d8(void *p);
extern void av1_s73wh_c_00343398(void *p);
extern s32 av1_s73wh_c_003436a0(void *p);
extern void av1_s73wh_c_00343a58(void *p);
extern void av1_s73wh_c_00343b40(void *p);
extern void av1_s73wh_c_00343d20(void *p);
extern void av1_s73wh_c_00345770(void *p, f32 a);
extern void av1_s73wh_c_003457c8(void *p, f32 a);
extern void av1_s73wh_c_00345810(void *p, f32 a);
extern void av1_s73wh_c_003463d8(void *p);
extern void av1_s73wh_c_00380c84(void *dst, const void *src, s32 len);
extern void av1_s73wh_c_00380e38(void *dst, s32 val, s32 len);
extern s32 av1_s73wh_c_003811d0(const char *a, const char *b);
extern s32 av1_s73wh_c_00381438(const char *s);
extern void av1_s73wh_c_00381908(void *dst, const void *src, s32 len);
extern s32 av1_s73wh_c_00384098(void);
/* HUD Batch 3 additions */
extern const u8 av1_s73wh_vt_00417598[];
extern f32 av1_s73wh_c_00214640(void *p);
extern void av1_s73wh_c_00334b78(void *p, s32 a);
extern void av1_s73wh_c_00336fd8(void *p, void *a1, void *a2);
extern void av1_s73wh_c_00343ab0(void *p, s32 a);
extern void av1_s73wh_c_00346140(void *p, s32 a);
extern void *av1_s73wh_c_00383178(void *p);
extern s32 av1_s73wh_c_003831b8(void *p);

/* 0x003312c8 (96 B) */
u8 *av1_s73wh_003312c8(const char *s) {
    s32 len = av1_s73wh_c_00381438(s);
    u8 *dst = (u8 *)av1_s73wh_c_003310b8(len + 1);
    av1_s73wh_c_00381908(dst, s, len);
    AV1_WR_U8(dst, len, 0U);
    return dst;
}

/* 0x003313c0 (88 B) */
u8 *av1_s73wh_003313c0(const u8 *self, const char *name) {
    u8 *cur = AV1_RD_PTR(self, 0x14);
    while (cur != NULL) {
        if (av1_s73wh_c_003811d0((const char *)AV1_RD_CPTR(cur, 0), name) == 0) {
            return cur;
        }
        cur = AV1_RD_PTR(cur, 8);
    }
    return NULL;
}

/* 0x00331528 (68 B) */
void av1_s73wh_00331528(u8 *cur) {
    while (cur != NULL) {
        u8 *next = AV1_RD_PTR(cur, 8);
        av1_s73wh_c_0021d098(cur);
        cur = next;
    }
}

/* 0x00331578 (28 B) */
s32 av1_s73wh_00331578(void) {
    return av1_s73wh_c_00384098();
}

extern s32 av1_s73wh_c_00331600(s32 x);

/* 0x00331648 (60 B) */
s32 av1_s73wh_00331648(s32 a, s32 b) {
    if (a >= b) {
        return a;
    }
    return a + av1_s73wh_c_00331600(b - a);
}

/* 0x00334390 (88 B) */
void av1_s73wh_00334390(u8 *self) {
    AV1_TV0(self, 0x2c, 0x80);
    AV1_WR_U8(self, 0x10, 4U);
    AV1_WR_U8(self, 0x12, 0U);
    AV1_WR_U8(self, 0x13, 0U);
    AV1_WR_S32(self, 0x14, 0);
    AV1_WR_S32(self, 0x18, 0);
    AV1_WR_S32(self, 0x20, 0);
    AV1_WR_S32(self, 0x24, 0);
    AV1_WR_S32(self, 0x28, 0);
}

/* 0x00334ae0 (84 B) */
f32 av1_s73wh_00334ae0(const u8 *self) {
    const u8 *p = AV1_RD_CPTR(self, 0x18);
    if (p == NULL) {
        p = AV1_RD_CPTR(self, 0x14);
        if (p == NULL) {
            p = AV1_RD_CPTR(self, 0x20);
            if (p == NULL) {
                return 0.0f;
            }
        }
    }
    while (AV1_RD_CPTR(p, 4) != NULL) {
        p = AV1_RD_CPTR(p, 4);
    }
    return AV1_RD_F32(p, 8);
}

/* 0x00335bd8 (96 B) */
void av1_s73wh_00335bd8(u8 *self, s32 a1) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x338));
    const u8 *slot = AV1_COFF(vt, 0x338);
    s32 r = AV1_VCALL_I0(vt, 0x344)(AV1_OFF(self, AV1_RD_S16(vt, 0x340)));
    AV1_VCALL_V1(slot, 4)(adj, r + a1);
}

/* 0x003360c8 (100 B) */
void av1_s73wh_003360c8(u8 *self, s32 idx, f32 a, f32 b, f32 c) {
    u8 *p = AV1_OFF(AV1_OFF(self, idx * 0x580), 0x520);
    av1_s73wh_c_00345770(p, a);
    av1_s73wh_c_003457c8(p, b);
    av1_s73wh_c_00345810(p, c);
}

/* 0x00336e58 (88 B) */
void av1_s73wh_00336e58(u8 *self) {
    AV1_WR_S32(self, 0x98, 0);
    AV1_WR_S32(self, 0x9c, 0);
    AV1_WR_S32(self, 0xa0, 0);
    AV1_WR_S32(self, 0xa4, 0);
    av1_s73wh_c_00380e38(AV1_OFF(self, 0xa8), 0, 8);
    av1_s73wh_c_00380e38(AV1_OFF(self, 0xb0), 0, 8);
    AV1_WR_S32(self, 0xb8, 0);
    AV1_WR_S32(self, 0xbc, 0);
}

/* 0x003373c0 (68 B) */
void av1_s73wh_003373c0(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0x8c);
    if (p != NULL && AV1_RD_PTR(p, 0) != NULL) {
        AV1_TV1P(self, 0x10, 0x1a8, p);
    }
}

/* 0x00337408 (68 B) */
void av1_s73wh_00337408(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0x90);
    if (p != NULL && AV1_RD_PTR(p, 4) != NULL) {
        AV1_TV1P(self, 0x10, 0x1a8, AV1_RD_PTR(p, 4));
    }
}

/* 0x003374e8 (84 B) */
void av1_s73wh_003374e8(u8 *self) {
    while (AV1_RD_PTR(self, 0x8c) != NULL && AV1_RD_PTR(AV1_RD_PTR(self, 0x8c), 0) != NULL) {
        AV1_TV1P(self, 0x10, 0x1a8, AV1_RD_PTR(self, 0x8c));
    }
}

/* 0x00339610 (92 B) */
void av1_s73wh_00339610(u8 *self, u8 *other) {
    AV1_TV0(self, 0x10, 0x40);
    if (other != NULL) {
        AV1_TV1P(other, 0x10, 0x28, self);
    }
}

/* 0x00339840 (88 B) */
void av1_s73wh_00339840(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    u8 *prev;
    u8 *next;
    if (p != NULL && AV1_RD_PTR(p, 4) == self) {
        AV1_WR_PTR32(p, 4, AV1_RD_PTR(self, 8));
    }
    prev = AV1_RD_PTR(self, 0xc);
    if (prev != NULL) {
        AV1_WR_PTR32(prev, 8, AV1_RD_PTR(self, 8));
    }
    next = AV1_RD_PTR(self, 8);
    if (next != NULL) {
        AV1_WR_PTR32(next, 0xc, AV1_RD_PTR(self, 0xc));
    }
    AV1_WR_PTR32(self, 0, NULL);
    AV1_WR_PTR32(self, 8, NULL);
    AV1_WR_PTR32(self, 0xc, NULL);
}

/* 0x003398b8 (68 B) */
u8 *av1_s73wh_003398b8(const u8 *self) {
    u8 *p = AV1_RD_PTR(self, 4);
    if (p != NULL) {
        while (AV1_RD_PTR(p, 8) != NULL) {
            p = AV1_RD_PTR(p, 8);
        }
    }
    return p;
}

/* 0x00339900 (44 B) */
u8 *av1_s73wh_00339900(const u8 *self, s32 n) {
    u8 *p = AV1_RD_PTR(self, 4);
    if (n > 0) {
        do {
            if (p != NULL) {
                p = AV1_RD_PTR(p, 8);
            }
            n--;
        } while (n != 0);
    }
    return p;
}

/* 0x00339930 (52 B) */
s32 av1_s73wh_00339930(const u8 *self) {
    const u8 *p = AV1_RD_CPTR(self, 4);
    s32 n = 0;
    while (p != NULL) {
        p = AV1_RD_CPTR(p, 8);
        n++;
    }
    return n;
}

/* 0x00339968 (92 B) */
s32 av1_s73wh_00339968(const u8 *self) {
    u8 *p = AV1_RD_PTR(self, 4);
    s32 n = 0;
    while (p != NULL) {
        n += AV1_TI0(p, 0x10, 0x80) + 1;
        p = AV1_RD_PTR(p, 8);
    }
    return n;
}

/* 0x003399c8 (52 B) */
s32 av1_s73wh_003399c8(const u8 *self) {
    const u8 *p = AV1_RD_CPTR(self, 0);
    s32 n = 0;
    while (p != NULL) {
        p = AV1_RD_CPTR(p, 0);
        n++;
    }
    return n;
}

/* 0x00339a00 (52 B) */
s32 av1_s73wh_00339a00(const u8 *self) {
    s32 n = 0;
    while (AV1_RD_CPTR(self, 0xc) != NULL) {
        self = AV1_RD_CPTR(self, 0xc);
        n++;
    }
    return n;
}

void av1_s73wh_00346350(u8 *self, f32 a, f32 b);

/* 0x0033b310 (40 B) */
void av1_s73wh_0033b310(u8 *self) {
    av1_s73wh_00346350(AV1_OFF(self, 0x1c0), 0.5f, 0.0f);
}

/* 0x0033b860 (92 B) */
void av1_s73wh_0033b860(u8 *self, void *p1) {
    AV1_TV0(self, 0x1a0, 0x368);
    AV1_WR_S32(self, 0xb338, av1_s73wh_c_0028c110(p1, 0, 0));
}

/* 0x0033bf48 (20 B) */
void av1_s73wh_0033bf48(u8 *self, f32 a, f32 b) {
    u8 *p = AV1_OFF(self, 0xb2ec);
    AV1_WR_F32(p, 0, a);
    AV1_WR_F32(p, 4, b);
}

/* 0x003418d8 (52 B) */
s32 av1_s73wh_003418d8(const u8 *self) {
    s32 sum = 0;
    while (self != NULL) {
        s32 v = AV1_RD_S32(self, 0x110) + 100;
        self = AV1_RD_CPTR(self, 0);
        sum += v;
    }
    if (sum > 0xffff) {
        return 0xffff;
    }
    return sum;
}

/* 0x00343020 (32 B) */
void av1_s73wh_00343020(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0x16f4);
    if (p != AV1_OFF(self, 0x510)) {
        AV1_WR_PTR32(self, 0x16f4, AV1_RD_PTR(p, 0));
    }
}

/* 0x003430c8 (60 B) */
s32 av1_s73wh_003430c8(const char *s) {
    s32 n = 0;
    if (s != NULL && *s != '\0') {
        do {
            n++;
        } while (s[n] != '\0');
    }
    return n;
}

/* 0x003434e0 (84 B) */
void av1_s73wh_003434e0(u8 *self) {
    const u8 *vt = AV1_RD_CPTR(self, 8);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x18));
    const u8 *slot = AV1_COFF(vt, 0x18);
    s32 v = AV1_VCALL_I0(vt, 0x5c)(AV1_OFF(self, AV1_RD_S16(vt, 0x58)));
    AV1_VCALL_V1(slot, 4)(adj, v);
}

/* 0x00343538 (60 B) */
void av1_s73wh_00343538(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 4);
    if (p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
    AV1_WR_PTR32(self, 4, NULL);
    AV1_WR_PTR32(self, 0, NULL);
}

/* 0x003435e0 (84 B) */
void av1_s73wh_003435e0(u8 *self) {
    const u8 *vt = AV1_RD_CPTR(self, 8);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x30));
    const u8 *slot = AV1_COFF(vt, 0x30);
    s32 v = av1_s73wh_c_00343040(av1_s73wh_g_0042b8f8);
    AV1_VCALL_V1(slot, 4)(adj, v);
}

/* 0x003436a8 (72 B) */
s32 av1_s73wh_003436a8(u8 *self, s32 idx) {
    const s8 *p = (const s8 *)AV1_TP0(self, 8, 0x48);
    if (p != NULL) {
        return p[idx];
    }
    return 0;
}

/* 0x00343758 (40 B) */
s32 av1_s73wh_00343758(const u8 *self) {
    return av1_s73wh_c_003431d8(AV1_RD_PTR(self, 4)) ? 0 : -1;
}

/* 0x00343780 (92 B) */
void av1_s73wh_00343780(u8 *self, u8 *other) {
    const u8 *vt = AV1_RD_CPTR(self, 8);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x70));
    const u8 *slot = AV1_COFF(vt, 0x70);
    s32 v = AV1_TI0(other, 8, 0x48);
    AV1_VCALL_V1(slot, 4)(adj, v);
}

/* 0x003438b0 (92 B) */
void av1_s73wh_003438b0(u8 *self, u8 *other) {
    const u8 *vt = AV1_RD_CPTR(self, 8);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x80));
    const u8 *slot = AV1_COFF(vt, 0x80);
    s32 v = AV1_TI0(other, 8, 0x48);
    AV1_VCALL_V1(slot, 4)(adj, v);
}

/* 0x00343930 (92 B) */
void av1_s73wh_00343930(u8 *self, u8 *other) {
    const u8 *vt = AV1_RD_CPTR(self, 8);
    u8 *adj = AV1_OFF(self, AV1_RD_S16(vt, 0x90));
    const u8 *slot = AV1_COFF(vt, 0x90);
    s32 v = AV1_TI0(other, 8, 0x48);
    AV1_VCALL_V1(slot, 4)(adj, v);
}

/* 0x00343d68 (100 B) */
void av1_s73wh_00343d68(u8 *self) {
    u8 *p;
    av1_s73wh_c_0033f8b8(self);
    av1_s73wh_00343538(AV1_OFF(self, 0x1b4));
    AV1_TV0(self, 0x1a0, 0x50);
    p = AV1_RD_PTR(self, 0x1f8);
    if (p != NULL) {
        AV1_TV1(p, 0, 8, 3);
    }
    AV1_WR_PTR32(self, 0x1f8, NULL);
}

/* 0x00343dd0 (64 B) */
void av1_s73wh_00343dd0(u8 *self) {
    av1_s73wh_c_00341d70(self);
    AV1_TV2(self, 0x1a0, 0x420, 0, 0);
}

/* 0x00345200 (56 B) */
void av1_s73wh_00345200(u8 *self, s32 a1) {
    if (a1 != 0) {
        AV1_TV2(self, 0x1a0, 0x420, 1, a1);
    }
}

/* 0x00345680 (76 B) */
void av1_s73wh_00345680(u8 *self) {
    av1_s73wh_c_0033ff18(self);
    AV1_TV0(self, 0x1a0, 0x390);
    AV1_TV0(self, 0x1a0, 0x2e0);
}

/* 0x00345778 (76 B) */
f32 av1_s73wh_00345778(u8 *self) {
    f32 v = AV1_RD_F32(self, 0x1c0);
    if (v > 0.0f) {
        return v;
    }
    return AV1_TF0(self, 0x1a0, 0x378);
}

/* 0x00345c18 (88 B) */
s32 av1_s73wh_00345c18(u8 *self, void *p1) {
    s32 r;
    AV1_TV0(self, 8, 0x20);
    r = av1_s73wh_c_0028c110(p1, 0, 0);
    AV1_WR_S32(self, 4, r);
    return r != 0;
}

/* 0x00345c80 (80 B) */
void av1_s73wh_00345c80(u8 *self) {
    if (AV1_TI0(self, 8, 0x50) != 0) {
        AV1_TV0(self, 8, 0x38);
    }
}

/* 0x00346350 (72 B) */
void av1_s73wh_00346350(u8 *self, f32 a, f32 b) {
    av1_s73wh_c_00343d20(AV1_OFF(self, 0x2d90));
    AV1_WR_F32(self, 0x2f90, a);
    AV1_WR_F32(self, 0x2f94, b);
}

/* 0x00347f08 (72 B) */
f32 av1_s73wh_00347f08(u8 *self) {
    av1_s73wh_c_00340028(AV1_OFF(self, 0x360), AV1_RD_S32(self, 0x14), AV1_RD_S32(self, 0x18) + 1, 0, 1, 1);
    return (f32)AV1_RD_S32(self, 0x37c);
}

/* 0x00347f50 (72 B) */
f32 av1_s73wh_00347f50(u8 *self) {
    av1_s73wh_c_00340028(AV1_OFF(self, 0x360), AV1_RD_S32(self, 0x14), AV1_RD_S32(self, 0x18) + 1, 0, 1, 1);
    return (f32)AV1_RD_S32(self, 0x380);
}

/* 0x00334980 (160 B) */
void av1_s73wh_00334980(u8 *self) {
    u8 *head;
    AV1_TV0(self, 0x2c, 0xd8);
    head = AV1_RD_PTR(self, 0x20);
    if (head != NULL) {
        if (AV1_RD_PTR(head, 4) != NULL) {
            do {
                av1_s73wh_c_00334238(AV1_RD_PTR(AV1_RD_PTR(self, 0x20), 4), 3);
            } while (AV1_RD_PTR(AV1_RD_PTR(self, 0x20), 4) != NULL);
        }
        if (AV1_RD_PTR(self, 0x20) != NULL) {
            av1_s73wh_c_00334238(AV1_RD_PTR(self, 0x20), 3);
        }
        AV1_WR_PTR32(self, 0x20, NULL);
        AV1_WR_PTR32(self, 0x14, NULL);
        AV1_WR_PTR32(self, 0x18, NULL);
        AV1_WR_PTR32(self, 8, NULL);
    } else {
        AV1_WR_PTR32(self, 8, NULL);
    }
    AV1_WR_PTR32(self, 0xc, NULL);
    AV1_WR_PTR32(self, 4, NULL);
}

/* 0x00334a20 (124 B) */
void av1_s73wh_00334a20(u8 *self, const u8 *other, f32 da, f32 db) {
    if (other != NULL) {
        const u8 *cur = AV1_RD_CPTR(other, 0x20);
        while (cur != NULL) {
            AV1_TV2F(self, 0x2c, 0x58, AV1_RD_F32(cur, 8) + da, AV1_RD_F32(cur, 0xc) + db);
        }
    }
}

/* 0x00335de0 (156 B) */
u8 *av1_s73wh_00335de0(u8 *self) {
    s32 i;
    u32 j;
    u8 *p;
    av1_s73wh_c_0033f410(self);
    AV1_WR_PTR32(self, 0x1a0, av1_s73wh_vt_00418150);
    p = AV1_OFF(self, 0x1b0);
    i = 11;
    do {
        av1_s73wh_c_003355d8(p);
        i--;
        p = AV1_OFF(p, 0x580);
    } while (i != -1);
    AV1_WR_U8(self, 0x43b0, 0U);
    j = 0U;
    p = AV1_OFF(self, 0x1b0);
    do {
        av1_s73wh_c_0033f5a8(self, p);
        j++;
        p = AV1_OFF(p, 0x580);
    } while (j < 12U);
    return self;
}

/* 0x00337450 (104 B) */
void av1_s73wh_00337450(u8 *self) {
    u8 *cur = AV1_TP0(self, 0x10, 0x1b8);
    if (cur != NULL) {
        AV1_TV0(cur, 0x10, 0x198);
    }
    AV1_TV0(self, 0x10, 0x170);
}

/* 0x003389f0 (136 B) */
void av1_s73wh_003389f0(u8 *self, void *p1) {
    if (AV1_RD_S32(self, 0x8c) != AV1_RD_S32(p1, 0)) {
        u8 **arr = (u8 **)AV1_OFF(self, 0x3d0);
        s32 i = 17;
        do {
            AV1_TV1(*arr, 0x2c, 0xc8, 0);
            arr++;
            i--;
        } while (i >= 0);
    }
    av1_s73wh_c_00337540(self, p1);
}

/* 0x00338e28 (116 B) */
void av1_s73wh_00338e28(u8 *self) {
    u8 *cur = AV1_TP0(self, 0x10, 0x1b8);
    if (cur != NULL && AV1_TI1(cur, 0x10, 0x138, 1) != 0) {
        u8 v = AV1_RD_U8(self, 0xc0);
        AV1_WR_U8(self, 0xc0, (u8)(v ^ 1U));
        return;
    }
    av1_s73wh_00337450(self);
}

/* 0x0033a948 (164 B) */
void av1_s73wh_0033a948(u8 *self) {
    av1_s73wh_c_0033f990(self);
    av1_s73wh_c_003463d8(AV1_OFF(self, 0x1c0));
    av1_s73wh_c_003463d8(AV1_OFF(self, 0x3160));
    AV1_TV4F(self, 0x1a0, 0x340, 1.0f, 1.0f, 1.0f, 1.0f);
    AV1_TV3F(self, 0x1a0, 0x348, 0.0f, 0.0f, 0.5f);
    AV1_TV4I(self, 0x1a0, 0x350, 0, 0xff, 2, 2);
}

/* 0x0033a9f0 (180 B) */
void av1_s73wh_0033a9f0(u8 *self, s32 flag) {
    if (flag != 0) {
        f32 k = -3.0f;
        av1_s73wh_00334980(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214));
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214), 0.0f, k);
        av1_s73wh_c_00334838(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214), 2.0f, k);
        av1_s73wh_c_00334838(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214), 4.0f, k);
        av1_s73wh_c_00334b58(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214), 1);
        av1_s73wh_c_00334bb8(AV1_OFF(AV1_RD_PTR(self, 0x330), 0x214), 1);
    } else {
        av1_s73wh_c_0033f238(AV1_RD_PTR(self, 0x330));
    }
}

/* 0x0033d1e0 (144 B) */
void av1_s73wh_0033d1e0(u8 *self) {
    u8 *base = AV1_OFF(self, 0x8000);
    u8 *a = AV1_RD_PTR(base, 0x32c8);
    u8 *b = AV1_RD_PTR(base, 0x32c4);
    if (a != b) {
        if (a != NULL) {
            AV1_TV0(self, 0x1a0, 0x4e8);
            AV1_TV0(self, 0x1a0, 0x4f0);
            b = AV1_RD_PTR(base, 0x32c4);
        }
        if (b != NULL) {
            AV1_TV0(self, 0x1a0, 0x4e0);
        }
    }
}

/* 0x0033dec8 (148 B) */
void av1_s73wh_0033dec8(u8 *self, s32 idx, s32 a1, u8 a2, s8 a3, s8 a4) {
    u8 *sub = AV1_OFF(self, idx * 0x580 + 0x7100);
    av1_s73wh_c_00340fb0(AV1_OFF(sub, 0x1c0), a1, a2, a3, a4);
    av1_s73wh_c_00340fb0(AV1_OFF(sub, 0x370), a1, a2, a3, a4);
}

/* 0x0033dfe0 (104 B) */
void av1_s73wh_0033dfe0(u8 *self, f32 a, f32 b) {
    u8 *p = AV1_OFF(self, 0x7470);
    s32 i = 3;
    do {
        av1_s73wh_c_00345770(p, a);
        i--;
        av1_s73wh_c_003457c8(p, b);
        p = AV1_OFF(p, 0x580);
    } while (i >= 0);
}

/* 0x00342978 (144 B) */
void av1_s73wh_00342978(u8 *self) {
    if (AV1_RD_PTR(self, 0x174) != NULL) {
        s32 i;
        for (i = 0; i < AV1_RD_S32(self, 0x178); i++) {
            u8 *item = AV1_RD_PTR(AV1_RD_PTR(self, 0x174), i * 4);
            if (item != NULL) {
                av1_s73wh_c_002b2da0(item);
            }
        }
        if (AV1_RD_PTR(self, 0x174) != NULL) {
            av1_s73wh_c_0021d348(AV1_RD_PTR(self, 0x174));
        }
        AV1_WR_PTR32(self, 0x174, NULL);
        AV1_WR_S32(self, 0x178, 0);
    }
}

/* 0x00342b90 (156 B) */
void av1_s73wh_00342b90(u8 *self) {
    if (AV1_RD_PTR(self, 0x17c) != NULL) {
        s32 i;
        for (i = 0; i < AV1_RD_S32(self, 0x180); i++) {
            u8 *item = AV1_RD_PTR(AV1_RD_PTR(self, 0x17c), i * 4);
            if (item != NULL) {
                av1_s73wh_c_002b2da0(item);
            }
            AV1_WR_PTR32(AV1_RD_PTR(self, 0x17c), i * 4, NULL);
        }
        av1_s73wh_c_0021d2b8(AV1_RD_PTR(self, 0x17c));
        AV1_WR_PTR32(self, 0x17c, NULL);
        AV1_WR_S32(self, 0x180, 0);
    }
}

/* 0x00342f58 (176 B) */
s32 av1_s73wh_00342f58(u8 *self, void *p1) {
    u8 *obj = av1_s73wh_c_00342c80((u8 *)av1_s73wh_c_0021d158(0x11e0));
    if (obj != NULL) {
        s32 next_id = AV1_RD_S32(self, 0x16fc) + 1;
        AV1_WR_S32(self, 0x16fc, next_id);
        AV1_TV2IP(obj, 0x10, 0x98, 0, p1);
        AV1_TV1(obj, 0x10, 0xa8, AV1_RD_S32(self, 0x16fc));
        AV1_TV1(obj, 0x10, 0x20, AV1_RD_S32(self, 0x16f4));
        AV1_WR_PTR32(self, 0x16f0, obj);
        return AV1_RD_S32(self, 0x16fc);
    }
    return 0;
}

/* 0x00343578 (104 B) */
void av1_s73wh_00343578(u8 *self, const char *s) {
    s32 len = av1_s73wh_003430c8(s);
    if (AV1_RD_S32(self, 0) < len) {
        AV1_TV1(self, 8, 0x10, len);
    }
    av1_s73wh_c_00343108(AV1_RD_PTR(self, 4), s);
}

/* 0x003439b8 (156 B) */
void av1_s73wh_003439b8(u8 *self, const char *s, s32 pos) {
    s32 len = av1_s73wh_003430c8(s);
    if (len < pos) {
        AV1_TV1P(self, 8, 0xc0, (void *)s);
        return;
    }
    if (AV1_RD_S32(self, 0) < pos) {
        AV1_TV1(self, 8, 0x10, pos);
    }
    av1_s73wh_c_00380c84(AV1_RD_PTR(self, 4), s, pos);
}

/* 0x00343ca0 (124 B) */
void av1_s73wh_00343ca0(u8 *self, void *p1, f32 a, f32 b) {
    AV1_WR_PTR32(self, 0x1b0, p1);
    if (p1 == NULL) {
        AV1_WR_S32(self, 0x1b0, av1_s73wh_c_00335168());
    }
    AV1_TV1F(self, 0x1a0, 0x3a8, a);
    AV1_TV1F(self, 0x1a0, 0x3b8, b);
}

/* 0x003450c0 (136 B) */
void av1_s73wh_003450c0(u8 *self, void *p1) {
    u8 *old;
    if (AV1_RD_S32(self, 0x1e0) == 1) {
        AV1_TV1(self, 0x1a0, 0x400, 3);
    }
    AV1_TV0(self, 0x1a0, 0x350);
    old = AV1_RD_PTR(self, 0x1f8);
    if (old != NULL) {
        AV1_TV1(old, 0, 8, 3);
    }
    AV1_WR_PTR32(self, 0x1f8, p1);
}

/* 0x003453a8 (156 B) */
void av1_s73wh_003453a8(u8 *self) {
    if (AV1_RD_PTR(self, 0x1e8) != NULL) {
        s32 i;
        for (i = 0; i < AV1_RD_S32(self, 0x1ec); i++) {
            u8 *item = AV1_RD_PTR(AV1_RD_PTR(self, 0x1e8), i * 0x9c);
            if (item != NULL) {
                av1_s73wh_c_002b2da0(item);
            }
        }
        if (AV1_RD_PTR(self, 0x1e8) != NULL) {
            av1_s73wh_c_0021d348(AV1_RD_PTR(self, 0x1e8));
        }
        AV1_WR_PTR32(self, 0x1e8, NULL);
        AV1_WR_S32(self, 0x1ec, 0);
    }
}

/* 0x003456d0 (160 B) */
void av1_s73wh_003456d0(u8 *self, f32 a, f32 b, f32 c, f32 d) {
    (void)a;
    AV1_TV0(self, 0x1a0, 0x3a8);
    AV1_TV1F(self, 0x1a0, 0x3b8, b);
    AV1_TV1F(self, 0x1a0, 0x3d8, c);
    AV1_TV1F(self, 0x1a0, 0x3e8, d);
}

/* 0x00339328 (264 B) */
void av1_s73wh_00339328(u8 *self, void *key, void *tok) {
    av1_s73wh_c_00336fd8(self, key, tok);
    if (AV1_RD_PTR(self, 0x498) == key) {
        AV1_WR_U8(AV1_RD_PTR(self, 0x494), 0, (u8)av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4a0) == key) {
        AV1_WR_U8(AV1_RD_PTR(self, 0x49c), 0, (u8)av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4a8) == key) {
        AV1_WR_S16(AV1_RD_PTR(self, 0x4a4), 0, (s16)av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4b0) == key) {
        AV1_WR_S16(AV1_RD_PTR(self, 0x4ac), 0, (s16)av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4b8) == key) {
        AV1_WR_S32(AV1_RD_PTR(self, 0x4b4), 0, av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4c0) == key) {
        AV1_WR_S32(AV1_RD_PTR(self, 0x4bc), 0, av1_s73wh_c_003831b8(tok));
    }
    if (AV1_RD_PTR(self, 0x4c8) == key) {
        void *s = av1_s73wh_c_00383178(tok);
        u8 *dst = AV1_RD_PTR(self, 0x4c4);
        AV1_WR_F32(dst, 0, av1_s73wh_c_00214640(s));
    }
}

/* 0x00339b48 (224 B) */
void av1_s73wh_00339b48(u8 *self, void *a1) {
    u8 *p1;
    u8 *p2;
    AV1_WR_PTR32(self, 0x10, av1_s73wh_vt_00417598);
    p1 = AV1_OFF(self, 0x6840);
    p2 = AV1_OFF(self, 0x62c0);
    av1_s73wh_c_0033f4a0(AV1_OFF(self, 0x6dc0), 2);
    av1_s73wh_c_00343ab0(AV1_OFF(self, 0x6bb0), 2);
    av1_s73wh_c_0033f4a0(AV1_OFF(self, 0x6a00), 2);
    av1_s73wh_c_0033f4a0(p1, 2);
    av1_s73wh_c_00343ab0(AV1_OFF(self, 0x6630), 2);
    av1_s73wh_c_0033f4a0(AV1_OFF(self, 0x6480), 2);
    av1_s73wh_c_0033f4a0(p2, 2);
    av1_s73wh_c_0033f4a0(AV1_OFF(self, 0x6110), 2);
    av1_s73wh_c_00346140(AV1_OFF(self, 0x3170), 2);
    av1_s73wh_c_00346140(AV1_OFF(self, 0x1d0), 2);
    av1_s73wh_c_0033f4a0(AV1_OFF(self, 0x20), 2);
    av1_s73wh_c_003395c0(self, a1);
}

/* 0x0033a120 (192 B) */
void av1_s73wh_0033a120(u8 *self, s32 on) {
    av1_s73wh_c_00340fc8(AV1_OFF(self, 0x3170), 0);
    if (on != 0) {
        f32 v = -3.0f;
        av1_s73wh_c_00334b58(AV1_OFF(AV1_RD_PTR(self, 0x32e0), 0x214), 1);
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(self, 0x32e0), 0x214), 0.0f, v);
        av1_s73wh_c_00334838(AV1_OFF(AV1_RD_PTR(self, 0x32e0), 0x214), 2.0f, v);
        av1_s73wh_c_00334838(AV1_OFF(AV1_RD_PTR(self, 0x32e0), 0x214), 4.0f, v);
        av1_s73wh_c_00334bb8(AV1_OFF(AV1_RD_PTR(self, 0x32e0), 0x214), 1);
    } else {
        av1_s73wh_c_0033f238(AV1_RD_PTR(self, 0x32e0));
    }
}

/* 0x0033d358 (220 B) */
void av1_s73wh_0033d358(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0xb2c8);
    if (p != NULL) {
        f32 zero = 0.0f;
        f32 one = 1.0f;
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(p, 0x190), 0xf4), zero, AV1_RD_F32(p, 0x54));
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(p, 0x190), 0xf4), zero, one);
        av1_s73wh_c_00334b78(AV1_OFF(AV1_RD_PTR(p, 0x190), 0xf4), 1);
        av1_s73wh_c_00334bb8(AV1_OFF(AV1_RD_PTR(p, 0x190), 0xf4), 0);
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(p, 0x190), 0x124), zero, AV1_RD_F32(p, 0x58));
        av1_s73wh_c_00334750(AV1_OFF(AV1_RD_PTR(p, 0x190), 0x124), zero, one);
        av1_s73wh_c_00334b78(AV1_OFF(AV1_RD_PTR(p, 0x190), 0x124), 1);
        av1_s73wh_c_00334bb8(AV1_OFF(AV1_RD_PTR(p, 0x190), 0x124), 0);
    }
}
