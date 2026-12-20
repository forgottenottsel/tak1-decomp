#include "ps2_types.h"

#if defined(__mips__)
#define AV1_S73_FN2VP(f) ((void *)(f))
#define AV1_S73_I2VP(x)  ((void *)(x))
#else
#include <stdint.h>
#define AV1_S73_FN2VP(f) ((void *)(uintptr_t)(f))
#define AV1_S73_I2VP(x)  ((void *)(intptr_t)(x))
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 World / Stage / Mover (-G0 -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s73wh_u128 __attribute__((mode(TI)));
static __inline__ f32 av1_s73wh_sqrtf(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static __inline__ f32 av1_s73wh_fabsf(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }
typedef struct { f32 x; f32 y; f32 z; } Av1S73whVec3;
typedef struct { u32 w0; u32 w1; u32 w2; u32 w3; } Av1S73whRect;
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_COFF(b, o)        ((const u8 *)(b) + (o))
#define AV1_INVALID_PTR       ((u8 *)-1)
#define AV1_U8_OUT(name)      u8 name
#define AV1_CPY12(d, s)       (*(Av1S73whVec3 *)(d) = *(const Av1S73whVec3 *)(s))
#define AV1_CPY16(d, s)       (*(Av1S73whRect *)(d) = *(const Av1S73whRect *)(s))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s73wh_u128;
typedef struct { f32 x; f32 y; f32 z; } Av1S73whVec3;
typedef struct { u32 w0; u32 w1; u32 w2; u32 w3; } Av1S73whRect;
static inline f32 av1_s73wh_sqrtf(f32 a) { return (a >= 0.0f) ? sqrtf(a) : 0.0f; }
static __attribute__((unused)) inline f32 av1_s73wh_fabsf(f32 a) { return fabsf(a); }
extern void av1_s73wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s73wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s73wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s73wh_wg0_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline const u8 *av1_s73wh_wg0_coff(const void *b, s32 o) { return (b != NULL) ? ((const u8 *)b + o) : NULL; }
static inline void av1_s73wh_wg0_cpy12(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, 12U); } }
static inline void av1_s73wh_wg0_cpy16(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, 16U); } }
static inline u8 av1_s73wh_wg0_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s8 av1_s73wh_wg0_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s73wh_wg0_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u16 av1_s73wh_wg0_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s73wh_wg0_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s73wh_wg0_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s73wh_wg0_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s73wh_wg0_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wg0_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wg0_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wg0_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wg0_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73wh_wg0_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s73wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s73wh_cptr_read((b), (o))
#define AV1_RD_U8(b, o)       av1_s73wh_wg0_rd_u8((b), (o))
#define AV1_RD_S8(b, o)       av1_s73wh_wg0_rd_s8((b), (o))
#define AV1_RD_S16(b, o)      av1_s73wh_wg0_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s73wh_wg0_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s73wh_wg0_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s73wh_wg0_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s73wh_wg0_rd_f32((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s73wh_wg0_wr_u8((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s73wh_wg0_wr_u16((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s73wh_wg0_wr_s16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s73wh_wg0_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s73wh_wg0_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s73wh_wg0_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s73wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s73wh_wg0_off((b), (o))
#define AV1_COFF(b, o)        av1_s73wh_wg0_coff((b), (o))
#define AV1_INVALID_PTR       ((u8 *)(uintptr_t)-1)
#define AV1_U8_OUT(name)      u8 name = 0U
#define AV1_CPY12(d, s)       av1_s73wh_wg0_cpy12((d), (s))
#define AV1_CPY16(d, s)       av1_s73wh_wg0_cpy16((d), (s))
#endif

typedef void (*Av1S73whWg0VtV0)(void *self);
typedef void (*Av1S73whWg0VtV1)(void *self, s32 a1);
typedef void (*Av1S73whWg0VtV1P)(void *self, void *p1);
typedef void (*Av1S73whWg0VtV2P)(void *self, void *p1, void *p2);
typedef void (*Av1S73whWg0VtF1)(void *self, f32 a1);
typedef f32 (*Av1S73whWg0VtFF1)(void *self, f32 a1);
typedef u8 (*Av1S73whWg0VtU80)(void *self);
typedef s32 (*Av1S73whWg0VtI0)(void *self);
typedef s32 (*Av1S73whWg0VtI1)(void *self, s32 a1);
typedef s32 (*Av1S73whWg0VtI1P)(void *self, void *p1);
typedef s32 (*Av1S73whWg0VtI2P)(void *self, void *p1, void *p2);
typedef f32 (*Av1S73whWg0VtF0)(void *self);
typedef u8 *(*Av1S73whWg0VtP1)(void *self, s32 a1);

