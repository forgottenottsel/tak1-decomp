#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / Stage (-G0 -snas -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
static __inline__ f32 av1_s8wh_sqrtf(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static __inline__ f32 av1_s8wh_fmax(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __inline__ f32 av1_s8wh_fmin(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __inline__ av1_s8wh_u128 av1_s8wh_u128_zero(void) { return 0; }
typedef struct { f32 x; f32 y; f32 z; } Av1S8whVec3;
typedef struct { s32 a; f32 b; f32 c; } Av1S8whItem12;
typedef struct { av1_s8wh_u128 q[8]; } Av1S8whBlk128;
typedef struct { av1_s8wh_u128 q[9]; } Av1S8whBlk144;
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U128(b, o)     (*(const av1_s8wh_u128 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U128(b, o, v)  (*(av1_s8wh_u128 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_COFF(b, o)        ((const u8 *)(b) + (o))
#define AV1_CPY12(d, s)       (*(Av1S8whVec3 *)(d) = *(const Av1S8whVec3 *)(s))
#define AV1_CPY128(d, s)      (*(Av1S8whBlk128 *)(d) = *(const Av1S8whBlk128 *)(s))
#define AV1_CPY144(d, s)      (*(Av1S8whBlk144 *)(d) = *(const Av1S8whBlk144 *)(s))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#define AV1_FN2VP(f)          ((void *)(f))
#else
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
typedef struct { f32 x; f32 y; f32 z; } Av1S8whVec3;
typedef struct { s32 a; f32 b; f32 c; } Av1S8whItem12;
static __attribute__((unused)) inline f32 av1_s8wh_sqrtf(f32 a) { return (a >= 0.0f) ? sqrtf(a) : 0.0f; }
static __attribute__((unused)) inline f32 av1_s8wh_fmax(f32 a, f32 b) { return (a > b) ? a : b; }
static __attribute__((unused)) inline f32 av1_s8wh_fmin(f32 a, f32 b) { return (a < b) ? a : b; }
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_u128_zero(void) { av1_s8wh_u128 z = { 0ULL, 0ULL }; return z; }
extern void av1_s8wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s8wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s8wh_cptr_read(const void *base, s32 off);
static __attribute__((unused)) inline u8 *av1_s8wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline const u8 *av1_s8wh_coff(const void *b, s32 o) { return (b != NULL) ? ((const u8 *)b + o) : NULL; }
static __attribute__((unused)) inline void av1_s8wh_cpy12(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, 12U); } }
static __attribute__((unused)) inline void av1_s8wh_cpy128(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, 128U); } }
static __attribute__((unused)) inline void av1_s8wh_cpy144(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, 144U); } }
static __attribute__((unused)) inline u8 av1_s8wh_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s8 av1_s8wh_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s16 av1_s8wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s8wh_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_rd_u128(const void *b, s32 o) { av1_s8wh_u128 v; if (b == NULL) { v.lo = 0ULL; v.hi = 0ULL; return v; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u128(void *b, s32 o, av1_s8wh_u128 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s8wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s8wh_cptr_read((b), (o))
#define AV1_RD_U8(b, o)       av1_s8wh_rd_u8((b), (o))
#define AV1_RD_S8(b, o)       av1_s8wh_rd_s8((b), (o))
#define AV1_RD_S16(b, o)      av1_s8wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s8wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s8wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s8wh_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s8wh_rd_f32((b), (o))
#define AV1_RD_U128(b, o)     av1_s8wh_rd_u128((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s8wh_wr_u8((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s8wh_wr_u16((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s8wh_wr_s16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s8wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s8wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s8wh_wr_f32((b), (o), (v))
#define AV1_WR_U128(b, o, v)  av1_s8wh_wr_u128((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s8wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s8wh_off((b), (o))
#define AV1_COFF(b, o)        av1_s8wh_coff((b), (o))
#define AV1_CPY12(d, s)       av1_s8wh_cpy12((d), (s))
#define AV1_CPY128(d, s)      av1_s8wh_cpy128((d), (s))
#define AV1_CPY144(d, s)      av1_s8wh_cpy144((d), (s))
#define AV1_FN2VP(f)          ((void *)(uintptr_t)(f))
#endif

typedef void (*Av1S8whVtV0)(void *self);
typedef s32 (*Av1S8whVtI0)(void *self);
typedef s32 (*Av1S8whVtI1)(void *self, s32 a1);
typedef void (*Av1S8whVtV1F)(void *self, f32 a1);
typedef f32 (*Av1S8whVtF1Q)(void *self, av1_s8wh_u128 a1);

#if !defined(__mips__)
static void av1_s8wh_noop_v0(void *self) { (void)self; }
static s32 av1_s8wh_noop_i0(void *self) { (void)self; return 0; }
static s32 av1_s8wh_noop_i1(void *self, s32 a1) { (void)self; (void)a1; return 0; }
static void av1_s8wh_noop_v1f(void *self, f32 a1) { (void)self; (void)a1; }
static f32 av1_s8wh_noop_f1q(void *self, av1_s8wh_u128 a1) { (void)self; (void)a1; return 0.0f; }
static __attribute__((unused)) inline Av1S8whVtV0 av1_s8wh_rdfn_v0(const void *vt, s32 o) { Av1S8whVtV0 fn; if (vt == NULL) { return av1_s8wh_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v0; }
static __attribute__((unused)) inline Av1S8whVtI0 av1_s8wh_rdfn_i0(const void *vt, s32 o) { Av1S8whVtI0 fn; if (vt == NULL) { return av1_s8wh_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i0; }
static __attribute__((unused)) inline Av1S8whVtI1 av1_s8wh_rdfn_i1(const void *vt, s32 o) { Av1S8whVtI1 fn; if (vt == NULL) { return av1_s8wh_noop_i1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i1; }
static __attribute__((unused)) inline Av1S8whVtV1F av1_s8wh_rdfn_v1f(const void *vt, s32 o) { Av1S8whVtV1F fn; if (vt == NULL) { return av1_s8wh_noop_v1f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1f; }
static __attribute__((unused)) inline Av1S8whVtF1Q av1_s8wh_rdfn_f1q(const void *vt, s32 o) { Av1S8whVtF1Q fn; if (vt == NULL) { return av1_s8wh_noop_f1q; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_f1q; }
#define AV1_VCALL_V0(vt, o)   (av1_s8wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_I0(vt, o)   (av1_s8wh_rdfn_i0((vt), (o)))
#define AV1_VCALL_I1(vt, o)   (av1_s8wh_rdfn_i1((vt), (o)))
#define AV1_VCALL_V1F(vt, o)  (av1_s8wh_rdfn_v1f((vt), (o)))
#define AV1_VCALL_F1Q(vt, o)  (av1_s8wh_rdfn_f1q((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o)   AV1_VCALL((vt), (o), Av1S8whVtV0)
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S8whVtI0)
#define AV1_VCALL_I1(vt, o)   AV1_VCALL((vt), (o), Av1S8whVtI1)
#define AV1_VCALL_V1F(vt, o)  AV1_VCALL((vt), (o), Av1S8whVtV1F)
#define AV1_VCALL_F1Q(vt, o)  AV1_VCALL((vt), (o), Av1S8whVtF1Q)
#endif

#define AV1_TV0(obj, vo, so)        AV1_VCALL_V0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI0(obj, vo, so)        AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI1(obj, vo, so, a1)    AV1_VCALL_I1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TF1(obj, vo, so, f1)    AV1_VCALL_V1F(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (f1))
#define AV1_TF1Q(obj, vo, so, q1)   AV1_VCALL_F1Q(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (q1))

extern const u8 av1_s8wh_vt_00411010[];
extern const u8 av1_s8wh_vt_00411728[];
extern const u8 av1_s8wh_vt_00414628[];
extern const u8 av1_s8wh_vt_004146a8[];
extern void *av1_s8wh_g_004283ac;
extern u8 av1_s8wh_g_00429c78[];
extern void *av1_s8wh_g_0042a8fc;
extern u32 av1_s8wh_g_0042ad48;
extern u32 av1_s8wh_g_0042ad4c;
extern void *av1_s8wh_g_0042ad84;
extern void *av1_s8wh_g_0042b988;
extern u8 av1_s8wh_g_00440f30[];
extern u8 av1_s8wh_g_0044111c[];
extern u8 av1_s8wh_g_00441308[];
extern u8 av1_s8wh_g_00441338[];
extern u8 av1_s8wh_g_00441344[];
extern u8 av1_s8wh_g_004413d8[];
extern u8 av1_s8wh_g_00441408[];

extern void *av1_s8wh_c_0021ca78(s32 sz, s32 align, s32 flags);
extern void av1_s8wh_c_0021d098(void *p);
extern void *av1_s8wh_c_0021d208(s32 sz);
extern void av1_s8wh_c_0021d2b8(void *p);
extern void av1_s8wh_c_0021d348(void *p);
extern void av1_s8wh_c_0022b4a0(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6);
extern void av1_s8wh_c_0022ba38(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6);
extern void av1_s8wh_c_0022bcd8(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6);
extern s32 av1_s8wh_c_0029d110(void *p);
extern void av1_s8wh_c_0029e360(void *a0, void *a1, void *a2, void *a3, s32 a4, u8 a5, s32 a6);
extern void av1_s8wh_c_002a05c0(void *p);
extern void av1_s8wh_c_002a0640(void);
extern void av1_s8wh_c_002ac058(void *p);
extern s32 av1_s8wh_c_002ad0c0(void);
extern void av1_s8wh_c_002ad1c8(void *a0, u64 a1, u64 a2);
extern void av1_s8wh_c_002b2da0(void *p);
extern void av1_s8wh_c_002bdfe0(void *self, s32 idx, f32 val);
extern void av1_s8wh_c_002c0568(void *p, void *out);
extern s32 av1_s8wh_c_002c0900(void *p, void *ctx, const char *s);
extern void av1_s8wh_c_002c33a8(void);
extern void av1_s8wh_c_002c33f8(void);
extern void av1_s8wh_c_002c48b0(const void *a0, s32 a1, s32 a2, void *a3, void *a4, u16 a5, s32 a6, u16 a7);
extern void av1_s8wh_c_002c8df0(void *p);
extern f32 av1_s8wh_c_002d27d0(void *p);
extern void av1_s8wh_c_002dc8b8(f32 f);
extern s32 av1_s8wh_c_002dcd88(void *p, const char *s, u8 *out);
extern u8 *av1_s8wh_c_002dcdb8(void *p, u8 idx);
extern void av1_s8wh_c_002dd3f0(void *p, s32 m);
extern s32 av1_s8wh_c_002dfad8(void *p, void *a1);
extern void av1_s8wh_c_002dfc00(void *p);
extern void av1_s8wh_c_002dffe0(void *p);
extern f32 av1_s8wh_c_002e14e8(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s8wh_c_002e85d0(void *p, f32 f);
extern void av1_s8wh_c_002e8de8(void *p, f32 f, void *a1);
extern void av1_s8wh_c_002e9bb8(void *p);
extern void av1_s8wh_c_002e9c68(const void *p, void *a1, s32 a2);
extern s32 av1_s8wh_c_002ef470(void *p, void *sub, s32 a2);
extern void av1_s8wh_c_002fdde8(void *p);
extern void av1_s8wh_c_0032bad0(void *p, void *a1);
extern void av1_s8wh_c_0032a6a8(u8 *self, f32 target, f32 dur, u8 flag);
extern void av1_s8wh_c_0032d568(void);
extern void av1_s8wh_c_0034ed70(void *a0, void *a1, f32 f, void *a2, void *a3, void *a4, s32 a5);
extern void av1_s8wh_c_00380e38(void *dst, s32 val, s32 len);
extern void av1_s8wh_c_0038131c(void *dst, const char *src);
extern s32 av1_s8wh_c_00381438(const char *s);
extern void av1_s8wh_c_00396cb8(void *p);

/* 0x002a0020 (52 B) */
void av1_s8wh_002a0020(void *a0, void *a1, void *a2, u8 a3) {
    av1_s8wh_u128 zero = av1_s8wh_u128_zero();
    av1_s8wh_c_0029e360(a0, a1, &zero, a2, 0, a3, 0);
}

/* 0x002a0158 (68 B) */
void av1_s8wh_002a0158(void) {
    Av1S8whVec3 tmp;
    AV1_CPY12(&tmp, av1_s8wh_g_00429c78);
    av1_s8wh_c_00396cb8(&tmp);
    av1_s8wh_c_002a0640();
}

/* 0x002a01a0 (80 B) */
void av1_s8wh_002a01a0(void) {
    u8 *p = av1_s8wh_g_00441308;
    if (AV1_RD_PTR(p, 4) != NULL) {
        av1_s8wh_002a0158();
        av1_s8wh_c_0021d098(AV1_RD_PTR(p, 4));
        av1_s8wh_c_00380e38(p, 0, 0x54);
    }
}

/* 0x002af1f8 (8 B) */
s32 av1_s8wh_002af1f8(void) {
    return 1;
}

/* 0x002d64d8 (76 B) */
u8 *av1_s8wh_002d64d8(u8 *dst, const u8 *src) {
    AV1_CPY144(dst, src);
    AV1_WR_U32(dst, 0xc, AV1_RD_U32(dst, 0xc) & 0xffffffe2U);
    return dst;
}

/* 0x002df6e8 (92 B) */
s32 av1_s8wh_002df6e8(u8 *self, const char *s) {
    s32 len = av1_s8wh_c_00381438(s);
    u8 *buf = (u8 *)av1_s8wh_c_0021d208(len + 1);
    AV1_WR_PTR32(self, 4, buf);
    if (buf == NULL) {
        return 0;
    }
    av1_s8wh_c_0038131c(buf, s);
    return 1;
}

/* 0x002ef418 (84 B) */
s32 av1_s8wh_002ef418(void *self, const char *s) {
    u8 idx;
    if (!av1_s8wh_c_002dcd88(self, s, &idx)) {
        return 0;
    }
    return av1_s8wh_c_002ef470(self, av1_s8wh_c_002dcdb8(self, idx), 0);
}

/* 0x002f7840 (72 B) */
void av1_s8wh_002f7840(const u8 *self, void *a1) {
    av1_s8wh_c_002e9c68(self, a1, 0);
    if (AV1_RD_PTR(self, 0x50) != NULL) {
        av1_s8wh_002f7840(AV1_RD_PTR(self, 0x50), a1);
    }
}

/* 0x002f7f68 (8 B) */
av1_s8wh_u128 av1_s8wh_002f7f68(void *unused, av1_s8wh_u128 v) {
    (void)unused;
    return v;
}

/* 0x002f7f70 (8 B) */
av1_s8wh_u128 av1_s8wh_002f7f70(void *unused, av1_s8wh_u128 v) {
    (void)unused;
    return v;
}

/* 0x002f7f88 (8 B) */
av1_s8wh_u128 av1_s8wh_002f7f88(void *unused, av1_s8wh_u128 v) {
    (void)unused;
    return v;
}

/* 0x002f7f90 (8 B) */
av1_s8wh_u128 av1_s8wh_002f7f90(void *unused, av1_s8wh_u128 v) {
    (void)unused;
    return v;
}

/* 0x00305ca8 (52 B) */
void av1_s8wh_00305ca8(const u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0xc8);
    const u8 *vt = AV1_RD_CPTR(p, 0x51c);
    u8 *sub = p + 0x4a0;
    AV1_VCALL_V1F(vt, 0xac)(sub + AV1_RD_S16(vt, 0xa8), 0.0f);
}

/* 0x0031e588 (36 B) */
s32 av1_s8wh_0031e588(const u8 *self) {
    s32 n = (AV1_RD_S32(self, 0x5f0) != 0) ? 0x120 : 0x90;
    return n | (((n ^ 0xf) + 1) & 0xf);
}

/* 0x00322a60 (48 B) */
u8 *av1_s8wh_00322a60(u8 *dst, const u8 *src) {
    AV1_CPY128(dst, src);
    AV1_WR_S32(dst, 8, 0);
    return dst;
}

/* 0x0032d3c8 (76 B) */
s32 av1_s8wh_0032d3c8(u8 *self) {
    if (AV1_RD_U8(self, 0x28c) != 0U) {
        av1_s8wh_c_0032a6a8(self, 0.0f, AV1_RD_F32(self, 0x480), 1U);
        AV1_WR_U8(self, 0x28c, 0U);
        return 0;
    }
    return 1;
}

/* 0x0032fd70 (64 B) */
void av1_s8wh_0032fd70(u8 *self, const u8 *q) {
    u8 *sub = AV1_RD_PTR(self, 4);
    f32 v = AV1_TF1Q(sub, 0x14, 0x20, AV1_RD_U128(q, 0));
    AV1_WR_F32(self, 0x10, v);
}
