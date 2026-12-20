#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / Stage batch 2 (-G0 -snas -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
static __inline__ f32 av1_s8wh_sqrtf(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static __inline__ f32 av1_s8wh_fabsf(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static __inline__ av1_s8wh_u128 av1_s8wh_u128_zero(void) { return 0; }
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U128(b, o, v)  (*(av1_s8wh_u128 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
static __attribute__((unused)) inline f32 av1_s8wh_sqrtf(f32 a) { return (a >= 0.0f) ? sqrtf(a) : 0.0f; }
static __attribute__((unused)) inline f32 av1_s8wh_fabsf(f32 a) { return fabsf(a); }
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_u128_zero(void) { av1_s8wh_u128 z = { 0ULL, 0ULL }; return z; }
extern void av1_s8wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s8wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s8wh_cptr_read(const void *base, s32 off);
static __attribute__((unused)) inline u8 *av1_s8wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline u8 av1_s8wh_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s8wh_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s16 av1_s8wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u128(void *b, s32 o, av1_s8wh_u128 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s8wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s8wh_cptr_read((b), (o))
#define AV1_RD_U8(b, o)       av1_s8wh_rd_u8((b), (o))
#define AV1_RD_U16(b, o)      av1_s8wh_rd_u16((b), (o))
#define AV1_RD_S16(b, o)      av1_s8wh_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s8wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s8wh_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s8wh_rd_f32((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s8wh_wr_u8((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s8wh_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s8wh_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s8wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s8wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s8wh_wr_f32((b), (o), (v))
#define AV1_WR_U128(b, o, v)  av1_s8wh_wr_u128((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s8wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s8wh_off((b), (o))
#endif

typedef s32 (*Av1S8whVtI0)(void *self);
typedef s32 (*Av1S8whVtI1P)(void *self, void *p1);
typedef s32 (*Av1S8whVtI2P)(void *self, void *p1, void *p2);
typedef void (*Av1S8whVtV1P)(void *self, void *p1);

#if !defined(__mips__)
static s32 av1_s8wh_noop_i0(void *self) { (void)self; return 0; }
static s32 av1_s8wh_noop_i1p(void *self, void *p1) { (void)self; (void)p1; return 0; }
static s32 av1_s8wh_noop_i2p(void *self, void *p1, void *p2) { (void)self; (void)p1; (void)p2; return 0; }
static void av1_s8wh_noop_v1p(void *self, void *p1) { (void)self; (void)p1; }
static __attribute__((unused)) inline Av1S8whVtI0 av1_s8wh_rdfn_i0(const void *vt, s32 o) { Av1S8whVtI0 fn; if (vt == NULL) { return av1_s8wh_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i0; }
static __attribute__((unused)) inline Av1S8whVtI1P av1_s8wh_rdfn_i1p(const void *vt, s32 o) { Av1S8whVtI1P fn; if (vt == NULL) { return av1_s8wh_noop_i1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i1p; }
static __attribute__((unused)) inline Av1S8whVtI2P av1_s8wh_rdfn_i2p(const void *vt, s32 o) { Av1S8whVtI2P fn; if (vt == NULL) { return av1_s8wh_noop_i2p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i2p; }
static __attribute__((unused)) inline Av1S8whVtV1P av1_s8wh_rdfn_v1p(const void *vt, s32 o) { Av1S8whVtV1P fn; if (vt == NULL) { return av1_s8wh_noop_v1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_v1p; }
#define AV1_VCALL_I0(vt, o)   (av1_s8wh_rdfn_i0((vt), (o)))
#define AV1_VCALL_I1P(vt, o)  (av1_s8wh_rdfn_i1p((vt), (o)))
#define AV1_VCALL_I2P(vt, o)  (av1_s8wh_rdfn_i2p((vt), (o)))
#define AV1_VCALL_V1P(vt, o)  (av1_s8wh_rdfn_v1p((vt), (o)))
#else
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S8whVtI0)
#define AV1_VCALL_I1P(vt, o)  AV1_VCALL((vt), (o), Av1S8whVtI1P)
#define AV1_VCALL_I2P(vt, o)  AV1_VCALL((vt), (o), Av1S8whVtI2P)
#define AV1_VCALL_V1P(vt, o)  AV1_VCALL((vt), (o), Av1S8whVtV1P)
#endif

#define AV1_TI0(obj, vo, so)         AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TI1P(obj, vo, so, p1)    AV1_VCALL_I1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1))
#define AV1_TI2P(obj, vo, so, p1, p2) AV1_VCALL_I2P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1), (p2))
#define AV1_TV1P(obj, vo, so, p1)    AV1_VCALL_V1P(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (p1))

extern const u8 av1_s8wh_vt_004127d8[];
extern const u8 av1_s8wh_vt_00413f88[];
extern const u8 av1_s8wh_vt_00415838[];
extern const u8 av1_s8wh_vt_00415900[];
extern const u8 av1_s8wh_vt_00415920[];
extern const u8 av1_s8wh_vt_004159c8[];
extern const char av1_s8wh_str_0042ae90[];
extern const char av1_s8wh_str_0042ae98[];
extern u32 av1_s8wh_g_003e5bb0[];
extern f32 av1_s8wh_g_0042a2c8;
extern u32 av1_s8wh_g_0042ad4c;
extern u8 av1_s8wh_g_0042cdf0[];
extern u8 av1_s8wh_g_00440d10[];
extern u8 av1_s8wh_g_00441368[];
extern u8 av1_s8wh_g_004413d8[];
extern u8 av1_s8wh_g_00441408[];

extern void *av1_s8wh_c_0021d208(s32 sz);
extern void av1_s8wh_c_0021d348(void *p);
extern void *av1_s8wh_c_0021f320(void *p);
extern void av1_s8wh_c_0021f390(void *a0, void *a1);
extern s32 av1_s8wh_c_00287fe0(void *a0, void *out, f32 f0, f32 f1);
extern s32 av1_s8wh_c_00288208(void *a0, void *a1, void *out, f32 f0, f32 f1);
extern s32 av1_s8wh_c_00288340(void *p);
extern void av1_s8wh_c_00288420(void *p, f32 a, f32 b);
extern void av1_s8wh_c_00288480(void *p);
extern s32 av1_s8wh_c_002a27b8(void *a0, void *o0, void *o1);
extern void av1_s8wh_c_002ac0c0(void);
extern void av1_s8wh_c_002b2e78(void);
extern void av1_s8wh_c_002b33d0(void *p);
extern s32 av1_s8wh_c_002b4798(s32 a0, s32 a1, void *a2, void *a3, f32 f);
extern void *av1_s8wh_c_002b8128(const void *a0, s32 a1, void *a2, s32 a3, s32 a4);
extern s32 av1_s8wh_c_002be098(const u8 *self, s32 idx);
extern f32 av1_s8wh_c_002be0f8(const u8 *self, s32 idx);
extern void av1_s8wh_c_002bdfe0(void *self, s32 idx, f32 val);
extern s32 av1_s8wh_c_002c1580(void *p);
extern void av1_s8wh_c_002c1858(void *p, f32 f);
extern f32 av1_s8wh_c_002c5f90(void *g, f32 a, f32 b);
extern void av1_s8wh_c_002c6620(void *p);
extern void av1_s8wh_c_002c9af8(void *a0, void *a1);
extern s32 av1_s8wh_c_002d1ac8(void *p, f32 f);
extern s32 av1_s8wh_c_002dae10(void *p);
extern void av1_s8wh_c_002dc8b8(f32 f);
extern s32 av1_s8wh_c_002dfad8(void *p, void *a1);
extern void av1_s8wh_c_002e64f8(void *p, void *a1);
extern void av1_s8wh_c_002eea88(void *p, void *a1);
extern s32 av1_s8wh_c_002f49d8(const u8 *self, s32 a, s32 b);
extern u8 *av1_s8wh_c_002d64d8(u8 *dst, const u8 *src);
extern s32 av1_s8wh_c_0030d3c8(void *p);
extern void av1_s8wh_c_0031d428(void *p);
extern void av1_s8wh_c_003215f0(void *p, void *a1);
extern void av1_s8wh_c_00321740(void *p);
extern s32 av1_s8wh_c_00322a90(void *p);
extern void av1_s8wh_c_00324b80(void *p);
extern void av1_s8wh_c_0032a6a8(u8 *self, f32 target, f32 dur, u8 flag);
extern void av1_s8wh_c_0032d7c8(void);
extern void av1_s8wh_c_0032ee80(void *p);
extern s32 av1_s8wh_c_0032f180(void *p);
extern f32 av1_s8wh_c_0037d440(f32 a, f32 b);
extern void av1_s8wh_c_00380e38(void *dst, s32 val, s32 len);
extern void av1_s8wh_c_0038131c(void *dst, const char *src);
extern s32 av1_s8wh_c_00381438(const char *s);
extern s32 av1_s8wh_c_00385298(const char *a, const char *b);

/* 0x002a0ec0 (100 B) */
u8 *av1_s8wh_002a0ec0(void *val) {
    u8 *mgr = av1_s8wh_g_00441368;
    u8 *node = (u8 *)av1_s8wh_c_0021f320(mgr);
    if (node == NULL) {
        return NULL;
    }
    av1_s8wh_c_0021f390(mgr + 0xc, node);
    AV1_WR_PTR32(node, 8, val);
    return node;
}

/* 0x002c32b0 (100 B) */
s32 av1_s8wh_002c32b0(u8 *self) {
    if (AV1_RD_PTR(self, 8) != NULL && av1_s8wh_c_00288340(AV1_RD_PTR(self, 8)) == 0) {
        av1_s8wh_c_00288480(self + 8);
    }
    return (AV1_RD_PTR(self, 8) != NULL || AV1_RD_U8(self, 0xc) != 0U);
}

/* 0x002c34e0 (112 B) */
void *av1_s8wh_002c34e0(void *unused, void *a1, void *a2, f32 f0, f32 f) {
    void *out;
    s32 ok;
    (void)unused;
    if (a2 == NULL) {
        ok = av1_s8wh_c_00287fe0(a1, &out, f0, 0.0f);
    } else {
        ok = av1_s8wh_c_00288208(a1, a2, &out, f0, 0.0f);
    }
    if (ok == 0) {
        return NULL;
    }
    av1_s8wh_c_00288420(out, f, 1.0f);
    return out;
}

/* 0x002ca898 (108 B) */
s32 av1_s8wh_002ca898(u8 *self) {
    u8 *p;
    void (*fn)(void *a0, void *a1);
    if (self == NULL) {
        return -2;
    }
    p = AV1_RD_PTR(self, 0x1c);
    if (p == NULL) {
        return -2;
    }
    if (AV1_RD_PTR(self, 0x24) == NULL) {
        return -2;
    }
    if (AV1_RD_PTR(p, 0x14) != NULL) {
        av1_s8wh_c_002c9af8(AV1_RD_PTR(p, 0x14), self);
    }
    fn = (void (*)(void *, void *))(av1_s8wh_uptr)AV1_RD_U32(self, 0x24);
    fn(AV1_RD_PTR(self, 0x28), AV1_RD_PTR(self, 0x1c));
    AV1_WR_S32(self, 0x1c, 0);
    return 0;
}

/* 0x002d3200 (116 B) */
u8 *av1_s8wh_002d3200(u8 *self, const char *s, void *a2, void *a3) {
    u8 *buf = (u8 *)av1_s8wh_c_0021d208(av1_s8wh_c_00381438(s) + 1);
    AV1_WR_PTR32(self, 0, buf);
    av1_s8wh_c_0038131c(buf, s);
    AV1_WR_PTR32(self, 4, a2);
    AV1_WR_PTR32(self, 8, a3);
    AV1_WR_S32(self, 0xc, 0);
    return self;
}

/* 0x002d6930 (108 B) */
s32 av1_s8wh_002d6930(const u8 *self) {
    s32 i;
    const u8 *p = self + 1;
    for (i = 0; i < 19; i++) {
        if (*p != 0U) {
            return 1;
        }
        p += 2;
    }
    self += 0x28;
    for (i = 0; i < 17; i++) {
        if (av1_s8wh_fabsf(*(const f32 *)self) > 0.001f) {
            return 1;
        }
        self += 4;
    }
    return 0;
}

/* 0x002dfad8 (112 B) */
s32 av1_s8wh_002dfad8(const u8 *self, void *a1) {
    u8 *p;
    if (av1_s8wh_c_00385298(AV1_RD_CPTR(self, 4) ? (const char *)AV1_RD_CPTR(self, 4) : NULL, (const char *)a1) == 0) {
        return 1;
    }
    p = AV1_RD_PTR(self, 0);
    if (p != NULL && AV1_TI1P(p, 0x40, 0x30, a1) != 0) {
        return 1;
    }
    return 0;
}

/* 0x002f4ea8 (104 B) */
s32 av1_s8wh_002f4ea8(void *unused, const char *s) {
    (void)unused;
    if (s == NULL) {
        return 2;
    }
    if (av1_s8wh_c_00385298(s, av1_s8wh_str_0042ae90) == 0) {
        return 0;
    }
    if (av1_s8wh_c_00385298(s, av1_s8wh_str_0042ae98) == 0) {
        return 1;
    }
    return 2;
}

/* 0x002fec78 (104 B) */
void *av1_s8wh_002fec78(const u8 *self, void *a1, s32 flag) {
    void *p = av1_s8wh_c_002b8128(self, 3, a1, 0x25, 1);
    if (p != NULL && flag != 0) {
        u8 *sub = AV1_RD_PTR(self, 0xfc);
        AV1_WR_U8(sub, 4, (u8)(AV1_RD_U8(sub, 4) | 1U));
    }
    return p;
}

/* 0x002ff520 (112 B) */
void av1_s8wh_002ff520(const u8 *self, s32 idx) {
    u8 *c = AV1_RD_PTR(self, 0xc8);
    f32 f = av1_s8wh_c_002be0f8(self, idx);
    s32 i = av1_s8wh_c_002be098(self, idx);
    av1_s8wh_c_002c1858(AV1_RD_PTR(c, 0xa4) + (i * 20 + 0x108), f);
}

/* 0x00304a60 (116 B) */
void av1_s8wh_00304a60(const u8 *self, s32 idx) {
    u8 flag = (av1_s8wh_c_002be098(self, idx) != 0);
    f32 f1 = av1_s8wh_c_002be0f8(self, idx);
    f32 f2 = av1_s8wh_c_002be0f8(self, idx);
    av1_s8wh_c_0032a6a8(AV1_RD_PTR(self, 0xc8), f2, f1, flag);
}

/* 0x0030aaf8 (100 B) */
void av1_s8wh_0030aaf8(const u8 *self, s32 idx) {
    f32 f1 = av1_s8wh_c_002be0f8(self, idx);
    f32 f2 = av1_s8wh_c_002be0f8(self, idx);
    f32 res = av1_s8wh_c_0037d440(f1, f2);
    av1_s8wh_c_002bdfe0((void *)(av1_s8wh_uptr)self, idx, res);
}

/* 0x0030d3d0 (100 B) */
s32 av1_s8wh_0030d3d0(u8 *self) {
    s32 sum = av1_s8wh_c_0030d3c8(self);
    u8 *sub;
    sum += av1_s8wh_c_0032f180(self);
    sub = self + 0x4a0;
    if (AV1_RD_S32(self, 0x550) != 0) {
        sum += 0x60;
    }
    if (AV1_RD_PTR(sub, 4) != NULL) {
        sum += av1_s8wh_c_00322a90(sub);
    }
    return sum;
}