#if !defined(__mips__)
static void av1_s73wh_wg0_noop_v0(void *self) { (void)self; }
static void av1_s73wh_wg0_noop_v1(void *self, s32 a1) { (void)self; (void)a1; }
static void av1_s73wh_wg0_noop_v1p(void *self, void *p1) { (void)self; (void)p1; }
static void av1_s73wh_wg0_noop_v2p(void *self, void *p1, void *p2) { (void)self; (void)p1; (void)p2; }
static void av1_s73wh_wg0_noop_f1(void *self, f32 a1) { (void)self; (void)a1; }
static f32 av1_s73wh_wg0_noop_ff1(void *self, f32 a1) { (void)self; (void)a1; return 0.0f; }
static u8 av1_s73wh_wg0_noop_u80(void *self) { (void)self; return 0U; }
static s32 av1_s73wh_wg0_noop_i0(void *self) { (void)self; return 0; }
static s32 av1_s73wh_wg0_noop_i1(void *self, s32 a1) { (void)self; (void)a1; return 0; }
static s32 av1_s73wh_wg0_noop_i1p(void *self, void *p1) { (void)self; (void)p1; return 0; }
static s32 av1_s73wh_wg0_noop_i2p(void *self, void *p1, void *p2) { (void)self; (void)p1; (void)p2; return 0; }
static f32 av1_s73wh_wg0_noop_f0(void *self) { (void)self; return 0.0f; }
static u8 *av1_s73wh_wg0_noop_p1(void *self, s32 a1) { (void)self; (void)a1; return NULL; }
static inline Av1S73whWg0VtV0 av1_s73wh_wg0_rdfn_v0(const void *vt, s32 o) { Av1S73whWg0VtV0 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_v0; }
static inline Av1S73whWg0VtV1 av1_s73wh_wg0_rdfn_v1(const void *vt, s32 o) { Av1S73whWg0VtV1 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_v1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_v1; }
static inline Av1S73whWg0VtV1P av1_s73wh_wg0_rdfn_v1p(const void *vt, s32 o) { Av1S73whWg0VtV1P fn; if (vt == NULL) { return av1_s73wh_wg0_noop_v1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_v1p; }
static __attribute__((unused)) inline Av1S73whWg0VtV2P av1_s73wh_wg0_rdfn_v2p(const void *vt, s32 o) { Av1S73whWg0VtV2P fn; if (vt == NULL) { return av1_s73wh_wg0_noop_v2p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_v2p; }
static inline Av1S73whWg0VtF1 av1_s73wh_wg0_rdfn_f1(const void *vt, s32 o) { Av1S73whWg0VtF1 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_f1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_f1; }
static __attribute__((unused)) inline Av1S73whWg0VtFF1 av1_s73wh_wg0_rdfn_ff1(const void *vt, s32 o) { Av1S73whWg0VtFF1 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_ff1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_ff1; }
static inline Av1S73whWg0VtU80 av1_s73wh_wg0_rdfn_u80(const void *vt, s32 o) { Av1S73whWg0VtU80 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_u80; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_u80; }
static __attribute__((unused)) inline Av1S73whWg0VtI0 av1_s73wh_wg0_rdfn_i0(const void *vt, s32 o) { Av1S73whWg0VtI0 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_i0; }
static inline Av1S73whWg0VtI1 av1_s73wh_wg0_rdfn_i1(const void *vt, s32 o) { Av1S73whWg0VtI1 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_i1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_i1; }
static __attribute__((unused)) inline Av1S73whWg0VtI1P av1_s73wh_wg0_rdfn_i1p(const void *vt, s32 o) { Av1S73whWg0VtI1P fn; if (vt == NULL) { return av1_s73wh_wg0_noop_i1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_i1p; }
static __attribute__((unused)) inline Av1S73whWg0VtI2P av1_s73wh_wg0_rdfn_i2p(const void *vt, s32 o) { Av1S73whWg0VtI2P fn; if (vt == NULL) { return av1_s73wh_wg0_noop_i2p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_i2p; }
static inline Av1S73whWg0VtF0 av1_s73wh_wg0_rdfn_f0(const void *vt, s32 o) { Av1S73whWg0VtF0 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_f0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_f0; }
static __attribute__((unused)) inline Av1S73whWg0VtP1 av1_s73wh_wg0_rdfn_p1(const void *vt, s32 o) { Av1S73whWg0VtP1 fn; if (vt == NULL) { return av1_s73wh_wg0_noop_p1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_wg0_noop_p1; }
#define AV1_VCALL_V0(vt, o)   (av1_s73wh_wg0_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)   (av1_s73wh_wg0_rdfn_v1((vt), (o)))
#define AV1_VCALL_V1P(vt, o)  (av1_s73wh_wg0_rdfn_v1p((vt), (o)))
#define AV1_VCALL_V2P(vt, o)  (av1_s73wh_wg0_rdfn_v2p((vt), (o)))
#define AV1_VCALL_F1(vt, o)   (av1_s73wh_wg0_rdfn_f1((vt), (o)))
#define AV1_VCALL_FF1(vt, o)  (av1_s73wh_wg0_rdfn_ff1((vt), (o)))
#define AV1_VCALL_U80(vt, o)  (av1_s73wh_wg0_rdfn_u80((vt), (o)))
#define AV1_VCALL_I0(vt, o)   (av1_s73wh_wg0_rdfn_i0((vt), (o)))
#define AV1_VCALL_I1(vt, o)   (av1_s73wh_wg0_rdfn_i1((vt), (o)))
#define AV1_VCALL_I1P(vt, o)  (av1_s73wh_wg0_rdfn_i1p((vt), (o)))
#define AV1_VCALL_I2P(vt, o)  (av1_s73wh_wg0_rdfn_i2p((vt), (o)))
#define AV1_VCALL_F0(vt, o)   (av1_s73wh_wg0_rdfn_f0((vt), (o)))
#define AV1_VCALL_P1(vt, o)   (av1_s73wh_wg0_rdfn_p1((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtV0)
#define AV1_VCALL_V1(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtV1)
#define AV1_VCALL_V1P(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtV1P)
#define AV1_VCALL_V2P(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtV2P)
#define AV1_VCALL_F1(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtF1)
#define AV1_VCALL_FF1(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtFF1)
#define AV1_VCALL_U80(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtU80)
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtI0)
#define AV1_VCALL_I1(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtI1)
#define AV1_VCALL_I1P(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtI1P)
#define AV1_VCALL_I2P(vt, o)  AV1_VCALL((vt), (o), Av1S73whWg0VtI2P)
#define AV1_VCALL_F0(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtF0)
#define AV1_VCALL_P1(vt, o)   AV1_VCALL((vt), (o), Av1S73whWg0VtP1)
#endif

#define AV1_TV0(obj, vo, so)      AV1_VCALL_V0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TV1(obj, vo, so, a1)  AV1_VCALL_V1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TV1P(obj, vo, so, p1) AV1_VCALL_V1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1))
#define AV1_TV2P(obj, vo, so, p1, p2) AV1_VCALL_V2P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1), (p2))
#define AV1_TF1(obj, vo, so, f1)  AV1_VCALL_F1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (f1))
#define AV1_TFF1(obj, vo, so, f1) AV1_VCALL_FF1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (f1))
#define AV1_TU80(obj, vo, so)     AV1_VCALL_U80(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI0(obj, vo, so)      AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI1(obj, vo, so, a1)  AV1_VCALL_I1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TI1P(obj, vo, so, p1) AV1_VCALL_I1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1))
#define AV1_TI2P(obj, vo, so, p1, p2) AV1_VCALL_I2P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1), (p2))
#define AV1_TF0(obj, vo, so)      AV1_VCALL_F0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TP1(obj, vo, so, a1)  AV1_VCALL_P1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))

extern const u8 av1_s73wh_vt_00411728[];
extern const u8 av1_s73wh_vt_004127d8[];
extern const u8 av1_s73wh_vt_00413398[];
extern const u8 av1_s73wh_vt_00413f88[];
extern const u8 av1_s73wh_vt_004140c0[];
extern const u8 av1_s73wh_vt_004140d8[];
extern const u8 av1_s73wh_vt_00414248[];
extern const u8 av1_s73wh_vt_004142d8[];
extern const u8 av1_s73wh_vt_00414358[];
extern const u8 av1_s73wh_vt_00414628[];
extern const u8 av1_s73wh_vt_004146a8[];
extern const u8 av1_s73wh_vt_004149e0[];
extern const u8 av1_s73wh_vt_00408da8[];
extern const u8 av1_s73wh_vt_00415838[];
extern const u8 av1_s73wh_vt_00415900[];
extern const u8 av1_s73wh_vt_00415920[];
extern const u8 av1_s73wh_vt_004159c8[];
extern f32 av1_s73wh_g_0042a2c8;
extern f32 av1_s73wh_g_0043f9bc;
extern u32 av1_s73wh_g_0042ad48;
extern u32 av1_s73wh_g_0042ad4c;
extern void *av1_s73wh_g_0042ad84;
extern void *av1_s73wh_g_0042a8fc;
extern u8 av1_s73wh_g_00412c50[];
extern u8 av1_s73wh_g_00414b50[];
extern u8 av1_s73wh_g_0042ae90[];
extern u8 av1_s73wh_g_0042ae98[];
extern u8 av1_s73wh_g_0042b198[];
extern u8 av1_s73wh_g_0042b1a8[];
extern u8 av1_s73wh_g_0042c830[];
extern u8 av1_s73wh_g_0042cdf0[];
extern u8 av1_s73wh_g_00444350[];
extern u8 av1_s73wh_g_00446140[];

extern s32 av1_s73wh_c_002893c0(void *p, s32 a1, s32 a2);
extern void *av1_s73wh_c_0028c110(void *p, s32 a1, s32 a2);
extern void *av1_s73wh_c_0028d5c0(s32 a0, void *a1, void *a2, s32 a3);
extern s32 av1_s73wh_c_0029d110(void *p);
extern void av1_s73wh_c_002a2f48(void *p, void *sub, f32 a, f32 b, f32 c, f32 d, s32 i0, s32 i1, s32 i2, s32 i3, s32 i4, s32 i5, s32 i6);
extern void av1_s73wh_c_002aeb28(void *p, s32 a1);
extern void *av1_s73wh_c_002b8128(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 *av1_s73wh_c_002be150(void *self, void *ctx, u8 *out_flag);
extern s32 av1_s73wh_c_002be678(void *self, void *ctx, void *p2);
extern s32 av1_s73wh_c_002c4f20(void *g, void *p, s32 a2);
extern f32 av1_s73wh_c_002c5f90(void *g, f32 a, f32 b);
extern f32 av1_s73wh_c_002d1ac8(void *p, f32 f);
extern f32 av1_s73wh_c_002d27d0(void *p);
extern void *av1_s73wh_c_002d2be0(void *p);
extern s32 av1_s73wh_c_002d2fc8(void *a0, void *a1, s32 a2);
extern f32 av1_s73wh_c_002d4e88(void *p, f32 f);
extern void av1_s73wh_c_002deb70(void *p, void *a1, f32 f);
extern void av1_s73wh_c_002deb90(void *p, void *a1, f32 f);
extern s32 av1_s73wh_c_002eeab8(void *p);
extern s32 av1_s73wh_c_002ef418(void *p, void *a1);
extern s32 av1_s73wh_c_002fed30(void *p);
extern void av1_s73wh_c_003050f0(void *p, void *a1);
extern s32 av1_s73wh_c_003118b0(void *p, f32 a, f32 b);
extern s32 av1_s73wh_c_00311910(void *p, f32 a, f32 b);
extern s32 av1_s73wh_c_00312278(void *p, f32 a, f32 b);
extern s32 av1_s73wh_c_00313090(void *p, void *a1, f32 a, f32 b);
extern s32 av1_s73wh_c_00317d80(void *p, f32 a, f32 b);
extern f32 av1_s73wh_c_00319e20(void *p, f32 a, f32 b, f32 c);
extern f32 av1_s73wh_c_0031af28(void *p, void *a1, f32 a, f32 b);
extern void av1_s73wh_c_0031d428(void *p);
extern s32 av1_s73wh_c_00320a70(void *p);
extern void av1_s73wh_c_00321740(void *p);
extern void av1_s73wh_c_00324b80(void *p, void *g);
extern void av1_s73wh_c_0032a688(void *p, f32 f);
extern void av1_s73wh_c_0032bad0(void *p, void *a1);
extern void av1_s73wh_c_0032d418(void *p);
extern void av1_s73wh_c_0032d7c8(void *p);
extern f32 av1_s73wh_c_0037d440(f32 a, f32 b);
extern void av1_s73wh_c_003821d0(void *dst, const void *fmt, ...);

extern void *av1_s73wh_c_002174f0(void *a0, void *a1);
extern void *av1_s73wh_c_0021a658(void *p);
extern void *av1_s73wh_c_0021ca78(s32 sz, s32 align, s32 flags);
extern void *av1_s73wh_c_0021d158(s32 sz);
extern void *av1_s73wh_c_0021d208(s32 sz);
extern void av1_s73wh_c_0021d2b8(void *p);
extern void av1_s73wh_c_0021d348(void *p);
extern void av1_s73wh_c_00220980(s32 id);
extern void av1_s73wh_c_00220ae0(s32 id);
extern void av1_s73wh_c_0023e918(void *a0, void *a1, void *a2, s32 a3);
extern void *av1_s73wh_c_00288550(void);
extern void *av1_s73wh_c_002a0288(void);
extern void av1_s73wh_c_002b8758(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s73wh_c_002b88a8(void *a0, s32 a1, s32 a2);
extern void *av1_s73wh_c_002be098_p(void *self, void *ctx);
extern s32 av1_s73wh_c_002be098_i(void *self, void *ctx);
extern f32 av1_s73wh_c_002be0f8(void *self, void *ctx);
extern void av1_s73wh_c_002bdf98(void *self, void *ctx, s32 v);
extern void av1_s73wh_c_002bdfe0(void *self, void *ctx, f32 v);
extern void av1_s73wh_c_002c0568(void *p, void *out);
extern s32 av1_s73wh_c_002c0900(void *p, void *ctx, const char *s);
extern void av1_s73wh_c_002c26f0(void *a0, void *a1, void *a2, s32 a3, void *a4, void *a5, void *a6);
extern void av1_s73wh_c_002c2860(void *a0, void *a1, s32 a2);
extern void av1_s73wh_c_002c6620(void *p);
extern s32 av1_s73wh_c_002d1fc0(void *a0, void *a1, void *out);
extern void av1_s73wh_c_002d2278(void *a0, void *a1, void *a2, void *a3, void *a4);
extern s32 av1_s73wh_c_002d29e0(void *a0, void *a1);
extern s32 av1_s73wh_c_002d5018(void *a0, f32 f);
extern void av1_s73wh_c_002d64d8(void *p);
extern s32 av1_s73wh_c_002d9cc8(void *a0, void *a1, void *a2, void *out);
extern s32 av1_s73wh_c_002d9dc8(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s73wh_c_002d9f78(void *a0, void *a1, void *a2);
extern void *av1_s73wh_c_002da138(void *a0, s32 a1, s32 a2);
extern s32 av1_s73wh_c_002dae10(void *p);
extern void av1_s73wh_c_002db828(void);
extern s32 av1_s73wh_c_002dc148(void *p);
extern void av1_s73wh_c_002dc1e8(void *p);
extern s32 av1_s73wh_c_002dcd88(void *p, const char *s, u8 *out);
extern u8 *av1_s73wh_c_002dcdb8(void *p, u8 idx);
extern void av1_s73wh_c_002dd3f0(void *p, s32 m);
extern void av1_s73wh_c_002dd7f8(void *p);
extern void av1_s73wh_c_002de940(void *p, void *a1, void *a2);
extern void av1_s73wh_c_002de9a8(void *p);
extern void av1_s73wh_c_002dee40(void *p, void *a1);
extern s32 av1_s73wh_c_002dfb48(void *p, void *a1);
extern void av1_s73wh_c_002dfc00(void *p);
extern void av1_s73wh_c_002dffe0(void *p);
extern void av1_s73wh_c_002e56b0(void *p, void *a1);
extern void av1_s73wh_c_002e64f8(void *p, void *a1);
extern void av1_s73wh_c_002e77c8(void *p, s32 a1);
extern void av1_s73wh_c_002e8578(void *p, f32 f, s32 v);
extern void av1_s73wh_c_002e85d0(void *p, f32 f);
extern void av1_s73wh_c_002e8de8(void *p, void *a1);
extern void av1_s73wh_c_002e9bb8(void *p);
extern s32 av1_s73wh_c_002eea88(void *p, s32 a1);
extern s32 av1_s73wh_c_002ef470(void *p, void *sub, s32 a2);
extern void av1_s73wh_c_002eff58(void *p);
extern void av1_s73wh_c_002eff90(void *p);
extern void *av1_s73wh_c_002fd680(void *p);
extern void av1_s73wh_c_002fdde8(void *p);
extern void av1_s73wh_c_002fece0(void *p);
extern s32 av1_s73wh_c_0030baa0(void *p, void *a, void *b);
extern s32 av1_s73wh_c_0030b9d0(void *p);
extern void av1_s73wh_c_0030bee8(void *p);
extern void av1_s73wh_c_0030bf08(void *p, s32 a1, s32 a2);
extern void *av1_s73wh_c_0031eaf0(void *p, void *a1);
extern void av1_s73wh_c_0032ee80(void *p);
extern void av1_s73wh_c_003643c0(void *p, s32 a);
extern void av1_s73wh_c_0036ce00(void *p);
extern void av1_s73wh_c_00380e38(void *dst, s32 val, s32 len);
extern void av1_s73wh_c_0038131c(void *dst, const char *src);
extern s32 av1_s73wh_c_00381438(const char *s);
extern s32 av1_s73wh_c_00385298(const char *a, const char *b);
extern s32 av1_s73wh_c_0038ff48(void *a0, s32 a1, s32 a2);

/* 0x002f1568..0x0032efd0 additions */
extern const u8 av1_s73wh_vt_00413f68[];
extern const u8 av1_s73wh_vt_00415040[];
extern const u8 av1_s73wh_vt_004151c0[];
extern const u8 av1_s73wh_vt_004151e0[];
extern const u8 av1_s73wh_vt_00415288[];
extern const u8 av1_s73wh_vt_00415450[];
extern void *av1_s73wh_g_00429030;
extern u8 av1_s73wh_g_0042c840[];
extern u8 av1_s73wh_g_0042cf10[];
extern const char av1_s73wh_str_0042af30[];
extern const char av1_s73wh_str_0042af38[];
extern const char av1_s73wh_str_0042af40[];
extern const char av1_s73wh_str_0042af50[];
extern const char av1_s73wh_str_0042af60[];
extern const char av1_s73wh_str_0042b758[];
extern const char av1_s73wh_str_0042b768[];
extern void *av1_s73wh_c_00252ed8(void *p);
extern void *av1_s73wh_c_00254738(void *p);
extern void *av1_s73wh_c_00267c70(void *mgr, s32 a1, void *a2, void *a3, void *a4, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, s32 a9, s32 a10);
extern void av1_s73wh_c_00267df8(void *mgr, void *h, f32 f0);
extern u8 *av1_s73wh_c_0028e648(void);
extern void *av1_s73wh_c_002b8128_p(void *a0, void *a1, void *a2, s32 a3, s32 a4);
extern void av1_s73wh_c_002be3e0(void *a0, s32 a1, void *a2, f32 f0);
extern f32 av1_s73wh_c_002be570(void *a0, s32 a1, void *a2);
extern void av1_s73wh_c_002dd0b8(void *p, s32 a1, s32 a2);
extern void av1_s73wh_c_002ded58(void *p, void *owner);
extern void av1_s73wh_c_002df488(void *node, s32 a1, void *a2);
extern void av1_s73wh_c_002df550(void *node);
extern void av1_s73wh_c_002e51b0(void *p);
extern void av1_s73wh_c_002e7788(void *p);
extern void av1_s73wh_c_002e9c68(void *p, void *sub, s32 a2);
extern void av1_s73wh_c_002f7840(void *p, void *sub);
extern s32 av1_s73wh_c_002fec78(void *p, void *name, void *ctx);
extern void av1_s73wh_c_0030ba38(void *g, void *a1, void *a2);
extern void av1_s73wh_c_0030ba40(void *g);
extern void *av1_s73wh_c_0030baa0_p(void *p, const void *a, const void *b);
extern void av1_s73wh_c_0030ba48(void *g, const void *s);
extern void av1_s73wh_c_00323db8(void *p);
extern void av1_s73wh_c_0032b900(void *p);
extern f32 av1_s73wh_c_0037cdc8(f32 y, f32 x);
extern void av1_s73wh_c_00380ef8(void *dst, const void *src);

/* World Batch 4 additions */
extern u8 av1_s73wh_g_004442a8[];
extern const char av1_s73wh_str_0042aa08[];
extern const char av1_s73wh_str_0042aa18[];
extern const char av1_s73wh_str_0042aa28[];
extern const char av1_s73wh_str_0042aa38[];
extern const char av1_s73wh_str_0042aa40[];
extern const char av1_s73wh_str_0042aa48[];
extern const char av1_s73wh_str_0042aa58[];
extern void av1_s73wh_c_002c1858(void *p, f32 f);
extern void *av1_s73wh_c_002c2328(s32 a0, void *a1);
extern void av1_s73wh_c_002c3920_i(void *g, u32 a1, s32 a2, void *a3, void *a4);
extern void av1_s73wh_c_002c3920_p(void *g, u32 a1, void *a2, void *a3, void *a4);
extern void *av1_s73wh_c_002c4f20_p(void *g, void *p, s32 a2);
extern void *av1_s73wh_c_002d3200(void *p, void *a1, u32 mask, s32 a3);
extern void av1_s73wh_c_002daae8(void *p);
extern void *av1_s73wh_c_002db498(void *p);
extern s32 av1_s73wh_c_002dc598(void *p);
extern void av1_s73wh_c_002dd390_0(void *p);
extern void av1_s73wh_c_002df488_p(void *node, void *a1, void *a2);
extern void av1_s73wh_c_002e5b70(void *self, void *node);

void av1_s73wh_002dc8b8(u8 *self, f32 dt);
void av1_s73wh_002dd718(u8 *self, const u8 *v);
u8 *av1_s73wh_002df390(u8 *self, u8 *owner, u8 *slot);
void av1_s73wh_002e5150(u8 *self);
void av1_s73wh_002e5b18(u8 *self, u8 *node);
s32 av1_s73wh_0031d358(u8 *self);

/* 0x002d1bf8 (60 B) */
f32 av1_s73wh_002d1bf8(f32 a, f32 b, f32 c) {
    f32 d = b - a;
    if (d <= 0.0f) {
        return 0.0f;
    }
    {
        f32 neg_c = -c;
        return av1_s73wh_sqrtf((neg_c + neg_c) * d);
    }
}

/* 0x002dae18 (60 B) */
u8 *av1_s73wh_002dae18(u8 *self) {
    s32 i;
    AV1_WR_S32(self, 4, 0);
    AV1_WR_PTR32(self, 0, av1_s73wh_vt_00413398);
    for (i = 1; i >= 0; i--) {
        AV1_WR_S32(self, 8 + i * 4, 0);
    }
    return self;
}

/* 0x002db940 (124 B) */
void av1_s73wh_002db940(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_WR_U8(p, 0x19c, 0U);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
    p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_TV0(p, 0x40, 0x38);
        p = AV1_RD_PTR(p, 0x190);
    }
}

/* 0x002dbba0 (108 B) */
void av1_s73wh_002dbba0(u8 *self, s32 a1) {
    AV1_WR_PTR32(self, 0x40, av1_s73wh_vt_00414248);
    if (AV1_RD_PTR(self, 0) == NULL) {
        u8 *next = AV1_RD_PTR(self, 0x190);
        if (next != NULL) {
            AV1_TV1(next, 0x40, 8, 3);
        }
    }
    av1_s73wh_c_002e77c8(self, a1);
}

/* 0x002dc160 (124 B) */
void av1_s73wh_002dc160(u8 *self, u8 *arg) {
    if (AV1_RD_U8(self, 0x19c) == 0U) {
        av1_s73wh_c_00220980(0x1e);
        if ((AV1_RD_U32(arg, 8) & 0x8000U) != 0U) {
            AV1_TV0(self, 0x40, 0x38);
            AV1_WR_U16(arg, 2, 0U);
        } else {
            av1_s73wh_c_002e8578(self, AV1_RD_F32(self, 0x194), AV1_RD_S32(self, 0x198));
        }
        av1_s73wh_c_00220ae0(0x1e);
    }
}

/* 0x002dc8b8 (76 B) */
void av1_s73wh_002dc8b8(u8 *self, f32 dt) {
    if (dt > 0.0f) {
        AV1_WR_F32(self, 0x168, dt);
        return;
    }
    AV1_WR_U8(self, 0xad, AV1_TU80(self, 0x30, 0x48));
}

/* 0x002df230 (80 B) */
void av1_s73wh_002df230(const u8 *self) {
    u8 *cur = AV1_RD_PTR(self, 0);
    while (cur != NULL) {
        u8 *obj = AV1_RD_PTR(cur, 0);
        AV1_TV0(obj, 0x30, 0x68);
        cur = AV1_RD_PTR(cur, 0x14);
    }
}

/* 0x002e8430 (76 B) */
s32 av1_s73wh_002e8430(u8 *self, u8 *node) {
    if (av1_s73wh_c_002dfb48(self, node) != 0) {
        AV1_WR_PTR32(node, 0x50, AV1_RD_PTR(self, 0x50));
        AV1_WR_PTR32(self, 0x50, node);
        return 1;
    }
    return 0;
}

/* 0x002ee940 (112 B) */
void av1_s73wh_002ee940(u8 *self, f32 dt) {
    AV1_TF1(self, 0x30, 0xc8, dt);
    AV1_TF1(self, 0x30, 0xd0, dt);
    AV1_TF1(self, 0x30, 0xd8, dt);
}

/* 0x002ee9e8 (108 B) */
void av1_s73wh_002ee9e8(u8 *self) {
    u8 *node;
    AV1_TV0(self, 0x30, 0x160);
    node = AV1_RD_PTR(self, 0x1dc);
    if (node != NULL) {
        u8 *left = AV1_RD_PTR(node, 0x24);
        u8 *right;
        if (left != NULL) {
            av1_s73wh_002ee9e8(left);
        }
        right = AV1_RD_PTR(AV1_RD_PTR(self, 0x1dc), 0x28);
        if (right != NULL) {
            av1_s73wh_002ee9e8(right);
        }
    }
}

/* 0x002f1938 (88 B) */
void av1_s73wh_002f1938(u8 *self, void *a1) {
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x14), a1);
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x2c), a1);
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x44), a1);
    av1_s73wh_c_002e56b0(AV1_OFF(self, 0x80), a1);
}

