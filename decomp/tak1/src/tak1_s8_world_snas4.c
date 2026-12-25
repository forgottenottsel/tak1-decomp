#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / HUD tak1_s8_world_snas4 (-G0 -snas -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
typedef struct { u8 pad[304]; } Av1S8whItem304;
typedef struct { u8 pad[2416]; } Av1S8whItem2416;
typedef struct { u8 pad[0x1c]; u32 vals[8]; } Av1S8whArr1c;
typedef struct { u8 pad[8]; u8 *entries[32]; } Av1S8whArr8;
typedef struct { u8 pad[0xf0]; u32 vals[4]; } Av1S8whArrF0;
typedef struct { u32 x; u32 y; f32 z; } Av1S8whVec3;
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U64(b, o)      (*(const u64 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U128(b, o)     (*(const av1_s8wh_u128 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)   (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U128(b, o, v)  (*(av1_s8wh_u128 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_COFF(b, o)        ((const u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#define AV1_CPY_VEC3(d, s)    (*(Av1S8whVec3 *)(d) = *(const Av1S8whVec3 *)(s))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
typedef struct { u8 pad[304]; } Av1S8whItem304;
typedef struct { u8 pad[2416]; } Av1S8whItem2416;
typedef struct { u8 pad[0x1c]; u32 vals[8]; } Av1S8whArr1c;
typedef struct { u8 pad[8]; s32 entries[32]; } Av1S8whArr8;
typedef struct { u8 pad[0xf0]; u32 vals[4]; } Av1S8whArrF0;
typedef struct { u32 x; u32 y; f32 z; } Av1S8whVec3;
extern void av1_s8wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s8wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s8wh_cptr_read(const void *base, s32 off);
static __attribute__((unused)) inline u8 *av1_s8wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline const u8 *av1_s8wh_coff(const void *b, s32 o) { return (b != NULL) ? ((const u8 *)b + o) : NULL; }
static __attribute__((unused)) inline u8 av1_s8wh_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s8 av1_s8wh_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s16 av1_s8wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s8wh_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u64 av1_s8wh_rd_u64(const void *b, s32 o) { u64 v; if (b == NULL) { return 0ULL; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_rd_u128(const void *b, s32 o) { av1_s8wh_u128 v; if (b == NULL) { v.lo = 0ULL; v.hi = 0ULL; return v; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u64(void *b, s32 o, u64 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u128(void *b, s32 o, av1_s8wh_u128 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_cpy_vec3(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, sizeof(Av1S8whVec3)); } }
#define AV1_RD_PTR(b, o)      av1_s8wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s8wh_cptr_read((b), (o))
#define AV1_RD_U8(b, o)       av1_s8wh_rd_u8((b), (o))
#define AV1_RD_S8(b, o)       av1_s8wh_rd_s8((b), (o))
#define AV1_RD_S16(b, o)      av1_s8wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s8wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s8wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s8wh_rd_u32((b), (o))
#define AV1_RD_U64(b, o)      av1_s8wh_rd_u64((b), (o))
#define AV1_RD_F32(b, o)      av1_s8wh_rd_f32((b), (o))
#define AV1_RD_U128(b, o)     av1_s8wh_rd_u128((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s8wh_wr_u8((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s8wh_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s8wh_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s8wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s8wh_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)   av1_s8wh_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s8wh_wr_f32((b), (o), (v))
#define AV1_WR_U128(b, o, v)  av1_s8wh_wr_u128((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s8wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s8wh_off((b), (o))
#define AV1_COFF(b, o)        av1_s8wh_coff((b), (o))
#define AV1_CPY_VEC3(d, s)    av1_s8wh_cpy_vec3((d), (s))
#endif

typedef void (*Av1S8whVtV0)(void *self);
typedef void (*Av1S8whVtV1I)(void *self, s32 a1);
typedef void (*Av1S8whVtV1P)(void *self, void *a1);
typedef s32 (*Av1S8whVtI2P)(void *self, void *p1, void *p2);
typedef f32 (*Av1S8whVtF1U128)(void *self, av1_s8wh_u128 a1);
typedef void * (*Av1S8whVtSl1)(void *self, void *a1, u32 a2, f32 s, f32 a4);
typedef void * (*Av1S8whVtSl2)(void *self, void *a1, s32 a2, f32 s, f32 a4);
#if !defined(__mips__)
static __attribute__((unused)) void av1_s8wh_noop_v0(void *self) { (void)self; }
static __attribute__((unused)) void av1_s8wh_noop_v1i(void *self, s32 a1) { (void)self; (void)a1; }
static __attribute__((unused)) void av1_s8wh_noop_v1p(void *self, void *a1) { (void)self; (void)a1; }
static __attribute__((unused)) s32 av1_s8wh_noop_i2p(void *self, void *p1, void *p2) { (void)self; (void)p1; (void)p2; return 0; }
static __attribute__((unused)) f32 av1_s8wh_noop_f1u128(void *self, av1_s8wh_u128 a1) { (void)self; (void)a1; return 0.0f; }
static __attribute__((unused)) void * av1_s8wh_noop_sl1(void *self, void *a1, u32 a2, f32 s, f32 a4) { (void)self; (void)a1; (void)a2; (void)s; (void)a4; return NULL; }
static __attribute__((unused)) void * av1_s8wh_noop_sl2(void *self, void *a1, s32 a2, f32 s, f32 a4) { (void)self; (void)a1; (void)a2; (void)s; (void)a4; return NULL; }
static __attribute__((unused)) inline Av1S8whVtV0 av1_s8wh_rdfn_v0(const void *vt, s32 o) { Av1S8whVtV0 fn; if (vt == NULL) { return av1_s8wh_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v0; }
static __attribute__((unused)) inline Av1S8whVtV1I av1_s8wh_rdfn_v1i(const void *vt, s32 o) { Av1S8whVtV1I fn; if (vt == NULL) { return av1_s8wh_noop_v1i; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1i; }
static __attribute__((unused)) inline Av1S8whVtV1P av1_s8wh_rdfn_v1p(const void *vt, s32 o) { Av1S8whVtV1P fn; if (vt == NULL) { return av1_s8wh_noop_v1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1p; }
static __attribute__((unused)) inline Av1S8whVtI2P av1_s8wh_rdfn_i2p(const void *vt, s32 o) { Av1S8whVtI2P fn; if (vt == NULL) { return av1_s8wh_noop_i2p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i2p; }
static __attribute__((unused)) inline Av1S8whVtF1U128 av1_s8wh_rdfn_f1u128(const void *vt, s32 o) { Av1S8whVtF1U128 fn; if (vt == NULL) { return av1_s8wh_noop_f1u128; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_f1u128; }
static __attribute__((unused)) inline Av1S8whVtSl1 av1_s8wh_rdfn_sl1(const void *vt, s32 o) { Av1S8whVtSl1 fn; if (vt == NULL) { return av1_s8wh_noop_sl1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_sl1; }
static __attribute__((unused)) inline Av1S8whVtSl2 av1_s8wh_rdfn_sl2(const void *vt, s32 o) { Av1S8whVtSl2 fn; if (vt == NULL) { return av1_s8wh_noop_sl2; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_sl2; }
#define AV1_VCALL_V0(vt, o) (av1_s8wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1I(vt, o) (av1_s8wh_rdfn_v1i((vt), (o)))
#define AV1_VCALL_V1P(vt, o) (av1_s8wh_rdfn_v1p((vt), (o)))
#define AV1_VCALL_I2P(vt, o) (av1_s8wh_rdfn_i2p((vt), (o)))
#define AV1_VCALL_F1U128(vt, o) (av1_s8wh_rdfn_f1u128((vt), (o)))
#define AV1_VCALL_SL1(vt, o) (av1_s8wh_rdfn_sl1((vt), (o)))
#define AV1_VCALL_SL2(vt, o) (av1_s8wh_rdfn_sl2((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o) AV1_VCALL((vt), (o), Av1S8whVtV0)
#define AV1_VCALL_V1I(vt, o) AV1_VCALL((vt), (o), Av1S8whVtV1I)
#define AV1_VCALL_V1P(vt, o) AV1_VCALL((vt), (o), Av1S8whVtV1P)
#define AV1_VCALL_I2P(vt, o) AV1_VCALL((vt), (o), Av1S8whVtI2P)
#define AV1_VCALL_F1U128(vt, o) AV1_VCALL((vt), (o), Av1S8whVtF1U128)
#define AV1_VCALL_SL1(vt, o) AV1_VCALL((vt), (o), Av1S8whVtSl1)
#define AV1_VCALL_SL2(vt, o) AV1_VCALL((vt), (o), Av1S8whVtSl2)
#endif
#define AV1_TV1P(obj, vo, so, a1)      AV1_VCALL_V1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TI2P(obj, vo, so, a1, a2)  AV1_VCALL_I2P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2))

extern void *av1_s8wh_c2_002be150(const u8 *self, s32 idx, u8 *flag);
extern void *av1_s8wh_c_0021d208(s32 sz);
extern void av1_s8wh_c_0021d2b8(void *p);
extern void av1_s8wh_c_0021d348(void *p);
extern void av1_s8wh_c_0021f1c8(void *p, void *a1);
extern void *av1_s8wh_c_0021f320(void *p);
extern void av1_s8wh_c_0021f390(void *a0, void *a1);
extern void av1_s8wh_c_00257e78(void *p);
extern void av1_s8wh_c_002979e0(void *a0, void *a1, void *a2, s32 a3);
extern void av1_s8wh_c_002a08b0(void);
extern void av1_s8wh_c_002a0cf8(void);
extern s32 av1_s8wh_c_002a2980(void *p);
extern void av1_s8wh_c_002aa0b8(u32 h);
extern void av1_s8wh_c_002b79a8(void *p);
extern void *av1_s8wh_c_002b8128(const void *a0, s32 a1, void *a2, s32 a3, s32 a4);
extern void av1_s8wh_c_002b8758(void *p, s32 a1, s32 a2, s32 a3);
extern void av1_s8wh_c_002b88a8(void *p, s32 a1, s32 a2);
extern s32 av1_s8wh_c_002be098(const u8 *self, s32 idx);
extern void av1_s8wh_c_002c0568(void *p, void *out);
extern s32 av1_s8wh_c_002c0900(void *p, void *ctx, const char *s);
extern void av1_s8wh_c_002c1858(void *p, f32 f);
extern void *av1_s8wh_c_002c2328(s32 a0, void *a1);
extern f32 av1_s8wh_c_002c3378(f32 f);
extern s32 av1_s8wh_c_002c73f8(void *a0, void *a1, const char *s, s32 sz);
extern s32 av1_s8wh_c_002c7880(void *a0, s32 n);
extern s32 av1_s8wh_c_002c7bb0(void *a0);
extern void av1_s8wh_c_002c7d48(void *p);
extern s32 av1_s8wh_c_002ca898(void *a0);
extern s32 av1_s8wh_c_002caa48(void *a0, const char *s, s32 sz);
extern s32 av1_s8wh_c_002caa70(void *a0, s32 n);
extern void av1_s8wh_c_002cba20(void *p);
extern f32 av1_s8wh_c_002d27e8(void *a0, void *a1, void *a2);
extern void *av1_s8wh_c_002db498(void *a0);
extern void av1_s8wh_c_002dba68(void *a0, void *a1, void *a2, s32 a3);
extern s32 av1_s8wh_c_002dc598(void *self);
extern void av1_s8wh_c_002dd390(void *self);
extern void av1_s8wh_c_0032d568(void);
extern s32 av1_s8wh_c_0036dfa0(void *a0);
extern s32 av1_s8wh_c_0036e400(s32 a0, void *a1, void *a2);
extern s32 av1_s8wh_c_0036e538(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_s8wh_c_0036e8a0(s32 a0, s32 a1);
extern s32 av1_s8wh_c_00380bf0(const void *a, const void *b, s32 n);
extern void av1_s8wh_c_00380e38(void *dst, s32 val, s32 len);
extern void av1_s8wh_c_00383290(void *p);
extern s32 av1_s8wh_c_00385390(const void *a, const void *b, s32 n);
extern f32 av1_s8wh_g_0042a260;
extern f32 av1_s8wh_g_0042a2bc;
extern u8 av1_s8wh_g_00440d10[];
extern u8 av1_s8wh_g_00440f30[];
extern void *av1_s8wh_g_00440fa8;
extern u8 av1_s8wh_g_00441308[];
extern u8 av1_s8wh_g_00441550[];
extern const char av1_s8wh_str_0042a0c0[];

void av1_s8wh_002ff428(u8 *self, s32 idx)
{
    u8 flag[16];
    s32 a = av1_s8wh_c_002be098(self, idx);
    s32 b = av1_s8wh_c_002be098(self, idx);
    u8 *obj = (u8 *)av1_s8wh_c2_002be150(self, idx, flag);
    av1_s8wh_c_002b8128(self, a, obj, 38, 1);
    if (b != 0xffff) {
        av1_s8wh_c_002b8758(self, a, b & 0xffff, 1);
        av1_s8wh_c_002b88a8(self, a, 1);
    }
    if (flag[0] != 0U) {
        av1_s8wh_c_00383290(obj);
    }
}

void av1_s8wh_0030b6b0(void *self, void *a1, void *a2)
{
    if (av1_s8wh_c_002c0900(a2, self, (const char *)a1) != 0) {
        av1_s8wh_c_002c0568(AV1_RD_PTR(self, 0x0), AV1_OFF(self, 0x10));
    } else {
        AV1_WR_PTR32(self, 0x0, NULL);
    }
}

void av1_s8wh_0030d238(void *self)
{
    if (AV1_RD_U8(self, 0x286) != 0U) {
        void *p;
        av1_s8wh_c_0032d568();
        AV1_WR_U128(self, 0x530, AV1_RD_U128(self, 0x40));
        AV1_WR_U128(self, 0x540, AV1_RD_U128(self, 0x80));
        AV1_WR_U8(self, 0x523, AV1_RD_U8(self, 0x522));
        p = AV1_RD_PTR(self, 0x550);
        if (p != NULL) {
            AV1_WR_F32(p, 0x4c, AV1_RD_F32(p, 0x48));
        }
    }
}

s32 av1_s8wh_002a0528(u32 handle, const Av1S8whVec3 *v)
{
    u8 *g = av1_s8wh_g_00441308;
    u8 *obj = AV1_RD_PTR(g, 0x4) + ((handle & 0xffffU) << 7);
    if (AV1_RD_U32(obj, 0x50) != handle) {
        return 0;
    }
    if (av1_s8wh_c_00380bf0(AV1_OFF(obj, 40), v, 12) != 0) {
        AV1_CPY_VEC3(AV1_OFF(obj, 40), v);
        AV1_WR_U8(g, 0x4c, 1U);
    }
    return 1;
}

void av1_s8wh_002a06f0(void)
{
    u8 *g = av1_s8wh_g_00441308;
    u8 *s0;
    u8 *s1 = AV1_RD_PTR(g, 0x14);
    u8 *s2;
    if (s1 != NULL) {
        s2 = AV1_OFF(g, 0x14);
        do {
            s0 = s1;
            s1 = AV1_RD_PTR(s1, 0x0);
            if ((AV1_RD_U32(s0, 0x10) & 4U) != 0U) {
                av1_s8wh_c_00257e78(AV1_OFF(s0, 0x10));
                av1_s8wh_c_0021f1c8(s2, s0);
                av1_s8wh_c_0021f390(AV1_OFF(s2, 0xc), s0);
            }
        } while (s1 != NULL);
    }
    av1_s8wh_c_002a08b0();
    av1_s8wh_c_002a0cf8();
}

void *av1_s8wh_002a2d78(u16 a0)
{
    u8 *s1 = av1_s8wh_g_00440d10 + 0xc0;
    u8 *s0 = (u8 *)av1_s8wh_c_0021f320(s1);
    u8 *base;
    u16 gen;
    if (s0 == NULL) {
        return NULL;
    }
    AV1_WR_U32(s0, 0x4, 0U);
    base = s1 - 192;
    AV1_WR_S16(s0, 0x0, (s16)((Av1S8whItem304 *)s0 - (Av1S8whItem304 *)AV1_RD_PTR(base, 0xbc)));
    gen = AV1_RD_U16(base, 0xfc);
    AV1_WR_U16(base, 0xfc, (u16)(gen + 1U));
    AV1_WR_U16(s0, 0x2, gen);
    if (AV1_RD_S32(s0, 0x0) == 0) {
        gen = AV1_RD_U16(base, 0xfc);
        AV1_WR_U16(base, 0xfc, (u16)(gen + 1U));
        AV1_WR_U16(s0, 0x2, gen);
    }
    AV1_WR_U16(s0, 0xc4, a0);
    av1_s8wh_c_0021f390(s1 + 12, s0);
    return s0;
}

void *av1_s8wh_002aedc0(void)
{
    u8 *s1 = av1_s8wh_g_00440f30 + 4;
    u8 *s0 = (u8 *)av1_s8wh_c_0021f320(s1);
    u8 *a0;
    u16 gen;
    if (s0 == NULL) {
        return NULL;
    }
    av1_s8wh_c_00380e38(s0, 0, 2416);
    a0 = s1 - 4;
    AV1_WR_S16(s0, 0x4, (s16)((Av1S8whItem2416 *)s0 - (Av1S8whItem2416 *)AV1_RD_PTR(s1, -4)));
    gen = AV1_RD_U16(a0, 0x1c);
    AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
    AV1_WR_U16(s0, 0x6, gen);
    if (AV1_RD_S32(s0, 0x4) == 0) {
        gen = AV1_RD_U16(a0, 0x1c);
        AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
        AV1_WR_U16(s0, 0x6, gen);
    }
    return s0;
}

s32 av1_s8wh_002c3028(void *self, void *a1, void *a2, f32 f)
{
    void *res;
    if (AV1_TI2P(self, 0x18, 0x10, a2, NULL) == 0) {
        return 0;
    }
    {
        const u8 *vt = AV1_RD_CPTR(self, 0x18) + 0x20;
        u8 *sub = AV1_OFF(self, AV1_RD_S16(vt, 0));
        f32 s = av1_s8wh_c_002c3378(f);
        res = AV1_VCALL_SL1(vt, 4)(sub, a1, AV1_RD_U32(self, 0x0), s, AV1_RD_F32(self, 0x4));
    }
    if (res == NULL) {
        return 0;
    }
    AV1_TV1P(self, 0x18, 0x18, a2);
    AV1_WR_PTR32(self, 0x8, res);
    return 1;
}

s32 av1_s8wh_002c3100(void *self, void *a1, void *a2, f32 f)
{
    void *res;
    if (AV1_TI2P(self, 0x18, 0x10, a2, NULL) == 0) {
        return 0;
    }
    {
        const u8 *vt = AV1_RD_CPTR(self, 0x18) + 0x20;
        u8 *sub = AV1_OFF(self, AV1_RD_S16(vt, 0));
        f32 s = av1_s8wh_c_002c3378(f);
        res = AV1_VCALL_SL2(vt, 4)(sub, a1, 0, s, AV1_RD_F32(self, 0x4));
    }
    if (res == NULL) {
        return 0;
    }
    AV1_TV1P(self, 0x18, 0x18, a2);
    AV1_WR_PTR32(self, 0x8, res);
    return 1;
}

s32 av1_s8wh_002c70b0(void *a0, void *a1, void *a2, void *a3, void *t0)
{
    u32 buf[14];
    s32 err;
    buf[0] = (u32)(av1_s8wh_uptr)a2;
    buf[1] = (u32)(av1_s8wh_uptr)a3;
    buf[3] = (u32)(av1_s8wh_uptr)a0;
    buf[4] = AV1_RD_U32(a1, 0x0);
    buf[8] = 0U;
    buf[9] = 0U;
    buf[10] = 0U;
    err = av1_s8wh_c_002c73f8(buf, t0, av1_s8wh_str_0042a0c0, 56);
    if (err != 0) {
        return err;
    }
    err = av1_s8wh_c_002c7880(buf, 4);
    if (err != 1) {
        av1_s8wh_c_002c7bb0(buf);
        return (err != 0) ? err : -5;
    }
    AV1_WR_U32(a1, 0x0, buf[5]);
    return av1_s8wh_c_002c7bb0(buf);
}

s32 av1_s8wh_002cdb38(void *a0, void *a1, void *a2, void *a3)
{
    u32 buf[14];
    s32 err;
    buf[0] = (u32)(av1_s8wh_uptr)a2;
    buf[1] = (u32)(av1_s8wh_uptr)a3;
    buf[3] = (u32)(av1_s8wh_uptr)a0;
    buf[4] = AV1_RD_U32(a1, 0x0);
    buf[8] = 0U;
    buf[9] = 0U;
    err = av1_s8wh_c_002caa48(buf, av1_s8wh_str_0042a0c0, 56);
    if (err != 0) {
        return err;
    }
    err = av1_s8wh_c_002caa70(buf, 4);
    if (err != 1) {
        av1_s8wh_c_002ca898(buf);
        return (err != 0) ? err : -5;
    }
    AV1_WR_U32(a1, 0x0, buf[5]);
    return av1_s8wh_c_002ca898(buf);
}

s32 av1_s8wh_002d5128(void *self, av1_s8wh_u128 q)
{
    f32 best = av1_s8wh_g_0042a2bc;
    s32 best_idx = 0;
    s32 i;
    for (i = 0; i < AV1_RD_S32(self, 0x18); i++) {
        f32 d = av1_s8wh_c_002d27e8(self, AV1_RD_PTR(self, 0x1c) + (i << 4), &q);
        if (d < best) {
            best = d;
            best_idx = i;
        }
    }
    return best_idx;
}

void av1_s8wh_002fd6d8(void *self, s32 count)
{
    void *old = AV1_RD_PTR(self, 0x2c);
    s32 i;
    if (old != NULL) {
        av1_s8wh_c_0021d348(old);
    }
    AV1_WR_PTR32(self, 0x2c, av1_s8wh_c_0021d208(count * 12));
    for (i = 0; i < count; i++) {
        ((Av1S8whVec3 *)AV1_RD_PTR(self, 0x2c))[i].x = 0U;
        ((Av1S8whVec3 *)AV1_RD_PTR(self, 0x2c))[i].y = 0U;
        ((Av1S8whVec3 *)AV1_RD_PTR(self, 0x2c))[i].z = 1.0f;
    }
}

void av1_s8wh_002a2c40(void *a0)
{
    s32 id = -1;
    u8 *s0;
    if (a0 != NULL) {
        id = av1_s8wh_c_002a2980(a0);
        if (id == 3) {
            return;
        }
    }
    s0 = AV1_RD_PTR(av1_s8wh_g_00440d10, 0xcc);
    if (s0 != NULL) {
        do {
            u8 *cur = s0;
            s0 = AV1_RD_PTR(cur, 0xc0);
            if (a0 == NULL || AV1_RD_S32(cur, 0x8) == id) {
                av1_s8wh_c_002aa0b8(AV1_RD_U32(cur, 0x0));
            }
        } while (s0 != NULL);
    }
}

void av1_s8wh_002a2cd0(u16 a0, void *a1)
{
    s32 id = -1;
    u8 *s0;
    if (a1 != NULL) {
        id = av1_s8wh_c_002a2980(a1);
        if (id == 3) {
            return;
        }
    }
    s0 = AV1_RD_PTR(av1_s8wh_g_00440d10, 0xcc);
    if (s0 != NULL) {
        do {
            u8 *cur = s0;
            s0 = AV1_RD_PTR(cur, 0xc0);
            if (AV1_RD_U16(cur, 0xc4) == a0 && (a1 == NULL || AV1_RD_S32(cur, 0x8) == id)) {
                av1_s8wh_c_002aa0b8(AV1_RD_U32(cur, 0x0));
            }
        } while (s0 != NULL);
    }
}

void av1_s8wh_002b4460(void *a0)
{
    s32 id = -1;
    u8 *s0;
    if (a0 != NULL) {
        id = av1_s8wh_c_002a2980(a0);
        if (id == 3) {
            return;
        }
    }
    s0 = AV1_RD_PTR(av1_s8wh_g_00441550, 0xc);
    if (s0 != NULL) {
        do {
            u8 *cur = s0;
            s0 = AV1_RD_PTR(cur, 0x4);
            if (a0 == NULL || AV1_RD_S32(cur, 0xc) == id) {
                av1_s8wh_c_002b79a8(cur);
            }
        } while (s0 != NULL);
    }
}

s32 av1_s8wh_002c0900(void *self, void **out, const char *name)
{
    s32 i;
    if (self != NULL) {
        *out = AV1_RD_PTR(self, 0xc);
        for (i = 0; i < (s32)AV1_RD_U16(self, 0x0); i++) {
            if (av1_s8wh_c_00385390(name, AV1_RD_PTR(*out, 0xd8) + 176, 16) == 0) {
                return 1;
            }
            *out = (u8 *)*out + 224;
        }
    }
    *out = NULL;
    return 0;
}

s32 av1_s8wh_002c76e8(void *self)
{
    u8 *s0;
    s32 mode;
    if (self == NULL) {
        return -2;
    }
    s0 = AV1_RD_PTR(self, 0x1c);
    if (s0 == NULL || AV1_RD_PTR(self, 0x20) == NULL || AV1_RD_PTR(self, 0x24) == NULL) {
        return -2;
    }
    AV1_WR_U32(self, 0x14, 0U);
    AV1_WR_S32(self, 0x2c, 2);
    AV1_WR_U32(self, 0x8, 0U);
    AV1_WR_U32(self, 0x18, 0U);
    AV1_WR_U32(s0, 0x14, 0U);
    AV1_WR_PTR32(s0, 0x10, AV1_RD_PTR(s0, 0x8));
    if (AV1_RD_S32(s0, 0x18) < 0) {
        AV1_WR_S32(s0, 0x18, 0);
    }
    mode = (AV1_RD_S32(s0, 0x18) != 0) ? 113 : 42;
    AV1_WR_S32(s0, 0x4, mode);
    AV1_WR_S32(self, 0x30, 1);
    AV1_WR_U32(s0, 0x20, 0U);
    av1_s8wh_c_002cba20(s0);
    av1_s8wh_c_002c7d48(s0);
    return 0;
}

void av1_s8wh_002d69d0(void *self)
{
    f32 x;
    f32 y;
    if (AV1_RD_U8(self, 0x6d) == 0U) {
        return;
    }
    x = AV1_RD_U8(self, 0x6c) != 0U ? AV1_RD_F32(self, 0x2c) : 0.0f;
    if (x < -0.5f) {
        AV1_WR_U8(self, 0x3, 1U);
    }
    x = AV1_RD_U8(self, 0x6c) != 0U ? AV1_RD_F32(self, 0x2c) : 0.0f;
    if (0.5f < x) {
        AV1_WR_U8(self, 0x7, 1U);
    }
    y = AV1_RD_U8(self, 0x6c) != 0U ? AV1_RD_F32(self, 0x30) : 0.0f;
    if (y < -0.5f) {
        AV1_WR_U8(self, 0x5, 1U);
    }
    y = AV1_RD_U8(self, 0x6c) != 0U ? AV1_RD_F32(self, 0x30) : 0.0f;
    if (0.5f < y) {
        AV1_WR_U8(self, 0x9, 1U);
    }
}

void av1_s8wh_003215f0(void *self)
{
    s32 cnt = 0;
    s32 i;
    if (AV1_RD_U32(self, 0x8) != 0U) {
        AV1_WR_U32(self, 0x40, AV1_RD_U32(self, 0x8));
        cnt = 1;
    }
    for (i = 0; i < 2; i++) {
        u32 v = AV1_RD_U32(self, 0x38 + i * 4);
        if (v != 0U && v != AV1_RD_U32(self, 0x8)) {
            AV1_WR_U32(self, 0x40 + cnt * 4, v);
            cnt++;
        }
    }
    while (cnt < 3) {
        AV1_WR_U32(self, 0x40 + cnt * 4, 0U);
        cnt++;
    }
}

void *av1_s8wh_002d30f0(void *self, av1_s8wh_u128 a1, u32 mask)
{
    void *ret = NULL;
    f32 best = av1_s8wh_g_0042a260;
    s32 i;
    for (i = 0; i < 32; i++) {
        u8 *entry = (u8 *)PS2_PTR(((Av1S8whArr8 *)self)->entries[i]);
        if (entry != NULL && (mask & AV1_RD_U32(entry, 0x4)) != 0U) {
            u8 *cur = AV1_RD_PTR(entry, 0xc);
            while (cur != NULL) {
                u8 *obj = AV1_RD_PTR(cur, 0x0);
                if (AV1_RD_U8(obj, 0x0) == 0U) {
                    const u8 *vt = AV1_RD_CPTR(obj, 0x14);
                    f32 d = AV1_VCALL_F1U128(vt, 0x2c)(obj + AV1_RD_S16(vt, 0x28), a1);
                    if (d < best) {
                        ret = AV1_RD_PTR(cur, 0x0);
                        best = d;
                    }
                }
                cur = AV1_RD_PTR(cur, 0x4);
            }
        }
    }
    return ret;
}

void av1_s8wh_002d3278(void *self, u32 flags)
{
    u8 *s0;
    if (AV1_RD_PTR(self, 0x0) != NULL) {
        av1_s8wh_c_0021d348(AV1_RD_PTR(self, 0x0));
    }
    s0 = AV1_RD_PTR(self, 0xc);
    if (s0 != NULL) {
        do {
            u8 *a2 = AV1_RD_PTR(s0, 0x0);
            u8 *s1 = AV1_RD_PTR(s0, 0x4);
            if (a2 != NULL) {
                const u8 *vt = AV1_RD_CPTR(a2, 0x14);
                AV1_VCALL_V1I(vt, 0xc)(a2 + AV1_RD_S16(vt, 0x8), 3);
            }
            av1_s8wh_c_0021d2b8(s0);
            s0 = s1;
        } while (s0 != NULL);
    }
    if ((flags & 1U) != 0U) {
        av1_s8wh_c_0021d2b8(self);
    }
}

s32 av1_s8wh_002d91d8(void *self, s32 idx)
{
    s32 dummy;
    s32 val;
    Av1S8whArr1c *arr = (Av1S8whArr1c *)self;
    if (AV1_RD_U8(self, 0x0) == 0U) {
        return 12;
    }
    val = av1_s8wh_c_0036e538(idx, 0, 0, 0, 0);
    if (val != 0) {
        arr->vals[idx] = 11U;
        return 11;
    }
    while (av1_s8wh_c_0036e400(1, &dummy, &val) == 0) {
    }
    if (val < -9) {
        arr->vals[idx] = 1U;
        return 1;
    }
    arr->vals[idx] = 0U;
    return 0;
}

s32 av1_s8wh_002d92d8(void *self, s32 idx)
{
    s32 dummy;
    s32 val;
    Av1S8whArr1c *arr = (Av1S8whArr1c *)self;
    if (AV1_RD_U8(self, 0x0) == 0U) {
        return 12;
    }
    val = av1_s8wh_c_0036e8a0(idx, 0);
    if (val != 0) {
        arr->vals[idx] = 11U;
        return 11;
    }
    while (av1_s8wh_c_0036e400(1, &dummy, &val) == 0) {
    }
    if (val < 0) {
        arr->vals[idx] = 6U;
        return 6;
    }
    arr->vals[idx] = 0U;
    return 0;
}

s32 av1_s8wh_002d9f78(void *self, s32 idx, void *a2)
{
    s32 dummy;
    s32 val = av1_s8wh_c_0036dfa0(a2);
    Av1S8whArr1c *arr = (Av1S8whArr1c *)self;
    if (val != 0) {
        arr->vals[idx] = 11U;
        return 11;
    }
    while (av1_s8wh_c_0036e400(1, &dummy, &val) == 0) {
    }
    if (val < -9) {
        arr->vals[idx] = 1U;
        return 1;
    }
    if (val == -4) {
        arr->vals[idx] = 11U;
        return 11;
    }
    if (val == -2) {
        arr->vals[idx] = 3U;
        return 3;
    }
    return 0;
}

s32 av1_s8wh_002dc4a0(void *self)
{
    s32 i;
    if (av1_s8wh_c_002dc598(self) == 0) {
        return 0;
    }
    if (AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0xc) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(self, 0xa4), 0x174, av1_s8wh_c_002c2328(7, AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0xc)));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR(self, 0xa4), 0x174, NULL);
    }
    AV1_WR_PTR32(self, 0xbc, av1_s8wh_c_002db498(AV1_RD_PTR(self, 0xa4)));
    {
        const u8 *vt = AV1_RD_CPTR(self, 0x30);
        AV1_VCALL_V0(vt, 0x9c)(AV1_OFF(self, AV1_RD_S16(vt, 0x98)));
    }
    for (i = 0; i < 4; i++) {
        av1_s8wh_c_002c1858(AV1_RD_PTR(self, 0xa4) + 0x108 + i * 20, 1.0f);
    }
    for (i = 0; i < 4; i++) {
        ((Av1S8whArrF0 *)AV1_RD_PTR(self, 0xa4))->vals[i] = 0U;
    }
    AV1_WR_U32(self, 0x108, 0U);
    AV1_WR_U32(self, 0x10c, 0U);
    av1_s8wh_c_002dd390(self);
    AV1_WR_U32(self, 0x168, 0U);
    AV1_WR_U32(self, 0x16c, 0U);
    AV1_WR_U32(self, 0x170, AV1_RD_U32(AV1_RD_PTR(self, 0xa4), 0xa0));
    return 1;
}

s32 av1_s8wh_002ddd98(void *self, void *a1, void *a2)
{
    u8 *a2_0;
    if (AV1_RD_U8(self, 0xb4) == 0U) {
        return 0;
    }
    a2_0 = AV1_RD_PTR(self, 0xbc);
    if (a2_0 == NULL || AV1_RD_PTR(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x94), 0xc) != av1_s8wh_g_00440fa8) {
        u8 *c0 = AV1_RD_PTR(self, 0xc0);
        if (c0 == NULL || AV1_RD_U8(c0, 0x10) == 0U) {
            return 0;
        }
    }
    if (a2_0 != NULL) {
        av1_s8wh_c_002dba68(a2_0, a1, a2, 0);
    }
    if (AV1_RD_PTR(self, 0xc0) != NULL) {
        av1_s8wh_c_002979e0(AV1_RD_PTR(self, 0xc0), a1, a2, AV1_RD_PTR(self, 0xbc) != NULL);
    }
    return 1;
}

void av1_s8wh_002df488(void *a0, void *a1, void *a2)
{
    if (AV1_RD_PTR(a0, 0x4) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x4), 0x8, AV1_RD_PTR(a0, 0x8));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x0), 0xa8, AV1_RD_PTR(a0, 0x8));
    }
    if (AV1_RD_PTR(a0, 0x8) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x8), 0x4, AV1_RD_PTR(a0, 0x4));
    }
    if (AV1_RD_PTR(a0, 0x10) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x10), 0x14, AV1_RD_PTR(a0, 0x14));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0xc), 0x0, AV1_RD_PTR(a0, 0x14));
    }
    if (AV1_RD_PTR(a0, 0x14) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x14), 0x10, AV1_RD_PTR(a0, 0x10));
    }
    AV1_WR_PTR32(a0, 0x4, NULL);
    {
        void *head = AV1_RD_PTR(AV1_RD_PTR(a0, 0x0), 0xa8);
        AV1_WR_PTR32(a0, 0x8, head);
        if (head != NULL) {
            AV1_WR_PTR32(head, 0x4, a0);
        }
    }
    AV1_WR_PTR32(AV1_RD_PTR(a0, 0x0), 0xa8, a0);
    AV1_WR_PTR32(a0, 0xc, a1);
    AV1_WR_PTR32(a0, 0x10, a2);
    if (a2 == NULL) {
        AV1_WR_PTR32(a0, 0x14, AV1_RD_PTR(a1, 0x0));
        AV1_WR_PTR32(a1, 0x0, a0);
    } else {
        AV1_WR_PTR32(a0, 0x14, AV1_RD_PTR(a2, 0x14));
        AV1_WR_PTR32(a2, 0x14, a0);
    }
    if (AV1_RD_PTR(a0, 0x14) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR(a0, 0x14), 0x10, a0);
    }
}
