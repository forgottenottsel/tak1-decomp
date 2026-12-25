#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / HUD tak1_s8_world_snas3 (-G0 -snas -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
static __inline__ f32 av1_s8wh_sqrtf(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
typedef struct { s32 a; f32 b; f32 c; } Av1S8whItem12;
typedef struct { u8 pad[128]; } Av1S8whItem128;
typedef struct { u8 pad[176]; } Av1S8whItem176;
typedef struct { u8 pad[208]; } Av1S8whItem208;
typedef struct { u8 b[16]; } Av1S8whBlk16;
typedef struct { u8 b[24]; } Av1S8whBlk24;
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
#define AV1_CPY_BLK16(d, s)   (*(Av1S8whBlk16 *)(d) = *(const Av1S8whBlk16 *)(s))
#define AV1_CPY_BLK24(d, s)   (*(Av1S8whBlk24 *)(d) = *(const Av1S8whBlk24 *)(s))
#else
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
static __attribute__((unused)) inline f32 av1_s8wh_sqrtf(f32 a) { return sqrtf(a); }
typedef struct { s32 a; f32 b; f32 c; } Av1S8whItem12;
typedef struct { u8 pad[128]; } Av1S8whItem128;
typedef struct { u8 pad[176]; } Av1S8whItem176;
typedef struct { u8 pad[208]; } Av1S8whItem208;
typedef struct { u8 b[16]; } Av1S8whBlk16;
typedef struct { u8 b[24]; } Av1S8whBlk24;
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
static __attribute__((unused)) inline void av1_s8wh_cpy_blk16(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, sizeof(Av1S8whBlk16)); } }
static __attribute__((unused)) inline void av1_s8wh_cpy_blk24(void *d, const void *s) { if (d != NULL && s != NULL) { memcpy(d, s, sizeof(Av1S8whBlk24)); } }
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
#define AV1_CPY_BLK16(d, s)   av1_s8wh_cpy_blk16((d), (s))
#define AV1_CPY_BLK24(d, s)   av1_s8wh_cpy_blk24((d), (s))
#endif