/* 0x002f1990 (76 B) */
void av1_s73wh_002f1990(u8 *self, void *a1) {
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x14), a1);
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x20), a1);
    av1_s73wh_c_002dee40(AV1_OFF(self, 0x38), a1);
}

/* 0x002ff788 (40 B) */
void av1_s73wh_002ff788(u8 *self) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_PTR32(c, 0x130, av1_s73wh_c_002a0288());
}

/* 0x002ff9a0 (72 B) */
void av1_s73wh_002ff9a0(void *self, void *ctx) {
    u8 *p = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    AV1_TV1(p, 0x30, 0x60, 1);
    av1_s73wh_c_002eff90(p);
}

/* 0x002ff9e8 (72 B) */
void av1_s73wh_002ff9e8(void *self, void *ctx) {
    u8 *p = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    AV1_TV1(p, 0x30, 0x60, 0);
    av1_s73wh_c_002eff58(p);
}

/* 0x00304b78 (64 B) */
void av1_s73wh_00304b78(u8 *self, void *ctx) {
    s32 v = av1_s73wh_c_002be098_i(self, ctx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_U8(c, 0x286, (u8)(v != 0));
    AV1_WR_U8(c, 0x285, 1U);
    av1_s73wh_c_0032ee80(c);
}

/* 0x00304d20 (68 B) */
void av1_s73wh_00304d20(void *self, void *ctx) {
    u8 *p = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    av1_s73wh_c_002fece0(AV1_RD_PTR(p, 0xa4));
    AV1_TV0(p, 0x30, 0x170);
}

/* 0x00305240 (48 B) */
void av1_s73wh_00305240(u8 *self, void *ctx) {
    s32 v = av1_s73wh_c_002be098_i(self, ctx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_S32(c, 0x264, v);
    av1_s73wh_c_0032ee80(c);
}

/* 0x00306798 (64 B) */
void av1_s73wh_00306798(u8 *self, void *ctx) {
    u8 *c = AV1_OFF(AV1_RD_PTR(self, 0xc8), 0x4a0);
    s32 b = (AV1_RD_U8(c, 0x75) != 0U || AV1_RD_U8(c, 0x74) != 0U) ? 1 : 0;
    av1_s73wh_c_002bdf98(self, ctx, b);
}

/* 0x00306878 (44 B) */
void av1_s73wh_00306878(u8 *self, void *ctx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_F32(c, 0x4c4, av1_s73wh_c_002be0f8(self, ctx));
}

/* 0x00307200 (48 B) */
void av1_s73wh_00307200(u8 *self, void *ctx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_U8(c, 0x566, (u8)(av1_s73wh_c_002be098_i(self, ctx) != 0));
}

/* 0x00308198 (52 B) */
void av1_s73wh_00308198(u8 *self, void *ctx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_U8(c, 0x565, (u8)(av1_s73wh_c_002be098_i(self, ctx) == 1));
}

/* 0x003086f0 (56 B) */
void av1_s73wh_003086f0(u8 *self, void *ctx) {
    s32 v = av1_s73wh_c_002be098_i(self, ctx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    AV1_WR_S32(c, 0x6a4, v);
    AV1_WR_U32(c, 0x690, AV1_RD_U32(c, 0x690) | 8U);
}

/* 0x00308868 (52 B) */
void av1_s73wh_00308868(u8 *self) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    av1_s73wh_c_002de940(AV1_OFF(c, 0xc4), c, av1_s73wh_c_00288550());
}

/* 0x0030a3c8 (68 B) */
void av1_s73wh_0030a3c8(u8 *self, void *ctx) {
    f32 v = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, av1_s73wh_sqrtf(v));
}

/* 0x0030aab0 (68 B) */
void av1_s73wh_0030aab0(u8 *self, void *ctx) {
    f32 v = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, av1_s73wh_sqrtf(v));
}

/* 0x0030b9a0 (44 B) */
s32 av1_s73wh_0030b9a0(u8 *self) {
    if (AV1_RD_PTR(self, 0) != NULL) {
        return av1_s73wh_c_0030b9d0(self);
    }
    return 0;
}

/* 0x0030bb68 (52 B) */
s32 av1_s73wh_0030bb68(u8 *self) {
    if (AV1_RD_PTR(self, 0) != NULL) {
        return av1_s73wh_c_0030baa0(self, av1_s73wh_g_0042b198, av1_s73wh_g_0042b198);
    }
    return 0;
}

/* 0x0030e458 (68 B) */
void av1_s73wh_0030e458(u8 *self, s32 a1) {
    if (0.0f <= AV1_RD_F32(self, 0x588)) {
        av1_s73wh_c_0030bee8(self);
    } else {
        av1_s73wh_c_0030bf08(self, a1, 5);
    }
}

/* 0x0030f0e8 (68 B) */
void av1_s73wh_0030f0e8(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0x5e8);
    if (p != NULL) {
        AV1_WR_PTR32(p, 0x5e4, NULL);
        AV1_WR_PTR32(self, 0x5e8, NULL);
        av1_s73wh_c_002eea88(self, 0);
        AV1_WR_S32(self, 0x3dc, 0);
        AV1_WR_S32(self, 0x28, 0);
    }
}