typedef void (*Av1S8whVtV1I)(void *self, s32 a1);
typedef void (*Av1S8whVtV1F)(void *self, f32 f);
typedef s32 (*Av1S8whVtI1P)(void *self, void *p1);
typedef s32 (*Av1S8whVtI2P)(void *self, void *p1, void *p2);
typedef f32 (*Av1S8whVtF1Q)(void *self, av1_s8wh_u128 q);
#if !defined(__mips__)
static __attribute__((unused)) void av1_s8wh_noop_v1i(void *self, s32 a1) { (void)self; (void)a1; }
static __attribute__((unused)) void av1_s8wh_noop_v1f(void *self, f32 f) { (void)self; (void)f; }
static __attribute__((unused)) s32 av1_s8wh_noop_i1p(void *self, void *p1) { (void)self; (void)p1; return 0; }
static __attribute__((unused)) s32 av1_s8wh_noop_i2p(void *self, void *p1, void *p2) { (void)self; (void)p1; (void)p2; return 0; }
static __attribute__((unused)) f32 av1_s8wh_noop_f1q(void *self, av1_s8wh_u128 q) { (void)self; (void)q; return 0.0f; }
static __attribute__((unused)) inline Av1S8whVtV1I av1_s8wh_rdfn_v1i(const void *vt, s32 o) { Av1S8whVtV1I fn; if (vt == NULL) { return av1_s8wh_noop_v1i; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1i; }
static __attribute__((unused)) inline Av1S8whVtV1F av1_s8wh_rdfn_v1f(const void *vt, s32 o) { Av1S8whVtV1F fn; if (vt == NULL) { return av1_s8wh_noop_v1f; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1f; }
static __attribute__((unused)) inline Av1S8whVtI1P av1_s8wh_rdfn_i1p(const void *vt, s32 o) { Av1S8whVtI1P fn; if (vt == NULL) { return av1_s8wh_noop_i1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i1p; }
static __attribute__((unused)) inline Av1S8whVtI2P av1_s8wh_rdfn_i2p(const void *vt, s32 o) { Av1S8whVtI2P fn; if (vt == NULL) { return av1_s8wh_noop_i2p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i2p; }
static __attribute__((unused)) inline Av1S8whVtF1Q av1_s8wh_rdfn_f1q(const void *vt, s32 o) { Av1S8whVtF1Q fn; if (vt == NULL) { return av1_s8wh_noop_f1q; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_f1q; }
#define AV1_VCALL_V1I(vt, o) (av1_s8wh_rdfn_v1i((vt), (o)))
#define AV1_VCALL_V1F(vt, o) (av1_s8wh_rdfn_v1f((vt), (o)))
#define AV1_VCALL_I1P(vt, o) (av1_s8wh_rdfn_i1p((vt), (o)))
#define AV1_VCALL_I2P(vt, o) (av1_s8wh_rdfn_i2p((vt), (o)))
#define AV1_VCALL_F1Q(vt, o) (av1_s8wh_rdfn_f1q((vt), (o)))
#else
#define AV1_VCALL_V1I(vt, o) AV1_VCALL((vt), (o), Av1S8whVtV1I)
#define AV1_VCALL_V1F(vt, o) AV1_VCALL((vt), (o), Av1S8whVtV1F)
#define AV1_VCALL_I1P(vt, o) AV1_VCALL((vt), (o), Av1S8whVtI1P)
#define AV1_VCALL_I2P(vt, o) AV1_VCALL((vt), (o), Av1S8whVtI2P)
#define AV1_VCALL_F1Q(vt, o) AV1_VCALL((vt), (o), Av1S8whVtF1Q)
#endif
#define AV1_TV1I(obj, vo, so, a1)      AV1_VCALL_V1I(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1))
#define AV1_TI2P(obj, vo, so, a1, a2)  AV1_VCALL_I2P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2))
#define AV1_TF1Q(obj, vo, so, q)       AV1_VCALL_F1Q(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (q))

extern void av1_s8wh_c_0021d098(void *p);
extern void av1_s8wh_c_0021f1c8(void *p, void *a1);
extern void *av1_s8wh_c_0021f320(void *p);
extern void av1_s8wh_c_0021f390(void *a0, void *a1);
extern void av1_s8wh_c_0023e918(void *a0, void *a1, void *a2, s32 a3);
extern void av1_s8wh_c_00250410(void *p);
extern void av1_s8wh_c_0025d288(void *p, s32 m);
extern void av1_s8wh_c_00289478(void *p);
extern void av1_s8wh_c_002978a8(void *p);
extern s32 av1_s8wh_c_0029d110(void *p);
extern void av1_s8wh_c_002adda0(void *p);
extern void *av1_s8wh_c_002aedc0(void);
extern s32 av1_s8wh_c_002b3728(void *p);
extern s32 av1_s8wh_c_002b3760(void *p);
extern void av1_s8wh_c_002b3998(void *p, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s8wh_c_002b4460(void *p);
extern void av1_s8wh_c_002b44f0(void *p);
extern void av1_s8wh_c_002bdf98(void *self, s32 idx, s32 val);
extern void av1_s8wh_c_002bdfe0(void *self, s32 idx, f32 val);
extern s32 av1_s8wh_c_002be098(const u8 *self, s32 idx);
extern f32 av1_s8wh_c_002be0f8(const u8 *self, s32 idx);
extern void av1_s8wh_c_002c3920(void *g, u32 cmd, void *buf, s32 a3, void *a4);
extern void av1_s8wh_c_002c3a80(void *g, u32 cmd, void *buf, void *a3, s32 a4);
extern f32 av1_s8wh_c_002d27d0(void *p);
extern void av1_s8wh_c_002d2c28(void *p, const char *s, u32 a2, s32 a3);
extern s32 av1_s8wh_c_002dae10(void *p);
extern void *av1_s8wh_c_002dc1e8(void *self, const void *a1);
extern av1_s8wh_u128 av1_s8wh_c_002dce40(void *p, u8 idx);
extern av1_s8wh_u128 av1_s8wh_c_002dce70(void *p, u8 idx);
extern void av1_s8wh_c_002dcea8(void *p, av1_s8wh_u128 sub);
extern s32 av1_s8wh_c_002f49d8(const u8 *self, s32 a, s32 b);
extern s32 av1_s8wh_c_00313090(void *c8, void *tmp, f32 f0, f32 f1);
extern void av1_s8wh_c_00380c84(void *dst, const void *src, s32 n);
extern void av1_s8wh_c_00380e38(void *dst, s32 val, s32 len);
extern u8 av1_s8wh_g_00440d10[];
extern u8 av1_s8wh_g_00440f30[];
extern u8 av1_s8wh_g_00441148[];
extern u8 av1_s8wh_g_00441308[];
extern u8 av1_s8wh_g_004413d8[];
extern u8 av1_s8wh_g_00441550[];
extern u8 av1_s8wh_g_004442a8[];
extern const char av1_s8wh_str_0042a218[];
extern const u8 av1_s8wh_vt_00412770[];
extern const u8 av1_s8wh_vt_004140d8[];

void av1_s8wh_00306610(const u8 *self, s32 idx) {
    f32 val = av1_s8wh_c_002be0f8(self, idx);
    s32 item = av1_s8wh_c_002be098(self, idx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    const u8 *vt = AV1_RD_CPTR(c, 0x51c);
    u8 *sub = c + 0x4a0;
    AV1_VCALL_I1P(vt, 0x5c)(sub + AV1_RD_S16(vt, 0x58), (void *)(av1_s8wh_uptr)item);
    AV1_WR_F32(sub, 0x10, val);
}

s32 av1_s8wh_002da4c8(u8 *self, u32 a1, void *a2, void *a3) {
    if (AV1_TI2P(self, 0x70, 0x30, a2, a3) == 0) {
        return 0;
    }
    AV1_WR_U32(self, 0x4480, (u32)av1_s8wh_c_002dae10(self) + (a1 >> 1));
    return 1;
}

void av1_s8wh_002dd198(void *self, u8 idx) {
    av1_s8wh_c_002dcea8(self, av1_s8wh_c_002dce40(self, idx));
}

void av1_s8wh_002dd218(void *self, u8 idx) {
    av1_s8wh_c_002dcea8(self, av1_s8wh_c_002dce70(self, idx));
}

void av1_s8wh_002fdcd8(const u8 *self, s32 a1, s32 a2, const u8 *a3) {
    s32 idx = av1_s8wh_c_002f49d8(AV1_RD_PTR(self, 0), a1, a2);
    if (idx >= 0) {
        s32 off = idx * 12;
        u8 *p0 = (u8 *)(off + (av1_s8wh_uptr)AV1_RD_PTR(self, 0x2c));
        u8 *p1;
        u8 *p2;
        AV1_WR_S32(p0, 0, AV1_RD_S32(a3, 0));
        p1 = (u8 *)(off + (av1_s8wh_uptr)AV1_RD_PTR(self, 0x2c));
        AV1_WR_F32(p1, 4, AV1_RD_F32(a3, 4));
        p2 = (u8 *)(off + (av1_s8wh_uptr)AV1_RD_PTR(self, 0x2c));
        AV1_WR_F32(p2, 8, AV1_RD_F32(a3, 8));
    }
}

void av1_s8wh_00306548(const u8 *self, s32 idx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    f32 f = av1_s8wh_c_002be0f8(self, idx);
    const u8 *vt = AV1_RD_CPTR(c, 0x51c);
    u8 *sub = c + 0x4a0;
    AV1_VCALL_V1F(vt, 0x6c)(sub + AV1_RD_S16(vt, 0x68), f);
}

void av1_s8wh_00306708(const u8 *self, s32 idx) {
    f32 f = av1_s8wh_c_002be0f8(self, idx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    const u8 *vt = AV1_RD_CPTR(c, 0x51c);
    u8 *sub = c + 0x4a0;
    AV1_VCALL_V1F(vt, 0x84)(sub + AV1_RD_S16(vt, 0x80), f);
}

void av1_s8wh_003083e0(const u8 *self, s32 idx) {
    const u8 *p = (const u8 *)(av1_s8wh_uptr)av1_s8wh_c_002be098(self, idx);
    const u8 *sub = p + 0x50;
    av1_s8wh_c_002bdfe0((void *)(av1_s8wh_uptr)self, idx, AV1_RD_F32(sub, 8));
    av1_s8wh_c_002bdfe0((void *)(av1_s8wh_uptr)self, idx, AV1_RD_F32(sub, 4));
    av1_s8wh_c_002bdfe0((void *)(av1_s8wh_uptr)self, idx, AV1_RD_F32(p, 0x50));
}

void av1_s8wh_002b3a18(void *a0, void *a1, f32 f0, f32 f1, f32 f2, f32 f3) {
    f32 s2 = (f32)av1_s8wh_c_002b3728(a1) * f2;
    f32 s3 = (f32)av1_s8wh_c_002b3760(a1) * f3;
    av1_s8wh_c_002b3998(a0, f0, f1, s2, s3);
}

void av1_s8wh_002b7ee0(const u8 *self, u8 *dst, f32 t) {
    const u8 *a = self + 0xe8;
    const u8 *b = self + 0xec;
    dst[0] = (u8)(b[0] + (s32)(t * (f32)(a[0] - b[0])));
    dst[1] = (u8)(b[1] + (s32)(t * (f32)(a[1] - b[1])));
    dst[2] = (u8)(b[2] + (s32)(t * (f32)(a[2] - b[2])));
}

u8 *av1_s8wh_002d2a80(u8 *self) {
    s32 i;
    AV1_WR_PTR32(self, 0x98, av1_s8wh_vt_00412770);
    AV1_WR_S32(self, 4, 0);
    for (i = 31; i >= 0; i--) {
        AV1_WR_S32(self, 8 + i * 4, 0);
    }
    AV1_WR_S32(self, 0, 0);
    av1_s8wh_c_002d2c28(self, av1_s8wh_str_0042a218, 0x80000000U, 1);
    AV1_WR_S32(self, 0x88, -1);
    AV1_WR_S32(self, 0x8c, 0);
    AV1_WR_S32(self, 0x90, 0);
    AV1_WR_S32(self, 0x94, 0);
    return self;
}

u8 *av1_s8wh_002edfa0(u8 *self, const u32 *a1) {
    u8 *sub;
    u8 *sub2;
    av1_s8wh_c_002dc1e8(self, a1);
    sub = AV1_OFF(self, 0x190);
    AV1_WR_S32(self, 0x18c, 0);
    AV1_WR_PTR32(self, 0x30, av1_s8wh_vt_004140d8);
    av1_s8wh_c_0023e918(sub, AV1_OFF(self, 0x50), AV1_OFF(self, 0x40), 0);
    AV1_WR_S32(self, 0x1e4, 0);
    sub2 = AV1_OFF(self, 0x1cc);
    AV1_WR_S32(self, 0x1dc, 0);
    AV1_WR_S32(self, 0x1cc, 0);
    AV1_WR_S32(sub2, 0x04, 0);
    AV1_WR_S32(sub2, 0x08, 0);
    AV1_WR_S32(sub2, 0x0c, 0);
    AV1_WR_PTR32(self, 0x2c, sub);
    AV1_WR_S32(self, 0x1b8, 0);
    AV1_WR_S32(self, 0x1bc, 0);
    AV1_WR_S32(self, 0x1c0, 0);
    AV1_WR_U8(self, 0x1c4, 0U);
    AV1_WR_S32(self, 0x180, 0);
    AV1_WR_U8(self, 0x1e0, 0U);
    return self;
}

void av1_s8wh_00302bc8(u8 *self, s32 idx) {
    s32 unused = av1_s8wh_c_002be098(self, idx);
    void *q = (void *)(av1_s8wh_uptr)av1_s8wh_c_002be098(self, idx);
    s32 v = 0;
    (void)unused;
    if (q != NULL) {
        v = av1_s8wh_c_0029d110(q);
    }
    av1_s8wh_c_002bdf98(self, idx, v);
}

void av1_s8wh_003067f8(u8 *self, s32 idx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    u8 *sub = AV1_RD_PTR(c, 0x4a4);
    f32 v = 0.0f;
    if (sub != NULL) {
        f32 a = AV1_TF1Q(sub, 0x14, 0x20, AV1_RD_U128(c, 0x40));
        v = a / av1_s8wh_c_002d27d0(sub);
    }
    av1_s8wh_c_002bdfe0(self, idx, v);
}

void av1_s8wh_00306e38(u8 *self, s32 idx) {
    s32 item = av1_s8wh_c_002be098(self, idx);
    f32 f1 = av1_s8wh_c_002be0f8(self, idx);
    f32 f0 = av1_s8wh_c_002be0f8(self, idx);
    s32 tmp[1];
    tmp[0] = item;
    av1_s8wh_c_002bdf98(self, idx, av1_s8wh_c_00313090(AV1_RD_PTR(self, 0xc8), tmp, f0, f1));
}

void av1_s8wh_0030a340(u8 *self, s32 idx) {
    f32 a = av1_s8wh_c_002be0f8(self, idx);
    f32 b = av1_s8wh_c_002be0f8(self, idx);
    f32 c = av1_s8wh_c_002be0f8(self, idx);
    av1_s8wh_c_002bdfe0(self, idx, av1_s8wh_sqrtf(a * a + b * b + c * c));
}

void av1_s8wh_0030ae00(u8 *self, s32 idx) {
    f32 v[2];
    v[0] = av1_s8wh_c_002be0f8(self, idx);
    v[1] = av1_s8wh_c_002be0f8(self, idx);
    av1_s8wh_c_002bdfe0(self, idx, v[0] * v[0] + v[1] * v[1]);
}

void av1_s8wh_0032ede8(u8 *self, av1_s8wh_u128 q1, av1_s8wh_u128 q2, s32 a3, s32 t0) {
    struct {
        s32 p1;
        s32 p2;
        s32 v;
        s32 pad;
        av1_s8wh_u128 q1;
        av1_s8wh_u128 q2;
    } pkt;
    pkt.q1 = q1;
    pkt.q2 = q2;
    pkt.v = a3;
    pkt.p1 = PS2_ADDR(&pkt.q1);
    pkt.p2 = PS2_ADDR(&pkt.q2);
    av1_s8wh_c_002c3920(av1_s8wh_g_004442a8, 0x00020028U, &pkt, t0, AV1_OFF(self, 0x200));
    if (t0 != 0) {
        av1_s8wh_c_002c3a80(av1_s8wh_g_004442a8, 0x00020079U, &pkt, self, t0);
    }
}

void *av1_s8wh_002a0830(void)
{
    u8 *s0 = av1_s8wh_g_00441308 + 8;
    u8 *obj = (u8 *)av1_s8wh_c_0021f320(s0);
    u8 *a0;
    u16 gen;
    if (obj == NULL) {
        return NULL;
    }
    a0 = s0 - 8;
    AV1_WR_S16(obj, 0x50, (s16)((Av1S8whItem128 *)obj - (Av1S8whItem128 *)AV1_RD_PTR(a0, 0x4)));
    gen = AV1_RD_U16(a0, 0x2c);
    AV1_WR_U16(a0, 0x2c, (u16)(gen + 1U));
    AV1_WR_U16(obj, 0x52, gen);
    if (AV1_RD_S32(obj, 0x50) == 0) {
        gen = AV1_RD_U16(a0, 0x2c);
        AV1_WR_U16(a0, 0x2c, (u16)(gen + 1U));
        AV1_WR_U16(obj, 0x52, gen);
    }
    return obj;
}

s32 av1_s8wh_002aa0b8(u32 handle)
{
    u32 off = (handle & 0xffffU) * 304U;
    u8 *g = av1_s8wh_g_00440d10;
    u8 *obj = AV1_RD_PTR(g, 0xbc) + off;
    if (AV1_RD_U32(obj, 0x0) != handle) {
        return 0;
    }
    AV1_WR_U32(obj, 0x0, 0U);
    if ((AV1_RD_U32(obj, 0x4) & 0x200U) != 0U) {
        av1_s8wh_c_0021d098(AV1_RD_PTR(obj, 0xd0));
        AV1_WR_PTR32(obj, 0xd0, NULL);
    }
    av1_s8wh_c_0021f1c8(AV1_OFF(g, 0xcc), obj);
    av1_s8wh_c_0021f390(AV1_OFF(g, 0xc0), obj);
    return 1;
}

void *av1_s8wh_002ac560(void)
{
    u8 *s0 = av1_s8wh_g_004413d8 + 4;
    u8 *obj = (u8 *)av1_s8wh_c_0021f320(s0);
    u8 *a0;
    u16 gen;
    if (obj == NULL) {
        return NULL;
    }
    a0 = s0 - 4;
    AV1_WR_S16(obj, 0xc8, (s16)((Av1S8whItem208 *)obj - (Av1S8whItem208 *)AV1_RD_PTR(s0, -4)));
    gen = AV1_RD_U16(a0, 0x1c);
    AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
    AV1_WR_U16(obj, 0xca, gen);
    if (AV1_RD_S32(obj, 0xc8) == 0) {
        gen = AV1_RD_U16(a0, 0x1c);
        AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
        AV1_WR_U16(obj, 0xca, gen);
    }
    AV1_WR_U32(obj, 0x4, 0U);
    return obj;
}

void *av1_s8wh_002adcb0(void *a0, void *a1, u16 a2)
{
    u8 *obj = (u8 *)av1_s8wh_c_002aedc0();
    if (obj == NULL) {
        return NULL;
    }
    av1_s8wh_c_0021f390(AV1_OFF(av1_s8wh_g_00440f30, 0x10), obj);
    AV1_WR_PTR32(obj, 0x90c, a1);
    AV1_WR_U16(obj, 0x910, a2);
    AV1_WR_PTR32(obj, 0x8, a0);
    av1_s8wh_c_00250410(AV1_OFF(obj, 0x10));
    AV1_WR_U32(obj, 0x8d0, 0U);
    AV1_WR_U8(obj, 0x912, 0U);
    AV1_WR_U8(obj, 0x913, 0U);
    av1_s8wh_c_002adda0(AV1_RD_PTR(obj, 0x4));
    return AV1_RD_PTR(obj, 0x4);
}

void *av1_s8wh_002b13f0(void)
{
    u8 *s0 = av1_s8wh_g_00441148 + 4;
    u8 *obj = (u8 *)av1_s8wh_c_0021f320(s0);
    u8 *a0;
    u16 gen;
    if (obj == NULL) {
        return NULL;
    }
    a0 = s0 - 4;
    AV1_WR_S16(obj, 0xa0, (s16)((Av1S8whItem176 *)obj - (Av1S8whItem176 *)AV1_RD_PTR(s0, -4)));
    gen = AV1_RD_U16(a0, 0x1c);
    AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
    AV1_WR_U16(obj, 0xa2, gen);
    if (AV1_RD_S32(obj, 0xa0) == 0) {
        gen = AV1_RD_U16(a0, 0x1c);
        AV1_WR_U16(a0, 0x1c, (u16)(gen + 1U));
        AV1_WR_U16(obj, 0xa2, gen);
    }
    AV1_WR_U32(obj, 0x4, 0U);
    AV1_WR_U32(obj, 0x18, 0U);
    return obj;
}

void av1_s8wh_002b4120(void)
{
    u8 *p;
    av1_s8wh_c_002b44f0(NULL);
    av1_s8wh_c_002b4460(NULL);
    av1_s8wh_c_00380e38(AV1_OFF(av1_s8wh_g_00441550, 0x2c), 0, 40);
    p = AV1_RD_PTR(av1_s8wh_g_00441550, 0x0);
    av1_s8wh_c_00289478(AV1_OFF(p, 0x4c));
    while (p != NULL) {
        AV1_WR_U32(p, 0x0, 0U);
        p = AV1_RD_PTR(p, 0x4);
    }
}

void av1_s8wh_002b79a8(void *self)
{
    void *sub = AV1_RD_PTR(self, 0x44);
    void *p;
    if (sub != NULL) {
        AV1_TV1I(sub, 0x18, 0x8, 3);
    }
    p = AV1_RD_PTR(self, 0x48);
    AV1_WR_PTR32(self, 0x44, NULL);
    if (p != NULL) {
        av1_s8wh_c_0025d288(p, 3);
    }
    AV1_WR_PTR32(self, 0x48, NULL);
    av1_s8wh_c_0021d098(AV1_RD_PTR(self, 0x34));
    AV1_WR_PTR32(self, 0x34, NULL);
    AV1_WR_U32(self, 0x0, 0U);
    av1_s8wh_c_0021f1c8(AV1_OFF(av1_s8wh_g_00441550, 0xc), self);
    av1_s8wh_c_0021f390(av1_s8wh_g_00441550, self);
}

void av1_s8wh_002c77d0(void *self)
{
    void *a0 = AV1_RD_PTR(self, 0x1c);
    u32 a = AV1_RD_U32(a0, 0x14);
    u32 b = AV1_RD_U32(self, 0x10);
    if (b < a) {
        a = b;
    }
    if (a != 0U) {
        u8 *p2;
        av1_s8wh_c_00380c84(AV1_RD_PTR(self, 0xc), AV1_RD_PTR(a0, 0x10), (s32)a);
        AV1_WR_PTR32(self, 0xc, AV1_OFF(AV1_RD_PTR(self, 0xc), (s32)a));
        a0 = AV1_RD_PTR(self, 0x1c);
        AV1_WR_PTR32(a0, 0x10, AV1_OFF(AV1_RD_PTR(a0, 0x10), (s32)a));
        AV1_WR_U32(self, 0x14, AV1_RD_U32(self, 0x14) + a);
        AV1_WR_U32(self, 0x10, AV1_RD_U32(self, 0x10) - a);
        p2 = AV1_RD_PTR(self, 0x1c);
        AV1_WR_U32(p2, 0x14, AV1_RD_U32(p2, 0x14) - a);
        a0 = AV1_RD_PTR(self, 0x1c);
        if (AV1_RD_U32(a0, 0x14) == 0U) {
            AV1_WR_PTR32(a0, 0x10, AV1_RD_PTR(a0, 0x8));
        }
    }
}

void av1_s8wh_002ddcd0(void *self)
{
    void *c0 = AV1_RD_PTR(self, 0xc0);
    if (c0 != NULL) {
        av1_s8wh_c_002978a8(c0);
        AV1_CPY_BLK16(AV1_OFF(AV1_RD_PTR(self, 0xa4), 0x50), AV1_COFF(AV1_RD_PTR(AV1_RD_PTR(self, 0xc0), 0xc), 0x50));
        AV1_CPY_BLK24(AV1_OFF(AV1_RD_PTR(self, 0xa4), 0x60), AV1_COFF(AV1_RD_PTR(AV1_RD_PTR(self, 0xc0), 0xc), 0x60));
    }
}