/* 0x0031d358 (76 B) */
s32 av1_s73wh_0031d358(u8 *self) {
    if (AV1_RD_PTR(self, 0x5f0) == NULL) {
        AV1_WR_PTR32(self, 0x5f0, av1_s73wh_c_0031eaf0(av1_s73wh_c_0021d158(0x90), self));
    }
    return AV1_RD_PTR(self, 0x5f0) != NULL;
}

/* 0x0031d3a8 (52 B) */
f32 av1_s73wh_0031d3a8(void) {
    const u8 *p = (const u8 *)av1_s73wh_c_002fd680(av1_s73wh_g_00446140);
    if (p != NULL) {
        f32 f = AV1_RD_F32(p, 8);
        return f + f;
    }
    return 2.0f;
}

/* 0x002d2d28 (112 B) */
u8 *av1_s73wh_002d2d28(u8 *self, void *key) {
    u8 **arr = (u8 **)AV1_OFF(self, 8);
    s32 i = 0;
    do {
        u8 *cur = *arr;
        if (cur != NULL && av1_s73wh_c_002d29e0(key, AV1_RD_PTR(cur, 0)) == 0) {
            return *arr;
        }
        i++;
        arr++;
    } while (i < 0x20);
    return NULL;
}

/* 0x002d4640 (100 B) */
void av1_s73wh_002d4640(u8 *self, f32 f, s32 *out0, s32 *out1) {
    s32 idx = av1_s73wh_c_002d5018(self, f);
    *out0 = idx;
    if (idx < AV1_RD_S32(self, 0x18) - 1) {
        *out1 = idx + 1;
    } else {
        *out1 = idx;
    }
}

/* 0x002d8d20 (104 B) */
u8 *av1_s73wh_002d8d20(u8 *self, s32 n) {
    s32 sz = AV1_TI1(self, 8, 0x30, n + 0x10) << 10;
    u8 *p = (u8 *)av1_s73wh_c_0021ca78(sz, 0x40, 0);
    av1_s73wh_c_00380e38(p, 0, sz);
    return AV1_OFF(p, 0x10);
}

/* 0x002daeb0 (100 B) */
s32 av1_s73wh_002daeb0(u8 *self) {
    av1_s73wh_c_0036ce00(NULL);
    AV1_WR_PTR32(self, 8, av1_s73wh_c_002da138(av1_s73wh_c_0021d158(0x4494), 0, 0));
    AV1_WR_PTR32(self, 0xc, av1_s73wh_c_002da138(av1_s73wh_c_0021d158(0x4494), 1, 0));
    return 1;
}

/* 0x002db798 (144 B) */
void av1_s73wh_002db798(u8 *self, u8 *obj, s32 flag) {
    if (flag != 0) {
        if (AV1_RD_PTR(self, 4) != NULL && AV1_RD_PTR(self, 8) != NULL) {
            av1_s73wh_c_002c2860(AV1_RD_PTR(self, 4), AV1_OFF(self, 8), 0x14);
        }
        AV1_WR_PTR32(self, 4, AV1_RD_PTR(obj, 0x174));
        av1_s73wh_c_002c26f0(AV1_RD_PTR(self, 4), AV1_S73_FN2VP(av1_s73wh_c_002db828), self, 100, AV1_S73_I2VP(flag), NULL, AV1_OFF(self, 8));
    }
}

/* 0x002db848 (108 B) */
void av1_s73wh_002db848(u8 *self, u8 key, void *p2) {
    u8 *cur = AV1_RD_PTR(self, 0);
    while (cur != NULL) {
        if ((s32)key == av1_s73wh_c_002dc148(cur)) {
            av1_s73wh_002dc160(cur, (u8 *)p2);
            return;
        }
        cur = AV1_RD_PTR(cur, 0x190);
    }
}

/* 0x002dd718 (128 B) */
void av1_s73wh_002dd718(u8 *self, const u8 *v) {
    if (AV1_RD_F32(v, 0) != AV1_RD_F32(self, 0x114) ||
        AV1_RD_F32(v, 4) != AV1_RD_F32(self, 0x118) ||
        AV1_RD_F32(v, 8) != AV1_RD_F32(self, 0x11c)) {
        AV1_CPY12(AV1_OFF(self, 0x114), v);
        AV1_WR_S16(self, 0x110, 0x1f);
        av1_s73wh_c_002dd7f8(self);
    }
}

/* 0x002dd798 (92 B) */
u8 *av1_s73wh_002dd798(u8 *dst, const u8 *self) {
    const u8 *p = AV1_RD_CPTR(self, 0x130);
    Av1S73whVec3 v;
    v.x = AV1_RD_F32(p, 0) * AV1_RD_F32(self, 0x140);
    v.y = AV1_RD_F32(p, 4) * AV1_RD_F32(self, 0x144);
    v.z = AV1_RD_F32(p, 8) * AV1_RD_F32(self, 0x148);
    AV1_CPY12(dst, &v);
    return dst;
}

/* 0x002de8e8 (88 B) */
void av1_s73wh_002de8e8(u8 *self, s32 flags) {
    av1_s73wh_c_002de9a8(self);
    if (AV1_RD_PTR(self, 0xc) != NULL) {
        av1_s73wh_c_0021d2b8(AV1_RD_PTR(self, 0xc));
    }
    if ((flags & 1) != 0) {
        av1_s73wh_c_0021d2b8(self);
    }
}

/* 0x002df0b0 (92 B) */
void av1_s73wh_002df0b0(const u8 *self) {
    u8 *cur = AV1_RD_PTR(self, 0);
    while (cur != NULL) {
        u8 *obj = AV1_RD_PTR(cur, 0);
        if (AV1_RD_U8(obj, 0xb4) != 0U) {
            AV1_TV0(obj, 0x30, 0x78);
        }
        cur = AV1_RD_PTR(cur, 0x14);
    }
}

/* 0x002df1d0 (92 B) */
void av1_s73wh_002df1d0(const u8 *self) {
    u8 *cur = AV1_RD_PTR(self, 0);
    while (cur != NULL) {
        u8 *obj = AV1_RD_PTR(cur, 0);
        if (AV1_RD_U8(obj, 0xb4) != 0U) {
            AV1_TV0(obj, 0x30, 0x88);
        }
        cur = AV1_RD_PTR(cur, 0x14);
    }
}

/* 0x002df390 (84 B) */
u8 *av1_s73wh_002df390(u8 *self, u8 *owner, u8 *slot) {
    u8 *head;
    u8 *shead;
    AV1_WR_PTR32(self, 0, owner);
    AV1_WR_S32(self, 4, 0);
    AV1_WR_PTR32(self, 0x18, av1_s73wh_vt_00414358);
    head = AV1_RD_PTR(owner, 0xa8);
    AV1_WR_PTR32(self, 8, head);
    if (head != NULL) {
        AV1_WR_PTR32(head, 4, self);
    }
    AV1_WR_PTR32(AV1_RD_PTR(self, 0), 0xa8, self);
    AV1_WR_PTR32(self, 0xc, slot);
    AV1_WR_S32(self, 0x10, 0);
    shead = AV1_RD_PTR(slot, 0);
    AV1_WR_PTR32(self, 0x14, shead);
    if (shead != NULL) {
        AV1_WR_PTR32(shead, 0x10, self);
    }
    AV1_WR_PTR32(AV1_RD_PTR(self, 0xc), 0, self);
    return self;
}

/* 0x002df600 (144 B) */
void av1_s73wh_002df600(u8 *self, s32 flags) {
    u8 *p0;
    AV1_WR_PTR32(self, 0x40, av1_s73wh_vt_004142d8);
    if (AV1_RD_PTR(self, 0xc) != NULL) {
        av1_s73wh_c_0021d348(AV1_RD_PTR(self, 0xc));
    }
    if (AV1_RD_PTR(self, 4) != NULL) {
        av1_s73wh_c_0021d348(AV1_RD_PTR(self, 4));
    }
    p0 = AV1_RD_PTR(self, 0);
    if (p0 != NULL) {
        AV1_TV1(p0, 0x40, 8, 3);
    }
    if ((flags & 1) != 0) {
        av1_s73wh_c_0021d2b8(self);
    }
}

/* 0x002df748 (128 B) */
s32 av1_s73wh_002df748(u8 *self, s32 n) {
    u8 *buf;
    s32 i;
    if (n < 2) {
        return 0;
    }
    AV1_WR_S32(self, 8, n);
    buf = (u8 *)av1_s73wh_c_0021d208(n << 6);
    i = n - 1;
    if (n != 0) {
        do {
            i--;
        } while (i != -1);
    }
    AV1_WR_PTR32(self, 0xc, buf);
    return buf != NULL;
}

/* 0x002e4e50 (120 B) */
u8 *av1_s73wh_002e4e50(u8 *self, u8 *owner, u8 *slot) {
    av1_s73wh_002df390(self, owner, slot);
    AV1_WR_S32(self, 0x48, 0);
    AV1_WR_S32(self, 0x44, 0);
    AV1_WR_PTR32(self, 0x18, av1_s73wh_vt_004140c0);
    AV1_WR_S32(self, 0x40, 0);
    AV1_WR_S32(self, 0x4c, 0);
    AV1_WR_S32(self, 0x50, 0);
    AV1_WR_S32(self, 0x1c, 0);
    AV1_WR_S32(self, 0x20, 0);
    AV1_WR_S32(self, 0x24, 0);
    AV1_WR_S32(self, 0x28, 0);
    AV1_CPY16(AV1_OFF(self, 0x54), AV1_OFF(self, 0x1c));
    return self;
}

/* 0x002e5150 (92 B) */
void av1_s73wh_002e5150(u8 *self) {
    s32 prev = AV1_RD_S32(self, 0x54);
    s32 cur = AV1_RD_S32(self, 0x1c);
    AV1_CPY16(AV1_OFF(self, 0x1c), AV1_OFF(self, 0x54));
    if (prev != cur) {
        AV1_TV0(AV1_RD_PTR(self, 0), 0x30, 0x130);
    }
}

/* 0x002e5b18 (84 B) */
void av1_s73wh_002e5b18(u8 *self, u8 *node) {
    u8 *sub = AV1_RD_PTR(node, 0x1dc);
    u8 *left = AV1_RD_PTR(sub, 0x5c);
    AV1_WR_S32(sub, 0x3c, 0);
    if (left != NULL) {
        av1_s73wh_002e5b18(self, left);
    }
    if (AV1_RD_PTR(sub, 0x60) != NULL) {
        av1_s73wh_002e5b18(self, AV1_RD_PTR(sub, 0x60));
    }
}

/* 0x002e65a8 (88 B) */
void av1_s73wh_002e65a8(u8 *self) {
    u8 *cur = AV1_RD_PTR(self, 0x3c);
    while (cur != NULL) {
        u8 *next = AV1_RD_PTR(cur, 0x10);
        av1_s73wh_c_002e64f8(self, cur);
        cur = next;
    }
}

/* 0x002fb280 (104 B) */
void av1_s73wh_002fb280(void *unused, f32 x, f32 *out_sin, f32 *out_cos) {
    f32 x2 = x * x;
    f32 s = ((0.00833333f * x2 + -0.166667f) * x2 + 1.0f) * x;
    f32 c = (0.0416667f * x2 + -0.5f) * x2 + 1.0f;
    (void)unused;
    *out_sin = s;
    *out_cos = c;
}

/* 0x002fbaa8 (100 B) */
void av1_s73wh_002fbaa8(u8 *self, s32 flags) {
    AV1_WR_PTR32(self, 0, av1_s73wh_vt_004149e0);
    if (AV1_RD_PTR(self, 4) != NULL) {
        av1_s73wh_c_003643c0(AV1_RD_PTR(self, 4), 3);
    }
    AV1_WR_PTR32(self, 0, av1_s73wh_vt_00408da8);
    if ((flags & 1) != 0) {
        av1_s73wh_c_0021d2b8(self);
    }
}

/* 0x002fdf40 (116 B) */
void av1_s73wh_002fdf40(u8 *self) {
    if (AV1_RD_U8(self, 0x1c) != 0U) {
        AV1_TV0(self, 0, 0x60);
        return;
    }
    AV1_WR_U8(self, 0x1c, 1U);
    AV1_TV0(self, 0, 0x60);
    AV1_TV0(self, 0, 0x68);
}

/* 0x002ff050 (124 B) */
void av1_s73wh_002ff050(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p = av1_s73wh_c_002be150(self, ctx, &flag);
    av1_s73wh_c_002bdf98(self, ctx, av1_s73wh_c_002be678(self, ctx, p));
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x002ff7b0 (96 B) */
void av1_s73wh_002ff7b0(u8 *self, void *ctx) {
    Av1S73whVec3 v;
    v.z = av1_s73wh_c_002be0f8(self, ctx);
    v.y = av1_s73wh_c_002be0f8(self, ctx);
    v.x = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_002dd718(AV1_RD_PTR(self, 0xc8), (const u8 *)&v);
}

/* 0x002ff8b0 (96 B) */
void av1_s73wh_002ff8b0(u8 *self, void *ctx) {
    s32 b = av1_s73wh_c_002be098_i(self, ctx) != 0;
    u8 *obj = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    AV1_TV1(obj, 0x30, 0x60, b);
}

/* 0x002ff910 (104 B) */
void av1_s73wh_002ff910(u8 *self, void *ctx) {
    s32 b = av1_s73wh_c_002be098_i(self, ctx) != 0;
    u8 *obj = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    u8 *sub = AV1_RD_PTR(obj, 0xa4);
    if (b != 0) {
        AV1_WR_U16(sub, 2, (u16)(AV1_RD_U16(sub, 2) & 0xff7fU));
    } else {
        AV1_WR_U16(sub, 2, (u16)(AV1_RD_U16(sub, 2) | 0x80U));
    }
}

/* 0x002ffa30 (88 B) */
void av1_s73wh_002ffa30(u8 *self, void *ctx) {
    s32 b = av1_s73wh_c_002be098_i(self, ctx) != 0;
    u8 *obj = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    av1_s73wh_c_002893c0(AV1_RD_PTR(obj, 0xa4), b, -1);
}

/* 0x00302720 (92 B) */
void av1_s73wh_00302720(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p = av1_s73wh_c_002be150(self, ctx, &flag);
    av1_s73wh_c_002ef418(AV1_RD_PTR(self, 0xc8), p);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x00304b08 (108 B) */
void av1_s73wh_00304b08(u8 *self, void *ctx) {
    s32 idx = av1_s73wh_c_002be098_i(self, ctx);
    u8 *other = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    s32 off = idx * 0x14;
    u8 *dst = AV1_OFF(AV1_RD_PTR(other, 0xa4), off);
    u8 *src = AV1_OFF(AV1_RD_PTR(AV1_RD_PTR(self, 0xc8), 0xa4), off);
    AV1_WR_U16(dst, 0x108, AV1_RD_U16(src, 0x108));
}

/* 0x00304bc8 (92 B) */
void av1_s73wh_00304bc8(u8 *self, void *ctx) {
    s32 b = av1_s73wh_c_002be098_i(self, ctx) != 0;
    u8 *obj = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    AV1_WR_U8(obj, 0x286, (u8)b);
    AV1_WR_U8(obj, 0x285, 1U);
    av1_s73wh_c_0032ee80(obj);
}

/* 0x003051b0 (92 B) */
void av1_s73wh_003051b0(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p = av1_s73wh_c_002be150(self, ctx, &flag);
    av1_s73wh_c_003050f0(self, p);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x00305770 (84 B) */
void av1_s73wh_00305770(u8 *self, void *ctx) {
    void *p = av1_s73wh_c_002be098_p(self, ctx);
    f32 f = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_0032a688(p, f);
}

/* 0x00306590 (124 B) */
void av1_s73wh_00306590(u8 *self, void *ctx) {
    f32 res = 0.0f;
    u8 *sub = AV1_OFF(AV1_RD_PTR(self, 0xc8), 0x4a0);
    if (AV1_RD_PTR(sub, 4) != NULL) {
        res = av1_s73wh_c_002d4e88(AV1_RD_PTR(sub, 4), AV1_RD_F32(sub, 0x10));
    }
    av1_s73wh_c_002bdf98(self, ctx, AV1_RD_PTR(sub, 4) != NULL ? AV1_RD_S32(sub, 4) : 0);
    av1_s73wh_c_002bdfe0(self, ctx, res);
}

/* 0x00306680 (104 B) */
void av1_s73wh_00306680(u8 *self, void *ctx) {
    u8 *sub = AV1_OFF(AV1_RD_PTR(self, 0xc8), 0x4a0);
    u8 *anim = AV1_RD_PTR(sub, 4);
    f32 t = av1_s73wh_c_002d4e88(anim, AV1_RD_F32(sub, 0x10));
    av1_s73wh_c_002bdf98(self, ctx, av1_s73wh_c_002d5018(anim, t));
}

/* 0x00306d88 (88 B) */
void av1_s73wh_00306d88(u8 *self, void *ctx) {
    f32 f1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f2 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_003118b0(AV1_RD_PTR(self, 0xc8), f2, f1);
}

/* 0x00306de0 (88 B) */
void av1_s73wh_00306de0(u8 *self, void *ctx) {
    f32 f1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f2 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_00311910(AV1_RD_PTR(self, 0xc8), f2, f1);
}

/* 0x00306ec0 (104 B) */
void av1_s73wh_00306ec0(u8 *self, void *ctx) {
    f32 f1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f2 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdf98(self, ctx, av1_s73wh_c_00317d80(AV1_RD_PTR(self, 0xc8), f2, f1));
}

/* 0x00307410 (84 B) */
void av1_s73wh_00307410(u8 *self, void *ctx) {
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    av1_s73wh_c_002bdfe0(self, ctx, AV1_TF0(obj, 0x30, 0x1f0));
}

/* 0x00307598 (144 B) */
void av1_s73wh_00307598(u8 *self, void *ctx) {
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    f32 f1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f2 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f3 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, av1_s73wh_c_00319e20(obj, f1, f2, f3));
}

/* 0x00307cc8 (88 B) */
void av1_s73wh_00307cc8(u8 *self, void *ctx) {
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    av1_s73wh_0031d358(obj);
    av1_s73wh_c_002bdf98(self, ctx, av1_s73wh_c_00320a70(AV1_RD_PTR(obj, 0x5f0)));
}

/* 0x00307da8 (88 B) */
void av1_s73wh_00307da8(u8 *self, void *ctx) {
    f32 f1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 f2 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_00312278(AV1_RD_PTR(self, 0xc8), f2, f1);
}

/* 0x00308ff0 (96 B) */
void av1_s73wh_00308ff0(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p;
    av1_s73wh_c_002be098_i(self, ctx);
    p = av1_s73wh_c_002be150(self, ctx, &flag);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x00309050 (96 B) */
void av1_s73wh_00309050(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p;
    av1_s73wh_c_002be0f8(self, ctx);
    p = av1_s73wh_c_002be150(self, ctx, &flag);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x003090f0 (96 B) */
void av1_s73wh_003090f0(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p;
    av1_s73wh_c_002be098_i(self, ctx);
    p = av1_s73wh_c_002be150(self, ctx, &flag);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x00309150 (96 B) */
void av1_s73wh_00309150(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p;
    av1_s73wh_c_002be0f8(self, ctx);
    p = av1_s73wh_c_002be150(self, ctx, &flag);
    if (flag != 0U && p != NULL) {
        av1_s73wh_c_0021d348(p);
    }
}

/* 0x00309ba8 (84 B) */
void av1_s73wh_00309ba8(u8 *self, void *ctx) {
    u8 *p = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    s32 res = 0;
    if (p != NULL) {
        res = av1_s73wh_c_002fed30(AV1_OFF(AV1_RD_PTR(p, 0x94), 0x20));
    }
    av1_s73wh_c_002bdf98(self, ctx, res);
}

/* 0x00309ea8 (96 B) */
void av1_s73wh_00309ea8(u8 *self, void *ctx) {
    s32 b = av1_s73wh_c_002be098_i(self, ctx) != 0;
    u8 v = (u8)av1_s73wh_c_002be098_i(self, ctx);
    av1_s73wh_c_002b8758(self, ctx, (s32)v << 8, b);
}

/* 0x0030a410 (100 B) */
void av1_s73wh_0030a410(u8 *self, void *ctx) {
    f32 a = av1_s73wh_c_002be0f8(self, ctx);
    f32 b = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, av1_s73wh_c_0037d440(a, b));
}

/* 0x0030a608 (88 B) */
void av1_s73wh_0030a608(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *p = av1_s73wh_c_002be150(self, ctx, &flag);
    av1_s73wh_c_002bdf98(self, ctx, av1_s73wh_c_002c4f20(av1_s73wh_g_00444350, p, 0));
}

/* 0x0030a750 (108 B) */
void av1_s73wh_0030a750(u8 *self, void *ctx) {
    const u8 *v = (const u8 *)av1_s73wh_c_002be098_p(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(v, 8));
    av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(v, 4));
    av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(v, 0));
}

/* 0x0030e4a0 (84 B) */
void av1_s73wh_0030e4a0(u8 *self) {
    av1_s73wh_c_0032d418(self);
    if (AV1_RD_U8(self, 0x286) != 0U) {
        s32 r = av1_s73wh_c_002eeab8(self);
        u8 v = AV1_RD_U8(self, 0x590);
        AV1_WR_S32(self, 0x424, r);
        if (AV1_RD_U8(self, 0x574) != v) {
            AV1_WR_U8(self, 0x574, v);
            av1_s73wh_c_0032ee80(self);
        }
    }
}

/* 0x00322a08 (88 B) */
void av1_s73wh_00322a08(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0xc);
    if (p != NULL && p != AV1_RD_PTR(self, 4)) {
        if (p != NULL) {
            AV1_TV1(p, 0x14, 8, 3);
        }
        AV1_WR_S32(self, 0xc, 0);
    }
}

/* 0x00322848 (64 B) */
void av1_s73wh_00322848(u8 *self) {
    AV1_WR_F32(self, 0x1c, AV1_RD_F32(self, 0x18));
    AV1_WR_F32(self, 0x20, AV1_TF0(self, 0x7c, 0x88));
}

/* 0x00322888 (60 B) */
void av1_s73wh_00322888(u8 *self) {
    AV1_WR_S32(self, 0x1c, 0);
    AV1_WR_F32(self, 0x20, AV1_TF0(self, 0x7c, 0x90));
}

/* 0x003228c8 (68 B) */
void av1_s73wh_003228c8(u8 *self) {
    AV1_WR_F32(self, 0x1c, -AV1_RD_F32(self, 0x18));
    AV1_WR_F32(self, 0x20, AV1_TF0(self, 0x7c, 0x88));
}

/* 0x002f4aa8 (168 B) */
void av1_s73wh_002f4aa8(u8 *self) {
    s32 i;
    if (AV1_RD_PTR(self, 0xc) != NULL) {
        for (i = 0; i < AV1_RD_S32(self, 0); i++) {
            u8 *p = AV1_RD_PTR(AV1_RD_PTR(self, 0xc), i * 0xc);
            if (p != NULL) {
                av1_s73wh_c_0021d348(p);
            }
        }
        if (AV1_RD_PTR(self, 0xc) != NULL) {
            av1_s73wh_c_0021d348(AV1_RD_PTR(self, 0xc));
        }
        AV1_WR_S32(self, 0, 0);
        AV1_WR_S32(self, 8, 0);
        AV1_WR_S32(self, 0x10, 7);
        AV1_WR_PTR32(self, 0xc, NULL);
    }
}

/* 0x002f52d0 (160 B) */
s32 av1_s73wh_002f52d0(u8 *self, u8 *buf, s32 len) {
    s32 rem;
    s32 w;
    AV1_WR_U8(buf, 0, 0U);
    rem = len - 1;
    w = AV1_RD_S32(self, 0x10);
    rem -= w;
    if (rem < 0) {
        return 1;
    }
    av1_s73wh_c_003821d0(buf, av1_s73wh_str_0042af30, w, av1_s73wh_str_0042af38);
    rem -= 10;
    if (rem < 0) {
        return 1;
    }
    av1_s73wh_c_00380ef8(buf, av1_s73wh_str_0042af40);
    rem -= 10;
    if (rem < 0) {
        return 1;
    }
    av1_s73wh_c_00380ef8(buf, av1_s73wh_str_0042af50);
    rem -= 10;
    if (rem < 0) {
        return 1;
    }
    av1_s73wh_c_00380ef8(buf, av1_s73wh_str_0042af60);
    return 1;
}

/* 0x00301820 (156 B) */
void av1_s73wh_00301820(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    AV1_U8_OUT(idx_out);
    s32 b = av1_s73wh_c_002be098_i(self, ctx);
    u8 *name = av1_s73wh_c_002be150(self, ctx, &flag);
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    av1_s73wh_c_002dcd88(obj, (const char *)name, &idx_out);
    av1_s73wh_c_002dd0b8(obj, idx_out, b == 1);
    if (flag != 0U && name != NULL) {
        av1_s73wh_c_0021d348(name);
    }
}

/* 0x00304e20 (180 B) */
void av1_s73wh_00304e20(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *target = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    u8 *name = av1_s73wh_c_002be150(self, ctx, &flag);
    f32 val = av1_s73wh_c_002be0f8(self, ctx);
    u8 *sub = AV1_RD_PTR(target, 0xa4);
    u8 *node = AV1_RD_PTR(sub, 0xfc);
    u8 old_bits = AV1_RD_U8(node, 4);
    AV1_WR_U8(node, 4, (u8)(old_bits | 2U));
    av1_s73wh_c_002be3e0(AV1_RD_PTR(target, 0xa4), 3, name, val);
    node = AV1_RD_PTR(AV1_RD_PTR(target, 0xa4), 0xfc);
    AV1_WR_U8(node, 4, old_bits);
    if (flag != 0U && name != NULL) {
        av1_s73wh_c_0021d348(name);
    }
}

/* 0x00305050 (156 B) */
void av1_s73wh_00305050(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *target = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    u8 *name = av1_s73wh_c_002be150(self, ctx, &flag);
    f32 res = av1_s73wh_c_002be570(AV1_RD_PTR(target, 0xa4), 3, name);
    if (flag != 0U && name != NULL) {
        av1_s73wh_c_0021d348(name);
    }
    av1_s73wh_c_002bdfe0(self, ctx, res);
}

/* 0x003055f0 (172 B) */
void av1_s73wh_003055f0(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    s32 a = av1_s73wh_c_002be098_i(self, ctx);
    f32 v = av1_s73wh_c_002be0f8(self, ctx);
    void *name = av1_s73wh_c_002be150(self, ctx, &flag);
    u8 *target = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    av1_s73wh_c_002be3e0(AV1_RD_PTR(target, 0xa4), a, name, v);
    if (flag != 0U && name != NULL) {
        av1_s73wh_c_0021d348(name);
    }
}

/* 0x0030a0f8 (148 B) */
void av1_s73wh_0030a0f8(u8 *self, void *ctx) {
    f32 x1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 z1 = av1_s73wh_c_002be0f8(self, ctx);
    f32 x0 = av1_s73wh_c_002be0f8(self, ctx);
    f32 z0 = av1_s73wh_c_002be0f8(self, ctx);
    av1_s73wh_c_002bdfe0(self, ctx, av1_s73wh_c_0037cdc8(z1 - z0, x1 - x0));
}

/* 0x0030a560 (164 B) */
void av1_s73wh_0030a560(u8 *self, void *ctx) {
    u8 *vec = (u8 *)av1_s73wh_c_002be098_p(self, ctx);
    if (vec != NULL) {
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 0));
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 4));
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 8));
    } else {
        av1_s73wh_c_002bdf98(self, ctx, -1);
        av1_s73wh_c_002bdf98(self, ctx, -1);
        av1_s73wh_c_002bdf98(self, ctx, -1);
    }
}

/* 0x003244a0 (156 B) */
void av1_s73wh_003244a0(u8 *self, f32 dt) {
    u8 *arg;
    if (AV1_RD_S32(self, 0x694) == 4) {
        f32 t = AV1_RD_F32(self, 0x6ac) - dt;
        AV1_WR_F32(self, 0x6ac, t);
        if (t <= 0.0f) {
            av1_s73wh_c_00323db8(self);
        }
    }
    if (AV1_RD_S32(self, 0x6b8) != 2) {
        arg = AV1_OFF(self, 0x630);
        self = AV1_OFF(self, 0x4a0);
        av1_s73wh_c_002e9c68(self, arg, 0);
        if (AV1_RD_PTR(self, 0x50) != NULL) {
            av1_s73wh_c_002f7840(AV1_RD_PTR(self, 0x50), arg);
        }
        av1_s73wh_c_002e9bb8(self);
    }
}

/* 0x002e5020 (268 B) */
s32 av1_s73wh_002e5020(u8 *self, u8 *next_p) {
    u8 *old_p;
    if (next_p != NULL && AV1_RD_PTR(next_p, 0x1dc) == NULL) {
        return 3;
    }
    old_p = AV1_RD_PTR(self, 0x54);
    if (next_p == old_p) {
        return 1;
    }
    if (old_p != NULL) {
        u8 *prev = AV1_RD_PTR(self, 0x58);
        if (prev != NULL) {
            AV1_WR_PTR32(AV1_RD_PTR(prev, 0x1dc), 0x5c, AV1_RD_PTR(self, 0x5c));
        } else {
            AV1_WR_PTR32(AV1_RD_PTR(old_p, 0x1dc), 0x60, AV1_RD_PTR(self, 0x5c));
        }
        if (AV1_RD_PTR(self, 0x5c) != NULL) {
            AV1_WR_PTR32(AV1_RD_PTR(AV1_RD_PTR(self, 0x5c), 0x1dc), 0x58, AV1_RD_PTR(self, 0x58));
        }
        AV1_WR_PTR32(self, 0x58, NULL);
        AV1_WR_PTR32(self, 0x5c, NULL);
    }
    if (next_p != NULL) {
        u8 *nnode = AV1_RD_PTR(next_p, 0x1dc);
        AV1_WR_PTR32(self, 0x5c, AV1_RD_PTR(nnode, 0x60));
        AV1_WR_PTR32(AV1_RD_PTR(next_p, 0x1dc), 0x60, AV1_RD_PTR(self, 0));
        if (AV1_RD_PTR(self, 0x5c) != NULL) {
            AV1_WR_PTR32(AV1_RD_PTR(AV1_RD_PTR(self, 0x5c), 0x1dc), 0x58, AV1_RD_PTR(self, 0));
        }
    }
    if (AV1_RD_PTR(self, 0x1c) != AV1_RD_PTR(self, 0x54)) {
        AV1_TV1P(AV1_RD_PTR(self, 0), 0x30, 0x140, next_p);
    }
    AV1_WR_PTR32(self, 0x54, next_p);
    return 0;
}

/* 0x002e5a30 (232 B) */
void av1_s73wh_002e5a30(u8 *self) {
    u8 *node = AV1_RD_PTR(self, 0x14);
    while (node != NULL) {
        AV1_WR_S32(node, 0x3c, 2);
        node = AV1_RD_PTR(node, 0x34);
    }
    node = AV1_RD_PTR(self, 0x14);
    while (node != NULL) {
        if (AV1_RD_PTR(node, 0x54) == NULL) {
            av1_s73wh_002e5b18(self, AV1_RD_PTR(node, 0));
        }
        node = AV1_RD_PTR(node, 0x34);
    }
    node = AV1_RD_PTR(self, 0x14);
    while (node != NULL) {
        if (AV1_RD_PTR(node, 0x1c) == NULL) {
            av1_s73wh_c_002e5b70(self, AV1_RD_PTR(node, 0));
        }
        node = AV1_RD_PTR(node, 0x34);
    }
    node = AV1_RD_PTR(self, 0x14);
    while (node != NULL) {
        av1_s73wh_002e5150(node);
        node = AV1_RD_PTR(node, 0x34);
    }
}

/* 0x0030a478 (228 B) */
void av1_s73wh_0030a478(u8 *self, void *ctx) {
    AV1_U8_OUT(flag);
    u8 *name = av1_s73wh_c_002be150(self, ctx, &flag);
    u8 *vec = (u8 *)av1_s73wh_c_002c4f20_p(av1_s73wh_g_00444350, name, 0);
    if (vec != NULL) {
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 0));
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 4));
        av1_s73wh_c_002bdfe0(self, ctx, AV1_RD_F32(vec, 8));
    } else {
        av1_s73wh_c_002bdf98(self, ctx, -1);
        av1_s73wh_c_002bdf98(self, ctx, -1);
        av1_s73wh_c_002bdf98(self, ctx, -1);
    }
    if (flag != 0U && name != NULL) {
        av1_s73wh_c_0021d348(name);
    }
}

/* 0x00323bf0 (216 B) */
void av1_s73wh_00323bf0(u8 *self) {
    u32 flags = AV1_RD_U32(self, 0x690);
    if ((flags & 1U) != 0U) {
        if ((flags & 8U) != 0U) {
            if (AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0xfc) != NULL) {
                av1_s73wh_c_002c3920_i(av1_s73wh_g_004442a8, AV1_RD_U32(self, 0x6a4), 0, self, AV1_OFF(self, 0x200));
            }
            av1_s73wh_c_002c3920_p(av1_s73wh_g_004442a8, AV1_RD_U32(self, 0x6a4), self, self, NULL);
            if (AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0xfc) != NULL) {
                av1_s73wh_c_002c3920_i(av1_s73wh_g_004442a8, AV1_RD_U32(self, 0x6a4), 1, self, AV1_OFF(self, 0x200));
            }
            flags = AV1_RD_U32(self, 0x690);
        }
        if ((flags & 4U) != 0U) {
            AV1_WR_S32(self, 0x694, 3);
        } else if ((flags & 2U) != 0U) {
            AV1_WR_S32(self, 0x694, 4);
            AV1_WR_F32(self, 0x6ac, AV1_RD_F32(self, 0x6a8));
        }
    }
}

